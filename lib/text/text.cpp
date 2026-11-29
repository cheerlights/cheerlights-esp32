#include "text.h"

#include <cheerlights_pixel.h>

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace cheerlights {

namespace {

// The characters phones send that the font draws as another: tabs, line breaks, and the no-break space as a space,
// primes as quotes, and the dashes and the minus sign the font has no glyph for as a hyphen or a dash.
uint32_t plainForm(uint32_t cp) {
  switch (cp) {
    case '\t': case '\n': case '\r': case 0xa0: return ' ';
    case 0x2032: return '\'';
    case 0x2033: return '"';
    case 0x2010: case 0x2011: case 0x2012: case 0x2212: return '-';
    case 0x2015: return 0x2014;
    default: return cp;
  }
}

bool inFont(uint32_t cp) {
  cl_pixel_glyph g;
  return cl_pixel_find(cp, &g) != 0;
}

// Reads one UTF-8 code point and moves p past it; a malformed byte reads as 0xFFFD, which the font does not have.
uint32_t nextCodePoint(const unsigned char*& p) {
  const unsigned char c = *p++;
  if (c < 0x80) return c;
  int more = 0;
  uint32_t cp = 0;
  if ((c & 0xe0) == 0xc0) {
    more = 1;
    cp = c & 0x1f;
  } else if ((c & 0xf0) == 0xe0) {
    more = 2;
    cp = c & 0x0f;
  } else if ((c & 0xf8) == 0xf0) {
    more = 3;
    cp = c & 0x07;
  } else {
    return 0xfffd;
  }
  for (int i = 0; i < more; i++) {
    if ((*p & 0xc0) != 0x80) return 0xfffd;
    cp = (cp << 6) | (*p++ & 0x3f);
  }
  return cp;
}

// Writes cp as UTF-8 and returns its length in bytes.
size_t putUtf8(uint32_t cp, char* out) {
  if (cp < 0x80) {
    out[0] = static_cast<char>(cp);
    return 1;
  }
  if (cp < 0x800) {
    out[0] = static_cast<char>(0xc0 | (cp >> 6));
    out[1] = static_cast<char>(0x80 | (cp & 0x3f));
    return 2;
  }
  if (cp < 0x10000) {
    out[0] = static_cast<char>(0xe0 | (cp >> 12));
    out[1] = static_cast<char>(0x80 | ((cp >> 6) & 0x3f));
    out[2] = static_cast<char>(0x80 | (cp & 0x3f));
    return 3;
  }
  out[0] = static_cast<char>(0xf0 | (cp >> 18));
  out[1] = static_cast<char>(0x80 | ((cp >> 12) & 0x3f));
  out[2] = static_cast<char>(0x80 | ((cp >> 6) & 0x3f));
  out[3] = static_cast<char>(0x80 | (cp & 0x3f));
  return 4;
}

// Whether length bytes are text as the light keeps it: UTF-8 in characters the font draws, at most TEXT_MAX of them,
// with nothing a phone sends that normalizeText would have changed or dropped.
bool keptText(const char* s, size_t length) {
  const unsigned char* p = reinterpret_cast<const unsigned char*>(s);
  const unsigned char* end = p + length;
  size_t characters = 0;
  while (p < end) {
    const uint32_t cp = nextCodePoint(p);
    if (p > end || cp == 0 || !inFont(cp) || plainForm(cp) != cp) return false;
    characters++;
  }
  return characters <= TEXT_MAX;
}

void ledOf(Rgb8 color, Rgb8& out) {
  const uint8_t index = paletteIndexOf(color);
  out = index < PALETTE_SIZE ? LED_PALETTE[index] : ledColor(color);
}

}  // namespace

bool operator==(const ScrollText& a, const ScrollText& b) {
  return strcmp(a.message, b.message) == 0 && a.on == b.on && a.autoColor == b.autoColor && a.color == b.color &&
         a.speed == b.speed && a.turn == b.turn;
}

namespace {
const char* const UNKNOWN_CHARACTER =
    "The text has a character this light cannot show. It shows Latin letters with their accents, numbers, "
    "punctuation, and symbols such as \xe2\x99\xa5 and \xe2\x98\x85.";
const char* const TOO_LONG = "The text is longer than 64 characters.";
}  // namespace

const char* normalizeText(const char* utf8, char out[TEXT_BYTES + 1]) {
  char work[TEXT_BYTES + 1];
  size_t n = 0, characters = 0;
  const unsigned char* p = reinterpret_cast<const unsigned char*>(utf8 != nullptr ? utf8 : "");
  while (*p) {
    const uint32_t cp = plainForm(nextCodePoint(p));
    if (cl_pixel_ignored(cp)) continue;  // the variation selector after an emoji, or a joiner
    if (!inFont(cp)) return UNKNOWN_CHARACTER;
    char bytes[4];
    const size_t size = putUtf8(cp, bytes);
    if (characters == TEXT_MAX || n + size > TEXT_BYTES) return TOO_LONG;
    memcpy(work + n, bytes, size);
    n += size;
    characters++;
  }
  // Spaces at either end would only add blank columns.
  size_t start = 0;
  while (start < n && work[start] == ' ') start++;
  while (n > start && work[n - 1] == ' ') n--;
  memcpy(out, work + start, n - start);
  out[n - start] = '\0';
  return nullptr;
}

void layoutText(const char* message, TextStrip& strip) {
  strip.width = 0;
  bool first = true, joins = false;
  const unsigned char* p = reinterpret_cast<const unsigned char*>(message);
  while (*p) {
    const uint32_t cp = nextCodePoint(p);
    if (cl_pixel_ignored(cp)) continue;
    cl_pixel_glyph g;
    if (!cl_pixel_find(cp, &g) && !cl_pixel_find('?', &g)) continue;
    const bool join = (g.flags & CL_PIXEL_JOIN) != 0;
    // One dark column between glyphs; none inside a string of lights, so it reads as one string.
    const size_t gap = first || (joins && join) ? 0 : 1;
    if (strip.width + gap + g.width > sizeof(strip.columns)) break;
    if (gap) strip.columns[strip.width++] = 0;
    for (uint8_t x = 0; x < g.width; x++) strip.columns[strip.width++] = cl_pixel_column(&g, x);
    first = false;
    joins = join;
  }
}

uint32_t textColumnsPerSecond(uint8_t speed) {
  if (speed == 0) speed = 1;
  return 4u + (static_cast<uint32_t>(speed - 1) * 20u + 127u) / 254u;
}

bool textLit(const TextStrip& strip, uint8_t speed, uint32_t elapsedMs, int x, int y, int width, int height,
             uint8_t turn) {
  // Into the letters' own frame: a quarter turn swaps the grid's width and height.
  if ((turn & 3) == 1) {
    const int tx = y, ty = width - 1 - x;
    x = tx;
    y = ty;
    const int w = width;
    width = height;
    height = w;
  } else if ((turn & 3) == 2) {
    x = width - 1 - x;
    y = height - 1 - y;
  } else if ((turn & 3) == 3) {
    const int tx = height - 1 - y, ty = x;
    x = tx;
    y = ty;
    const int w = width;
    width = height;
    height = w;
  }
  if (strip.width == 0 || height < TEXT_ROWS || width < 1) return false;
  const int scale = height / TEXT_ROWS;
  const int top = (height - TEXT_ROWS * scale) / 2;
  if (y < top || y >= top + TEXT_ROWS * scale) return false;
  const int row = (y - top) / scale;
  const int columns = (width + scale - 1) / scale;  // the grid's width in letter columns
  // Comes in at the right edge, goes out at the left, then one grid's width of plain color before it comes again.
  const uint32_t cycle = static_cast<uint32_t>(columns) * 2u + strip.width;
  const uint32_t moved = static_cast<uint32_t>(static_cast<uint64_t>(elapsedMs) * textColumnsPerSecond(speed) / 1000u);
  const int at = static_cast<int>(moved % cycle) + x / scale - columns;
  if (at < 0 || at >= strip.width) return false;
  return (strip.columns[at] >> row) & 1;
}

int ledLightness(Rgb8 led) { return (2126 * led.r + 7152 * led.g + 722 * led.b) / 2550; }

Rgb8 textInk(const ScrollText& text, Rgb8 background, bool ownColors) {
  if (!text.autoColor) {
    Rgb8 led;
    ledOf(text.color, led);
    return led;
  }
  if (ownColors || ledLightness(background) >= TEXT_DARK_FROM) return {0, 0, 0};
  return {0xff, 0xff, 0xff};
}

namespace {
constexpr uint8_t TEXT_STORED_VERSION = 2;
constexpr size_t TEXT_STORED_SIZE_V1 = 7 + 64;  // printable ASCII, before 0.9.0
}

void encodeText(const ScrollText& text, uint8_t out[TEXT_STORED_SIZE]) {
  memset(out, 0, TEXT_STORED_SIZE);
  out[0] = TEXT_STORED_VERSION;
  // Bits 2 and 3 are the turn, zero in text saved before it existed.
  out[1] = static_cast<uint8_t>((text.on ? 1 : 0) | (text.autoColor ? 2 : 0) | ((text.turn & 3) << 2));
  out[2] = text.speed;
  out[3] = text.color.r;
  out[4] = text.color.g;
  out[5] = text.color.b;
  const size_t length = strnlen(text.message, TEXT_BYTES);
  out[6] = static_cast<uint8_t>(length);
  memcpy(out + 7, text.message, length);
}

bool decodeText(const uint8_t* data, size_t length, ScrollText& out) {
  if (data == nullptr) return false;
  const bool v1 = length == TEXT_STORED_SIZE_V1 && data[0] == 1;
  const bool v2 = length == TEXT_STORED_SIZE && data[0] == TEXT_STORED_VERSION;
  if (!v1 && !v2) return false;
  const size_t bytes = data[6];
  if (bytes > length - 7 || data[2] == 0) return false;
  const char* message = reinterpret_cast<const char*>(data + 7);
  if (memchr(message, '\0', bytes) != nullptr || !keptText(message, bytes)) return false;
  ScrollText t;
  memcpy(t.message, message, bytes);
  t.message[bytes] = '\0';
  t.on = (data[1] & 1) != 0;
  t.autoColor = (data[1] & 2) != 0;
  t.turn = (data[1] >> 2) & 3;
  t.speed = data[2];
  t.color = {data[3], data[4], data[5]};
  out = t;
  return true;
}

ParseResult parseTextValue(const uint8_t* data, size_t length, const ScrollText& current, ScrollText& out,
                           TextRefusal& refusal) {
  refusal = TextRefusal::None;
  if (data == nullptr || length < TEXT_VALUE_HEADER) return ParseResult::WrongLength;
  if (data[0] != TEXT_VALUE_VERSION) return ParseResult::UnknownVersion;
  const size_t bytes = data[7];
  if (length < TEXT_VALUE_HEADER + bytes) return ParseResult::WrongLength;
  // Bytes after the message are for a later version, and ignored.
  char typed[256];
  memcpy(typed, data + TEXT_VALUE_HEADER, bytes);
  typed[bytes] = '\0';
  ScrollText next;
  const char* why = normalizeText(typed, next.message);
  if (why != nullptr) {
    refusal = why == TOO_LONG ? TextRefusal::Length : TextRefusal::Character;
    out = current;
    return ParseResult::Ok;
  }
  next.on = (data[1] & 1) != 0 && next.message[0] != '\0';
  next.autoColor = (data[1] & 2) != 0;
  next.turn = (data[1] >> 2) & 3;
  next.speed = data[2] == 0 ? 1 : data[2];
  next.color = {data[3], data[4], data[5]};
  out = next;
  return ParseResult::Ok;
}

size_t encodeTextValue(const ScrollText& text, TextRefusal refusal, uint8_t out[TEXT_VALUE_SIZE]) {
  const size_t length = strnlen(text.message, TEXT_BYTES);
  out[0] = TEXT_VALUE_VERSION;
  out[1] = static_cast<uint8_t>((text.on ? 1 : 0) | (text.autoColor ? 2 : 0) | ((text.turn & 3) << 2));
  out[2] = text.speed;
  out[3] = text.color.r;
  out[4] = text.color.g;
  out[5] = text.color.b;
  out[6] = static_cast<uint8_t>(refusal);
  out[7] = static_cast<uint8_t>(length);
  memcpy(out + TEXT_VALUE_HEADER, text.message, length);
  return TEXT_VALUE_HEADER + length;
}

namespace {

void colorName(const ScrollText& text, char out[8]) {
  if (text.autoColor) {
    snprintf(out, 8, "auto");
  } else if (text.color == Rgb8{0xff, 0xff, 0xff}) {
    snprintf(out, 8, "white");
  } else if (text.color == Rgb8{0, 0, 0}) {
    snprintf(out, 8, "dark");
  } else {
    snprintf(out, 8, "%02x%02x%02x", text.color.r, text.color.g, text.color.b);
  }
}

bool sameWord(const char* a, size_t length, const char* word) {
  if (strlen(word) != length) return false;
  for (size_t i = 0; i < length; i++) {
    if (tolower(static_cast<unsigned char>(a[i])) != word[i]) return false;
  }
  return true;
}

const char TEXT_HELP[] =
    "Usage: text \"<words>\" | text on | text off | text clear | text color <auto|white|dark|rrggbb> | "
    "text speed <1-255> | text turn <0|90|180|270>";

}  // namespace

void describeText(const ScrollText& text, char* out, size_t size) {
  char color[8];
  colorName(text, color);
  snprintf(out, size, "text %s \"%s\" color %s speed %u turn %u", text.on ? "on" : "off", text.message, color,
           text.speed, text.turn * 90u);
}

TextAction handleTextCommand(const char* line, bool scrolls, ScrollText& text, char* out, size_t size) {
  out[0] = '\0';
  const char* p = line;
  while (*p == ' ') p++;
  if (!sameWord(p, strnlen(p, 4) == 4 ? 4 : 0, "text") || (p[4] != '\0' && p[4] != ' ')) return TextAction::NotText;
  p += 4;
  while (*p == ' ') p++;
  if (!scrolls) {
    snprintf(out, size, "This light cannot show text. It needs a grid of at least %d by %d LEDs.", TEXT_ROWS, TEXT_ROWS);
    return TextAction::None;
  }
  if (*p == '\0') {
    describeText(text, out, size);
    return TextAction::None;
  }
  // The first word, and what follows it.
  const char* word = p;
  size_t wordLength = 0;
  while (word[wordLength] && word[wordLength] != ' ') wordLength++;
  const char* rest = word + wordLength;
  while (*rest == ' ') rest++;
  const bool alone = *rest == '\0';

  ScrollText next = text;
  if (*p != '"' && alone && sameWord(word, wordLength, "on")) {
    if (text.message[0] == '\0') {
      snprintf(out, size, "There is no text yet. Type text \"your words\" to set it.");
      return TextAction::None;
    }
    next.on = true;
    snprintf(out, size, "Text on.");
  } else if (*p != '"' && alone && sameWord(word, wordLength, "off")) {
    next.on = false;
    snprintf(out, size, "Text off. Type text on to show the words again.");
  } else if (*p != '"' && alone && sameWord(word, wordLength, "clear")) {
    next.message[0] = '\0';
    next.on = false;
    snprintf(out, size, "Text cleared.");
  } else if (*p != '"' && sameWord(word, wordLength, "color") && !alone) {
    char value[8] = "";
    size_t n = 0;
    for (const char* q = rest; *q && *q != ' ' && n < sizeof(value) - 1; q++) {
      value[n++] = static_cast<char>(tolower(static_cast<unsigned char>(*q)));
    }
    value[n] = '\0';
    const char* hex = value[0] == '#' ? value + 1 : value;
    if (strcmp(value, "auto") == 0) {
      next.autoColor = true;
    } else if (strcmp(value, "white") == 0) {
      next.autoColor = false;
      next.color = {0xff, 0xff, 0xff};
    } else if (strcmp(value, "dark") == 0) {
      next.autoColor = false;
      next.color = {0, 0, 0};
    } else if (strlen(hex) == 6 && strspn(hex, "0123456789abcdef") == 6) {
      const unsigned long v = strtoul(hex, nullptr, 16);
      next.autoColor = false;
      next.color = {static_cast<uint8_t>(v >> 16), static_cast<uint8_t>(v >> 8), static_cast<uint8_t>(v)};
    } else {
      snprintf(out, size, "The text color is auto, white, dark, or six hex digits, such as ff0000 for red.");
      return TextAction::None;
    }
    char name[8];
    colorName(next, name);
    snprintf(out, size, "Text color %s.", name);
  } else if (*p != '"' && sameWord(word, wordLength, "speed") && !alone) {
    char* end = nullptr;
    const long v = strtol(rest, &end, 10);
    if (end == rest || *end != '\0' || v < 1 || v > 255) {
      snprintf(out, size, "The text speed is a whole number, 1 to 255.");
      return TextAction::None;
    }
    next.speed = static_cast<uint8_t>(v);
    snprintf(out, size, "Text speed %ld.", v);
  } else if (*p != '"' && sameWord(word, wordLength, "turn") && !alone) {
    const int degrees = atoi(rest);
    if (strspn(rest, "0123456789") != strlen(rest) ||
        (degrees != 0 && degrees != 90 && degrees != 180 && degrees != 270)) {
      snprintf(out, size, "The turn is 0, 90, 180, or 270 degrees, clockwise.");
      return TextAction::None;
    }
    next.turn = static_cast<uint8_t>(degrees / 90);
    snprintf(out, size, "Text turned %d degrees.", degrees);
  } else if (*p != '"' && alone && (sameWord(word, wordLength, "color") || sameWord(word, wordLength, "speed") ||
                                    sameWord(word, wordLength, "turn"))) {
    snprintf(out, size, "%s", TEXT_HELP);
    return TextAction::None;
  } else {
    // The words: everything between the first and last quote, or the rest of the line without quotes.
    char words[160];
    if (*p == '"') {
      const char* close = strrchr(p + 1, '"');
      if (close == nullptr) {
        snprintf(out, size, "%s", TEXT_HELP);
        return TextAction::None;
      }
      const size_t n = static_cast<size_t>(close - (p + 1));
      snprintf(words, sizeof(words), "%.*s", static_cast<int>(n < sizeof(words) - 1 ? n : sizeof(words) - 1), p + 1);
    } else {
      snprintf(words, sizeof(words), "%s", p);
    }
    const char* why = normalizeText(words, next.message);
    if (why != nullptr) {
      snprintf(out, size, "%s", why);
      return TextAction::None;
    }
    if (next.message[0] == '\0') {
      snprintf(out, size, "There are no words to show. To remove the text, type text clear.");
      return TextAction::None;
    }
    next.on = true;
    snprintf(out, size, "Text \"%s\" scrolls now.", next.message);
  }
  if (next == text) return TextAction::None;
  text = next;
  return TextAction::Changed;
}

}  // namespace cheerlights
