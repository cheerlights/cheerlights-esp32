# Third-party notices

<!-- Written by tools/notices.py from licenses/components.json. Edit that file, then run: python tools/notices.py write -->

The firmware's own code is under the MIT license ([LICENSE](LICENSE)).
The firmware images built from it, the files on the [releases](https://github.com/cheerlights/cheerlights-firmware/releases) page and the ones the install page flashes, also contain the open-source software below, each under its own license.
Each license text is in [licenses/](licenses/), and each release attaches them as `cheerlights-firmware-licenses.zip`.

## Changing the LGPL libraries

Arduino-ESP32 and the Arduino core for ESP8266 (with its LittleFS library) are under the GNU Lesser General Public License 2.1, and Adafruit NeoPixel under version 3.
You may change any of them and build the firmware with your version.
The source of every release is its tag in this repository, `platformio.ini` pins every library and platform version, and [Build from source](docs/building.md) builds and flashes an image.
Nothing on a board stops it from taking a firmware you built.

## Components

| Component | Version | License | In | License text |
|---|---|---|---|---|
| [Arduino core for ESP32 (Arduino-ESP32)](https://github.com/espressif/arduino-esp32/tree/3.3.12) | 3.3.12 | LGPL-2.1-or-later | ESP32, ESP32-S3, ESP32-C3, ESP32-C5, ESP32-C6, ESP32-H2 | [LGPL-2.1.txt](licenses/LGPL-2.1.txt) |
| [Arduino core for ESP8266](https://github.com/esp8266/Arduino/tree/3.1.2) | 3.1.2 | LGPL-2.1-or-later | ESP8266 | [LGPL-2.1.txt](licenses/LGPL-2.1.txt) |
| [ESP8266mDNS (LEAmDNS), in the Arduino core for ESP8266](https://github.com/esp8266/Arduino/tree/3.1.2/libraries/ESP8266mDNS) | 3.1.2 | MIT | ESP8266 | [ESP8266mDNS-LICENSE.txt](licenses/ESP8266mDNS-LICENSE.txt) |
| [LittleFS for ESP8266, with littlefs 2.5, in the Arduino core for ESP8266](https://github.com/esp8266/Arduino/tree/3.1.2/libraries/LittleFS) | 3.1.2 (littlefs 2.5) | LGPL-2.1-or-later AND BSD-3-Clause | ESP8266 | [LGPL-2.1.txt](licenses/LGPL-2.1.txt), [littlefs-LICENSE.md](licenses/littlefs-LICENSE.md) |
| [Adafruit NeoPixel](https://github.com/adafruit/Adafruit_NeoPixel/tree/1.15.5) | 1.15.5 | LGPL-3.0-or-later | every image | [LGPL-3.0.txt](licenses/LGPL-3.0.txt), [GPL-3.0.txt](licenses/GPL-3.0.txt) |
| [NimBLE-Arduino (includes Apache Mynewt NimBLE)](https://github.com/h2zero/NimBLE-Arduino/tree/2.5.2) | 2.5.2 | Apache-2.0 | ESP32, ESP32-S3, ESP32-C3, ESP32-C5, ESP32-C6, ESP32-H2 | [NimBLE-Arduino-LICENSE.txt](licenses/NimBLE-Arduino-LICENSE.txt), [NimBLE-Arduino-NOTICE.txt](licenses/NimBLE-Arduino-NOTICE.txt) |
| [PubSubClient](https://github.com/knolleary/pubsubclient/tree/v2.8) | 2.8 | MIT | ESP32, ESP32-S3, ESP32-C3, ESP32-C5, ESP32-C6, ESP8266 | [PubSubClient-LICENSE.txt](licenses/PubSubClient-LICENSE.txt) |
| [ArduinoJson](https://github.com/bblanchon/ArduinoJson/tree/v7.4.3) | 7.4.3 | MIT | every image | [ArduinoJson-LICENSE.txt](licenses/ArduinoJson-LICENSE.txt) |
| [LovyanGFX (the T-Display image only), with parts from Adafruit GFX, Adafruit ILI9341, and TFT_eSPI](https://github.com/lovyan03/LovyanGFX/tree/1.2.34) | 1.2.34 | BSD-2-Clause AND MIT | ESP32 | [LovyanGFX-license.txt](licenses/LovyanGFX-license.txt) |
| [CheerLights Pixel, the font for scrolling text](https://github.com/cheerlights/cheerlights-pixel-font/tree/v1.0.0) | 1.0.0 | OFL-1.1 | every image | [CheerLightsPixel-OFL.txt](licenses/CheerLightsPixel-OFL.txt) |
| [Source Sans 3 font (the T-Display's screen, in lib/screen/fonts.cpp)](https://github.com/adobe-fonts/source-sans) | as in fonts/ | OFL-1.1 | ESP32 (the T-Display's screen) | [SourceSans3-LICENSE.md](fonts/SourceSans3-LICENSE.md) |
| [ESP-IDF, Espressif's framework, built into Arduino-ESP32 3.3.12 (components and their binary libraries)](https://github.com/espressif/esp-idf/tree/v5.5.5) | v5.5.5 | Apache-2.0 | ESP32, ESP32-S3, ESP32-C3, ESP32-C5, ESP32-C6, ESP32-H2 | [Apache-2.0.txt](licenses/Apache-2.0.txt), [ESP-IDF-COPYRIGHT.rst](licenses/ESP-IDF-COPYRIGHT.rst) |
| [lwIP TCP/IP stack (Espressif's esp-lwip, in ESP-IDF v5.5.5)](https://github.com/espressif/esp-lwip/tree/fd432e4ee2cfb7f7f1c7eb7227e0173412e7b84e) | esp-lwip fd432e4 | BSD-3-Clause | ESP32, ESP32-S3, ESP32-C3, ESP32-C5, ESP32-C6, ESP32-H2 | [lwIP-COPYING.txt](licenses/lwIP-COPYING.txt) |
| [FreeRTOS kernel (in ESP-IDF v5.5.5)](https://github.com/espressif/esp-idf/tree/v5.5.5/components/freertos) | ESP-IDF v5.5.5 | MIT | ESP32, ESP32-S3, ESP32-C3, ESP32-C5, ESP32-C6, ESP32-H2 | [FreeRTOS-Kernel-LICENSE.md](licenses/FreeRTOS-Kernel-LICENSE.md), [Apache-2.0.txt](licenses/Apache-2.0.txt) |
| [wpa_supplicant (in ESP-IDF v5.5.5)](https://github.com/espressif/esp-idf/tree/v5.5.5/components/wpa_supplicant) | ESP-IDF v5.5.5 | BSD-3-Clause | ESP32, ESP32-S3, ESP32-C3, ESP32-C5, ESP32-C6 | [wpa_supplicant-COPYING.txt](licenses/wpa_supplicant-COPYING.txt), [wpa_supplicant-README.txt](licenses/wpa_supplicant-README.txt) |
| [FreeBSD net80211, in Espressif's Wi-Fi library (libnet80211, in ESP-IDF v5.5.5)](https://github.com/espressif/esp32-wifi-lib) | ESP-IDF v5.5.5 | BSD (as stated in ESP-IDF-COPYRIGHT.rst) | ESP32, ESP32-S3, ESP32-C3, ESP32-C5, ESP32-C6 | [ESP-IDF-COPYRIGHT.rst](licenses/ESP-IDF-COPYRIGHT.rst) |
| [cJSON (in ESP-IDF v5.5.5 and the espressif/cjson component 1.7.19)](https://github.com/DaveGamble/cJSON/tree/b2890c8d76bbb64e710585ebc0a917196b9c67e7) | cJSON b2890c8 | MIT | ESP32, ESP32-S3, ESP32-C3, ESP32-C5, ESP32-C6 | [cJSON-LICENSE.txt](licenses/cJSON-LICENSE.txt) |
| [TLSF memory allocator (in ESP-IDF v5.5.5, components/heap)](https://github.com/espressif/tlsf/tree/2867f6883a12920b1969ff9624c0ab0e4185c2ce) | espressif/tlsf 2867f68 | BSD-3-Clause | ESP32, ESP32-S3, ESP32-C3, ESP32-C5, ESP32-C6, ESP32-H2 | [TLSF-LICENSE.txt](licenses/TLSF-LICENSE.txt) |
| [Newlib C library (libc and libm, from Espressif's toolchain and ESP-IDF v5.5.5)](https://github.com/espressif/esp-idf/tree/v5.5.5/components/newlib) | ESP-IDF v5.5.5 | BSD and similar, per file | ESP32, ESP32-S3, ESP32-C3, ESP32-C5, ESP32-C6, ESP32-H2 | [newlib-COPYING.NEWLIB.txt](licenses/newlib-COPYING.NEWLIB.txt) |
| [GCC runtime libraries (libgcc, libstdc++), from Espressif's toolchain](https://github.com/espressif/crosstool-NG) | toolchain of Arduino-ESP32 3.3.12 | GPL-3.0-or-later WITH GCC-exception-3.1 | ESP32, ESP32-S3, ESP32-C3, ESP32-C5, ESP32-C6, ESP32-H2 | [GPL-3.0.txt](licenses/GPL-3.0.txt) |
| [ESP8266 NONOS SDK, Espressif's Wi-Fi and system libraries, as the Arduino core for ESP8266 3.1.2 ships them (NONOSDK22x_190703)](https://github.com/esp8266/Arduino/tree/3.1.2/tools/sdk/lib/NONOSDK22x_190703) | 2.2.x (190703) | Espressif MIT License (for the ESP8266 only) | ESP8266 | [ESP8266-NONOS-SDK-License.txt](licenses/ESP8266-NONOS-SDK-License.txt), [wpa_supplicant-COPYING.txt](licenses/wpa_supplicant-COPYING.txt) |
| [lwIP 2.1.3 with the glue that links it to the ESP8266 SDK (lwip2), in the Arduino core for ESP8266](https://github.com/esp8266/Arduino/tree/3.1.2/tools/sdk/lwip2) | 2.1.3 (glue 1.2) | BSD-3-Clause | ESP8266 | [lwIP-COPYING.txt](licenses/lwIP-COPYING.txt) |
| [Xtensa HAL (libhal), in the ESP8266 SDK](https://github.com/esp8266/Arduino/tree/3.1.2/tools/sdk/lib) | (as shipped in the Arduino core for ESP8266 3.1.2) | MIT | ESP8266 | [Xtensa-HAL-LICENSE.txt](licenses/Xtensa-HAL-LICENSE.txt) |
| [Newlib C library (libc and libm), from the ESP8266 toolchain (esp-quick-toolchain)](https://github.com/earlephilhower/esp-quick-toolchain) | 4.0.0 | BSD and similar, per file | ESP8266 | [newlib-COPYING.NEWLIB.txt](licenses/newlib-COPYING.NEWLIB.txt) |
| [GCC runtime libraries (libgcc, libstdc++), from the ESP8266 toolchain (esp-quick-toolchain)](https://github.com/earlephilhower/esp-quick-toolchain) | 10.3.0 | GPL-3.0-or-later WITH GCC-exception-3.1 | ESP8266 | [GPL-3.0.txt](licenses/GPL-3.0.txt) |

## Copyright notices

- Arduino core for ESP32 (Arduino-ESP32): Copyright (c) Espressif Systems and the Arduino-ESP32 contributors.
- Arduino core for ESP8266: Copyright (c) Ivan Grokhotkov and the ESP8266 Arduino core contributors.
- ESP8266mDNS (LEAmDNS), in the Arduino core for ESP8266: Copyright (c) 2018, LaborEtArs.
- LittleFS for ESP8266, with littlefs 2.5, in the Arduino core for ESP8266: Copyright (c) 2019 Earle F. Philhower, III (the wrapper); Copyright (c) 2022, The littlefs authors, and Copyright (c) 2017, Arm Limited (littlefs).
- Adafruit NeoPixel: Written by Phil Burgess for Adafruit Industries, with contributions by PJRC, Michael Miller and other members of the open source community.
- NimBLE-Arduino (includes Apache Mynewt NimBLE): Copyright 2020-2026 Ryan Powell and esp-nimble-cpp, NimBLE-Arduino contributors; parts from esp32-snippets, Copyright 2017 Neil Kolban; Apache Mynewt NimBLE, Copyright 2015-2018 The Apache Software Foundation.
- PubSubClient: Copyright (c) 2008-2020 Nicholas O'Leary.
- ArduinoJson: Copyright © 2014-2026, Benoit BLANCHON.
- LovyanGFX (the T-Display image only), with parts from Adafruit GFX, Adafruit ILI9341, and TFT_eSPI: Copyright (c) 2020 lovyan03; Copyright (c) 2012 Adafruit Industries; Copyright (c) 2020 Bodmer.
- CheerLights Pixel, the font for scrolling text: Copyright 2026 The CheerLights Pixel Font Authors.
- Source Sans 3 font (the T-Display's screen, in lib/screen/fonts.cpp): Copyright 2010-2024 Adobe (http://www.adobe.com/), with Reserved Font Name 'Source'.
- ESP-IDF, Espressif's framework, built into Arduino-ESP32 3.3.12 (components and their binary libraries): Copyright (C) 2015-2023 Espressif Systems; third-party parts as listed in ESP-IDF-COPYRIGHT.rst.
- lwIP TCP/IP stack (Espressif's esp-lwip, in ESP-IDF v5.5.5): Copyright (c) 2001, 2002 Swedish Institute of Computer Science.
- FreeRTOS kernel (in ESP-IDF v5.5.5): Copyright (C) 2017 Amazon.com, Inc. or its affiliates; Espressif's changes Apache-2.0.
- wpa_supplicant (in ESP-IDF v5.5.5): Copyright (c) 2002-2022, Jouni Malinen <j@w1.fi> and contributors.
- FreeBSD net80211, in Espressif's Wi-Fi library (libnet80211, in ESP-IDF v5.5.5): Copyright (C) 2004-2008 Sam Leffler, Errno Consulting.
- cJSON (in ESP-IDF v5.5.5 and the espressif/cjson component 1.7.19): Copyright (c) 2009-2017 Dave Gamble and cJSON contributors.
- TLSF memory allocator (in ESP-IDF v5.5.5, components/heap): Copyright (c) 2006-2016 Matthew Conte.
- Newlib C library (libc and libm, from Espressif's toolchain and ESP-IDF v5.5.5): Copyright the respective parties, as listed in newlib-COPYING.NEWLIB.txt.
- GCC runtime libraries (libgcc, libstdc++), from Espressif's toolchain: Copyright (C) Free Software Foundation, Inc.
  The GCC Runtime Library Exception lets a program compiled with GCC carry these libraries under the program's own license; they are listed so the list is complete.
- ESP8266 NONOS SDK, Espressif's Wi-Fi and system libraries, as the Arduino core for ESP8266 3.1.2 ships them (NONOSDK22x_190703): Copyright (c) 2015 Espressif Systems (Shanghai) Pte Ltd.
  Its Wi-Fi libraries carry code from wpa_supplicant (BSD-3-Clause, license text attached) and from FreeBSD's net80211 (BSD).
- lwIP 2.1.3 with the glue that links it to the ESP8266 SDK (lwip2), in the Arduino core for ESP8266: Copyright (c) 2001, 2002 Swedish Institute of Computer Science (lwIP); the glue by its authors, under the same terms.
- Xtensa HAL (libhal), in the ESP8266 SDK: Copyright (c) 1999-2010 Tensilica Inc.
- Newlib C library (libc and libm), from the ESP8266 toolchain (esp-quick-toolchain): Copyright (c) the newlib contributors, as listed in COPYING.NEWLIB.
- GCC runtime libraries (libgcc, libstdc++), from the ESP8266 toolchain (esp-quick-toolchain): Copyright (c) Free Software Foundation, Inc.
