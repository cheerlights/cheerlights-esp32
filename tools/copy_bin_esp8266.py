"""After each ESP8266 build, write release/cheerlights-firmware-esp8266.bin, the file that flashes at offset 0x0.

The ESP8266's firmware.bin already starts with its boot loader, so unlike the ESP32 builds (merge_bin.py) there is
nothing to merge: the release file is a copy, rebuilt whenever the firmware changes.
"""
import os
import shutil

Import("env")  # noqa: F821  PlatformIO provides this when run as an extra script

out = os.path.join(env.subst("$PROJECT_DIR"), "release", "cheerlights-firmware-esp8266.bin")  # noqa: F821
app = env.subst("$BUILD_DIR/${PROGNAME}.bin")  # noqa: F821


def copy(target, source, env):
    os.makedirs(os.path.dirname(out), exist_ok=True)
    shutil.copyfile(app, out)
    print(f"Release image: {out}")


copied = env.Command(out, [app], copy)  # noqa: F821
env.Default(copied)  # noqa: F821
