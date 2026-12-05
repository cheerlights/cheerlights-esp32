// The settings store on the ESP8266, which has no Preferences: the same calls the ESP32 build makes, each key a
// small file in LittleFS under /<namespace>/. A write goes to a new file first and then replaces the old one, so a
// power cut during a save leaves the old value, not half of the new one.
#pragma once

#if defined(ESP8266)

#include <Arduino.h>
#include <LittleFS.h>

namespace cheerlights {

class Preferences {
 public:
  bool begin(const char* name, bool readOnly = false) {
    (void)readOnly;
    if (!mounted()) return false;
    snprintf(dir_, sizeof(dir_), "/%s", name);
    if (!LittleFS.exists(dir_)) LittleFS.mkdir(dir_);
    return true;
  }

  size_t getBytes(const char* key, void* buf, size_t len) {
    File f = LittleFS.open(path(key), "r");
    if (!f) return 0;
    const size_t n = f.read(static_cast<uint8_t*>(buf), len);
    f.close();
    return n;
  }

  size_t putBytes(const char* key, const void* value, size_t len) {
    char tmp[48];
    snprintf(tmp, sizeof(tmp), "%s.new", path(key));
    File f = LittleFS.open(tmp, "w");
    if (!f) return 0;
    const size_t n = f.write(static_cast<const uint8_t*>(value), len);
    f.close();
    if (n != len) {
      LittleFS.remove(tmp);
      return 0;
    }
    LittleFS.remove(path(key));
    return LittleFS.rename(tmp, path(key)) ? n : 0;
  }

  bool remove(const char* key) { return LittleFS.remove(path(key)); }

  bool getBool(const char* key, bool fallback = false) {
    uint8_t v = 0;
    return getBytes(key, &v, 1) == 1 ? v != 0 : fallback;
  }

  size_t putBool(const char* key, bool value) {
    const uint8_t v = value ? 1 : 0;
    return putBytes(key, &v, 1);
  }

 private:
  char dir_[24] = "/cheerlights";
  char path_[40] = "";

  const char* path(const char* key) {
    snprintf(path_, sizeof(path_), "%s/%s", dir_, key);
    return path_;
  }

  // Mounts once for every store. A board fresh from the factory, or one that ran other firmware, has no
  // LittleFS of ours yet, so a failed mount formats the partition and tries again.
  static bool mounted() {
    static int state = 0;  // 0 not tried, 1 mounted, -1 failed
    if (state == 0) {
      state = LittleFS.begin() ? 1 : (LittleFS.format() && LittleFS.begin() ? 1 : -1);
    }
    return state == 1;
  }
};

}  // namespace cheerlights

#endif
