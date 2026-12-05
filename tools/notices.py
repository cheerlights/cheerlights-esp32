# /// script
# requires-python = ">=3.10"
# ///
"""Check that every piece of the firmware images is listed in licenses/components.json, and write NOTICES.md from it.

    python tools/notices.py check     # after pio run for every chip: fails on anything unlisted or out of date
    python tools/notices.py write     # rewrites NOTICES.md

It reads each chip's linker map (.pio/build/<chip>/firmware.map) and counts the bytes every archive and object
puts into the image, skipping debug sections. Each one must match a component's `units` patterns (only components
whose optional `chips` list names that chip, since the ESP8266 build reuses archive names such as libpp.a), so a new
library or a new part of the core cannot reach a release without a license entry. It also checks that each
license file exists and that every pinned library in platformio.ini has its entry at the pinned version.
"""
import json
import os
import re
import sys
from collections import defaultdict

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, ".."))
LICENSES = os.path.join(ROOT, "licenses")
NOTICES = os.path.join(ROOT, "NOTICES.md")
CHIPS = {
    "esp32": "ESP32",
    "esp32s3": "ESP32-S3",
    "esp32c3": "ESP32-C3",
    "esp32c5": "ESP32-C5",
    "esp32c6": "ESP32-C6",
    "esp32h2": "ESP32-H2",
    "esp8266": "ESP8266",
}

# Input sections that never reach the image.
SKIP = (".debug", ".comment", ".xt.", ".xtensa.info", ".note", ".stab", ".riscv.attributes", ".ARM.attributes", ".gnu")
ONE = re.compile(r"^ (\.\S+)\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)\s+(\S.*)$")
NAME_ONLY = re.compile(r"^ (\.\S+)$")
REST = re.compile(r"^\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)\s+(\S.*)$")


def map_units(path):
    """Bytes in the image per unit: an archive's file name, or an object's path below the build folder."""
    with open(path, encoding="utf-8", errors="replace") as f:
        lines = f.read().splitlines()
    try:
        start = next(i for i, line in enumerate(lines) if line.startswith("Linker script and memory map"))
    except StopIteration:
        sys.exit(f"{path}: not a GNU ld map file")
    units = defaultdict(int)
    section = None
    for line in lines[start:]:
        m = ONE.match(line)
        if m:
            name, addr, size, src = m.groups()
        else:
            n = NAME_ONLY.match(line)
            if n:
                section = n.group(1)
                continue
            r = REST.match(line)
            if not r or section is None:
                continue
            name = section
            addr, size, src = r.groups()
        section = None
        if name.startswith(SKIP) or not int(addr, 16) or not int(size, 16):
            continue
        units[unit_name(src)] += int(size, 16)
    return units


def unit_name(src):
    src = src.strip().replace("\\", "/")
    if "(" in src and src.endswith(")"):
        return src[: src.index("(")].split("/")[-1]  # libfoo.a(member.o) -> libfoo.a
    m = re.search(r"(?:^|/)\.pio/build/[^/]+/(.*)$", src)
    return m.group(1) if m else src  # an object's path below its chip's build folder


def load_components():
    with open(os.path.join(LICENSES, "components.json"), encoding="utf-8") as f:
        components = json.load(f)["components"]
    for c in components:
        c["patterns"] = [re.compile(p) for p in c["units"]]
    return components


def pinned_libraries():
    """{owner/name: version} for every lib_deps pin in platformio.ini, test-only ones excluded.

    A registry pin reads owner/name@version; a GitHub pin reads https://github.com/owner/name.git#v<version>.
    """
    pins = {}
    with open(os.path.join(ROOT, "platformio.ini"), encoding="utf-8") as f:
        for line in f:
            m = re.match(r"\s+([\w.-]+/[\w .-]+?)@([\w.+-]+)\s*$", line) or re.match(
                r"\s+https://github\.com/([\w.-]+/[\w.-]+?)(?:\.git)?#v?([\w.+-]+)\s*$", line
            )
            if m and m.group(1) != "throwtheswitch/Unity":
                pins[m.group(1)] = m.group(2)
    return pins


def gather(components, chips):
    """{component id: [chips]} and the list of problems."""
    problems = []
    found = defaultdict(set)
    for chip in chips:
        path = os.path.join(ROOT, ".pio", "build", chip, "firmware.map")
        if not os.path.exists(path):
            problems.append(f"{chip}: no linker map at {os.path.relpath(path, ROOT)}; run pio run -e {chip} first")
            continue
        for unit, size in sorted(map_units(path).items()):
            owners = [
                c["id"]
                for c in components
                if chip in c.get("chips", chips) and any(p.search(unit) for p in c["patterns"])
            ]
            if not owners:
                problems.append(f"{chip}: {unit} ({size} bytes) is in the image but in no component in licenses/components.json")
            elif len(owners) > 1:
                problems.append(f"{chip}: {unit} matches more than one component: {', '.join(owners)}")
            else:
                found[owners[0]].add(chip)

    pins = pinned_libraries()
    by_dep = {c["lib_dep"]: c for c in components if "lib_dep" in c}
    for dep, version in pins.items():
        c = by_dep.get(dep)
        if c is None:
            problems.append(f"platformio.ini pins {dep}@{version}, which has no entry in licenses/components.json")
        elif c["version"] != version:
            problems.append(f"{dep}: platformio.ini pins {version}, licenses/components.json says {c['version']}")
    for c in components:
        if c.get("header_only"):
            # A header-only library leaves no unit of its own; it is in every image that pins it.
            if c.get("lib_dep") in pins:
                found[c["id"]].update(chips)
        if not c.get("units") and not c.get("header_only"):
            found[c["id"]]  # data compiled into our own code (fonts): listed, not detected
        for name in c["files"]:
            if not os.path.exists(os.path.normpath(os.path.join(LICENSES, name))):
                problems.append(f"{c['id']}: license file {name} is missing")
    for c in components:
        if c["units"] and not found.get(c["id"]):
            problems.append(f"{c['id']}: listed in licenses/components.json but in no image; remove it or fix its units")
    return found, problems


def in_images(c, found, chips):
    if not c["units"] and not c.get("header_only"):
        return c.get("in", "see its name")
    have = [CHIPS[ch] for ch in chips if ch in found.get(c["id"], ())]
    return "every image" if len(have) == len(chips) else ", ".join(have)


def link(name):
    return f"[{os.path.basename(name)}]({os.path.normpath(os.path.join('licenses', name)).replace(os.sep, '/')})"


def render(components, found, chips):
    out = [
        "# Third-party notices",
        "",
        "<!-- Written by tools/notices.py from licenses/components.json. Edit that file, then run: python tools/notices.py write -->",
        "",
        "The firmware's own code is under the MIT license ([LICENSE](LICENSE)).",
        "The firmware images built from it, the files on the [releases](https://github.com/cheerlights/cheerlights-firmware/releases) page and the ones the install page flashes, also contain the open-source software below, each under its own license.",
        "Each license text is in [licenses/](licenses/), and each release attaches them as `cheerlights-firmware-licenses.zip`.",
        "",
        "## Changing the LGPL libraries",
        "",
        "Arduino-ESP32 and the Arduino core for ESP8266 (with its LittleFS library) are under the GNU Lesser General Public License 2.1, and Adafruit NeoPixel under version 3.",
        "You may change any of them and build the firmware with your version.",
        "The source of every release is its tag in this repository, `platformio.ini` pins every library and platform version, and [Build from source](docs/building.md) builds and flashes an image.",
        "Nothing on a board stops it from taking a firmware you built.",
        "",
        "## Components",
        "",
        "| Component | Version | License | In | License text |",
        "|---|---|---|---|---|",
    ]
    for c in components:
        if c.get("ours"):
            continue
        files = ", ".join(link(n) for n in c["files"])
        out.append(f"| [{c['name']}]({c['source']}) | {c['version']} | {c['license']} | {in_images(c, found, chips)} | {files} |")
    out += ["", "## Copyright notices", ""]
    for c in components:
        if c.get("ours"):
            continue
        out.append(f"- {c['name']}: {c['copyright'].rstrip('.')}.")
        if c.get("note"):
            out.append(f"  {c['note']}")
    out.append("")
    return "\n".join(out)


def main():
    if len(sys.argv) != 2 or sys.argv[1] not in ("check", "write"):
        sys.exit(__doc__)
    chips = list(CHIPS)
    components = load_components()
    found, problems = gather(components, chips)
    if problems:
        print("\n".join(problems))
        sys.exit(1)
    text = render(components, found, chips)
    if sys.argv[1] == "write":
        with open(NOTICES, "w", encoding="utf-8", newline="\n") as f:
            f.write(text)
        print(f"NOTICES.md written: {sum(1 for c in components if not c.get('ours'))} components")
        return
    current = open(NOTICES, encoding="utf-8").read() if os.path.exists(NOTICES) else ""
    if current != text:
        sys.exit("NOTICES.md is out of date: run python tools/notices.py write")
    print(f"notices ok: every unit in {len(chips)} images is listed, NOTICES.md is current")


if __name__ == "__main__":
    main()
