# led_signal_basis

Drives a WS2812B LED strip with an ESP32 (tested with an ESP32-C3 SuperMini and an ESP32 D1 mini; ESP32-C6 support is new), built with ESP-IDF v6.1.

Part of the LED signal project:

- **led_signal_basis** (this repository) – the firmware
- [led_signal_crystals](https://codeberg.org/Theannor/led_signal_crystals) – 3D-printed crystal case for a 4 × 4 LED matrix
- [led_signal_xmas_tree](https://github.com/Theannor/led_signal_xmas_tree) – 3D-printed LED Christmas tree (OpenSCAD), ESP32 hidden in the flower pot
- [led_signal_desktop_ble_controller](https://codeberg.org/Theannor/led_signal_desktop_ble_controller) – desktop app that sends your PC's status
  (muted, VPN, screen unlocked) to the lamp over Bluetooth or the REST API

At boot the ESP tries to join your Wi-Fi as a client. If that works, the strip
flashes green and then **twinkles** (see below). If not, the ESP opens its
own access point and blinks the password on the strip. In both modes a small
web site lets you set the Wi-Fi to join and the twinkle colors. The colors can
also be set over **Bluetooth LE** (see below). Several strips can be linked
with **ESP-NOW**: one gateway forwards its colors to receivers (see below).
Brightness is capped at 35/255.

A step-by-step guide for non-technical users, in German and English, is in
[docs/](docs/README.md): first the light modes with the push button (the main
use), then the optional Wi-Fi setup; the build also turns it into PDFs
(see [User guides as PDF](#user-guides-as-pdf)).

## Install a release on the ESP32

No ESP-IDF needed: download the firmware from the
[Releases](https://github.com/Theannor/led_signal_basis/releases) page and flash
it over USB. Every release has two files per chip:

| Board | First install | Update (keeps settings) |
|-------|---------------|-------------------------|
| ESP32-C3 (e.g. SuperMini) | `led_signal_basis-<version>-esp32c3-full.bin` at `0x0` | `led_signal_basis-<version>-esp32c3-app.bin` at `0x10000` |
| Classic ESP32 (e.g. D1 mini) | `led_signal_basis-<version>-esp32-full.bin` at `0x0` | `led_signal_basis-<version>-esp32-app.bin` at `0x10000` |
| ESP32-C6 | `led_signal_basis-<version>-esp32c6-full.bin` at `0x0` | `led_signal_basis-<version>-esp32c6-app.bin` at `0x10000` |

- **`-full.bin`** holds the bootloader, partition table and app in one file. It
  **erases all settings** (Wi-Fi, colors, Bluetooth name, ESP-NOW, LED pin;
  the access point gets a new password). Use it for a new board.
- **`-app.bin`** replaces only the firmware; all settings stay. It contains
  **no bootloader and no partition table**, so it only works at `0x10000` and only
  on a board that was set up with a `-full.bin` (2026.1 or newer). On any other
  board (new, erased, other firmware, an older self-built version) flash `-full.bin`
  once; see [The board does not boot after an update](#the-board-does-not-boot-after-an-update).

`SHA256SUMS` lists the checksums of all files (`sha256sum -c SHA256SUMS`).
The user guide for end users (light modes, Wi-Fi setup) is attached as PDF, too
(`anleitung.pdf` in German, `user-guide.pdf` in English; the version
is on the title page).

**Option A: in the browser** (Chrome or Edge, nothing to install)

1. Connect the board over USB and open the
   [ESP web flasher](https://espressif.github.io/esptool-js/).
2. Click **Connect** and pick the board's serial port. If no port shows up or the
   connection fails, hold the board's **BOOT** button while plugging it in.
3. Under *Flash Address* enter `0x0` (full image) or `0x10000` (app image),
   choose the file and click **Program**. Never use `0x0` for an app image: it
   overwrites the bootloader.
4. When it's done, press **RESET** or unplug and plug the board back in.

**Option B: on the command line** with [esptool](https://docs.espressif.com/projects/esptool/)
(`pip install esptool`, Python 3):

```sh
# First install (erases settings)
esptool --chip esp32c3 --port /dev/ttyACM0 write-flash 0x0 led_signal_basis-<version>-esp32c3-full.bin
# Update (keeps settings; never write -app.bin to 0x0)
esptool --chip esp32c3 --port /dev/ttyACM0 write-flash 0x10000 led_signal_basis-<version>-esp32c3-app.bin
```

For a classic ESP32, use `--chip esp32` and the `-esp32-` files, for an
ESP32-C6 `--chip esp32c6` and the `-esp32c6-` files. The port is
usually `/dev/ttyACM0` or `/dev/ttyUSB0` on Linux, `/dev/cu.usbmodem…` or
`/dev/cu.usbserial…` on macOS and `COM3` (etc.) on Windows. With esptool older
than v5, the command is `esptool.py … write_flash …`.

By default the strip's data line goes to GPIO10 (ESP32-C3), GPIO1 (ESP32-C6) or
GPIO21 (classic ESP32); another pin can be set on the web site later (see [Hardware](#hardware)).
After the first install, the board opens its own access point and shows the
password on the strip; [Access point](#access-point) explains how to set up
your Wi-Fi from there.

### The board does not boot after an update

The board restarts over and over after flashing `-app.bin`. The serial log
(115200 baud) shows the reason:

| Serial log | Cause |
|------------|-------|
| `Image length … doesn't fit in partition length 1048576` and `No bootable app partitions in the partition table` | The board still has a partition table with a 1 MiB app partition (ESP-IDF's default, e.g. from an older self-built version). The app is larger. |
| `invalid header: 0xffffffff`, repeated | There is no bootloader: the board is new or was erased. |
| `invalid header: …` (another value), repeated | The bootloader was overwritten, e.g. by `-app.bin` written to `0x0`. |

In all cases, flash the matching `-full.bin` to `0x0`. This **erases all settings**.
After that, updates with `-app.bin` work. The messages were observed on a classic
ESP32; on the ESP32-C3 and ESP32-C6 the wording can differ.

## Network modes

At every boot (devices set up as ESP-NOW receiver work differently, see
[ESP-NOW](#esp-now)):

1. No client Wi-Fi saved → **access point mode**.
2. Client Wi-Fi saved → try to connect for up to 15 s.
   - Connected → **client mode**: strip is green for 2 s, then twinkling.
   - Not connected → **access point mode**.

In client mode the ESP reconnects by itself after a drop-out. If it stays
offline for 2 minutes, it restarts and decides again (so it falls back to the
access point if your Wi-Fi is gone).

## Twinkling

Every LED runs on its own: it picks a random color, fades in from black to
that color, fades back out to black, then picks a new color.
Each fade takes a random time between 1 and 4 s (fade-in and fade-out of one
cycle take the same time). Because every LED has its own timing, the strip
quickly gets out of sync and looks like random twinkling.

The colors come from the **color palette** (up to 16 colors), set on the
"Farben" page, through the REST API or over Bluetooth (see below). With an empty palette
every LED picks any fully saturated hue. The palette is stored in flash (NVS)
and survives restarts. After a change each LED switches to the new palette
at the start of its next cycle; no restart needed. Palette colors are scaled
to the brightness cap, so dark colors are hardly visible.

**Switching the LEDs off:** a palette containing only black (`#000000`, e.g.
`{"colors":["#000000"]}`) turns all LEDs off at once. The strip is written
once; after that nothing is computed or sent, and the display only checks its
state every 500 ms (a new palette wakes it immediately). Setting colors again
starts the twinkling right away. Status signals (password, green flash, blue
search pulse) still show while off.

## Decoration mode (push button)

A push button between GPIO4 and GND (no resistor needed, the internal pull-up
is used) switches the lamp into a decoration mode, e.g. for a Christmas tree.
The button is debounced in software (it must be pressed steadily for 40 ms).
A short press counts when the button is released, so it can be told apart
from a long press.

- **First press** (normal operation): the board restarts without Wi-Fi,
  Bluetooth and ESP-NOW and starts with light mode 1. The request is kept in
  RTC memory only; nothing is written to flash.
- **Every further press** switches to the next light mode; after the last
  one it starts again with mode 1.
- **Back to normal operation:** switch the board off and on (power or
  button, see below). The decoration mode is not remembered.
- **Long press (3 s), in any mode:** switch off. The LEDs go dark at once;
  after the button is released the chip goes into deep sleep. The display
  task stops first, then the strip is cleared and released and its data line
  is held low during deep sleep (`led_output_park`), so a floating line
  cannot light up random LEDs. If the button is still held, the chip waits
  for the release, otherwise the low level would wake it at once.
- **Short press while off:** wakes the chip (GPIO4 low-level wakeup, works on
  all chips; the internal pull-up stays on in deep sleep). It boots normally
  (reset reason deep sleep, so never into the decoration mode); the waking
  press does not count as a press. Note: the LEDs themselves still draw a
  little standby current from the 5 V supply in deep sleep, and with the
  built-in USB of the ESP32-C3 and ESP32-C6 the serial port disappears while asleep (wake the
  board before flashing).

| # | Mode | Look |
|---|------|------|
| 1 | Candlelight | Warm white amber; every strand flickers on its own (each LED deviates only slightly), every 5–15 s a strand dips briefly to 40 %, like a candle in a draft |
| 2 | Golden stars | Dim warm white; now and then a single LED flashes up to gold or white within 0.35 s and fades out in 1.5–3 s; 12–30 s pause per LED, so only a few shine at once |
| 3 | Colored string | Every strand in one color (red, green, gold, blue); the strands "breathe" one after another (5 s, nearly dark at the low point), and at its darkest point a strand takes the next color, so the colors move around the tree |
| 4 | Red-gold-green | The tree slowly changes color: red → gold → green → gold → red, 20 s per step; the change climbs from the bottom to the top (5 s) |
| 5 | Snowfall | Faint cool blue-white; in every strand a white flake with a soft tail falls from top to bottom (0.4 s per LED), then a pause of 3–9 s |
| 6 | Embers | Red and orange glowing irregularly per strand, like a fireplace; brightest and most orange at the bottom; every 8–20 s a strand flares up to bright orange for about a second |
| 7 | Fireworks rocket | For New Year's Eve: a rocket with a random fully saturated color rises quickly in yellow-orange in a random strand (120 ms per LED, short tail); at the top the top LEDs of all strands light up in its color within 0.1 s; then the color falls slowly down all strands (0.35 s per LED, 1.2 s afterglow) and gets darker towards the bottom; after a random pause of 2–8 s the next rocket starts |

All modes use the same brightness cap (35/255) and, except for the rocket,
change slowly; nothing blinks hard. The LEDs of one strand sit behind the same light channel, which
mixes their light, so candlelight and embers flicker per strand rather than
per LED; otherwise the changes would cancel out in the channel. Brightness
curves run through a gamma curve (`led_level_perceived`, level² / 255), so
they stay visible in the dim range the brightness cap leaves.

**Strands:** the strip hangs on the tree in vertical strands that zigzag: the
first strand runs from the bottom up, the second from the top down, the third
up again, and so on. The number of strands follows from the LED count: 3 if
the count is divisible by 3 only (not by 4 or 5), 5 if divisible by 5 only,
otherwise 4 (e.g. 16, 12, 15, 20, 24, or a count divisible by none of them).
If the LEDs do not divide evenly, the first strands get one LED more.

## Light modes over Wi-Fi, Bluetooth and ESP-NOW

The same seven decoration modes as with the push button can be chosen while
Wi-Fi, Bluetooth and ESP-NOW keep running: on the **Lichtmodus** page
(`/modes`), through the [REST API](#rest-api-light-mode) or over
[Bluetooth](#bluetooth) (characteristic "Light mode").

- **Signal** (default) is the normal twinkling with the color palette; it is
  not changed in any way.
- A new mode applies at once, without saving or restart.
- **Signal wins:** every new color palette (web site, REST API, Bluetooth or
  ESP-NOW) switches back to Signal right away, on the gateway and on its
  receivers.
- Nothing is saved: after every restart Signal is active.
- Status signals (AP password, green flash, blue search pulse) still come first.
- A gateway forwards the mode to its ESP-NOW receivers at once; a receiver
  that missed it catches up with its next hello (see [ESP-NOW](#esp-now)).
  On a receiver itself the page and the API answer 403.

## Web site

| Mode | Address |
|------|---------|
| Client | `http://<hostname>.local` (default `http://led-signal-basis.local`) or the IP from your router |
| Access point | `http://192.168.4.1` or `http://<hostname>.local` |

The start page (`/`) depends on the mode: as a Wi-Fi client it shows the
**Farben** page, as an access point (also on ESP-NOW receivers) the **WLAN**
settings, so a new device can be set up right away.

The browser tab shows the hostname and the Bluetooth name, e.g.
`led-signal-basis / LED Signal – LED-Signal`, so several devices are easy to
tell apart (a Bluetooth name equal to the hostname is shown only once).

A menu at the top switches between four pages:

- **Farben** (`/colors`): the color palette as round color swatches. Click a
  swatch to pick its color, "×" removes it, the dashed "+" adds a random
  color, then "Speichern". The page itself uses the REST API below.
- **Lichtmodus** (`/modes`): one button per light mode, see
  [Light modes over Wi-Fi, Bluetooth and ESP-NOW](#light-modes-over-wi-fi-bluetooth-and-esp-now).
- **Status**, with two subpages:
  - **Betrieb** (`/status`): mode, IP address, hostname, ESP-NOW MAC address and
    firmware version.
  - **System** (`/system`): chip model and revision, CPU cores and clock, radio
    (Wi-Fi, Bluetooth LE, Bluetooth Classic), flash size; RAM total, free,
    lowest free since start and largest free block (PSRAM too, if the board has
    any); time since start, reason of the last restart (power on, firmware,
    deep sleep wake-up, watchdog, …) and ESP-IDF version. The values are read
    fresh on every page load.
- **Einstellungen**: the settings, split into subpages, see below.

The pages are in German or English. By default the device follows the
browser's language (`Accept-Language`): German if the browser prefers German
over English, English otherwise, and German when the browser sends no language
at all. The **DE | EN** switch in the header overrides this for that browser;
it stores the choice in a cookie (`lang`, kept for one year). Messages after
saving and the `error` texts of the REST API use the same language. The page
names below are the German ones; in English they are **Colors**, **Light mode**, **Status** (subpages **Operation** and
**System**) and **Settings**.

All pages share one stylesheet, `/style.css`, stored in flash and cached by
the browser for an hour. It follows the light/dark setting of the device and
needs no internet (no external fonts or libraries).

The Einstellungen menu item opens a second menu row (only on the settings
pages) with one subpage per topic: **WLAN** (`/wifi`), **Bluetooth** (`/ble`),
**ESP-NOW** (`/espnow`) and **LED-Strip** (`/led`). A subpage is only listed
when the device has that feature. Each subpage has its own "Speichern und neu
starten" button; after saving, the same subpage is shown again with the result.

The **WLAN** subpage has a form for:

- **Wi-Fi (SSID)**: the network to join. Empty = always access point.
- **Wi-Fi password**: empty = keep the saved one. Tick "offenes WLAN" for a
  network without password. The saved password is never shown.
- **Hostname**: 1–32 characters, letters, digits and `-` (used for DHCP and mDNS).

The **Bluetooth** subpage sets the Bluetooth device name (1–20 characters,
printable ASCII only, so no umlauts; default `LED Signal`).
The new name is used after the restart.

The **ESP-NOW** subpage sets the role of the device (see [ESP-NOW](#esp-now))
and shows its own ESP-NOW MAC address, which is also listed on the Status page.

The **LED-Strip** subpage sets the data pin and the number of LEDs. It is
shown in every mode, also on ESP-NOW receivers. The pin is picked from a list
of pins that are safe to use: ESP32-C3 GPIO 0, 1, 3, 5–7, 10 (no strapping, flash,
USB or UART pins), ESP32-C6 GPIO 0–3, 6, 7, 18–23 (GPIO10, 11 and 14 are missing
on some C6 packages) and classic ESP32 GPIO 13, 14, 16–19, 21–23, 25–27, 32, 33.
GPIO4 is reserved on all chips for a push button to GND (internal pull-up).
If the strip was set to GPIO4 by an older version, it falls back to the default pin.
The number of LEDs is 1–25; more LEDs need more current than USB can supply.
Both values take effect after the restart.

Spaces at the start or end of SSID and hostname are removed when saving
(phone keyboards often add one). The password is saved exactly as typed.

If the ESP cannot join the Wi-Fi, the serial log shows the reason, e.g.
`wifi_sta: Getrennt, Grund 201: WLAN nicht gefunden`. The ESP32-C3 and
ESP32-C6 only support 2.4 GHz networks.

"Speichern und neu starten" saves the settings in flash (NVS) and restarts the
ESP. The web site has no login yet: anyone on the same network can change it.

### REST API: color palette

| Method | Path | Body / response |
|--------|------|-----------------|
| `GET` | `/api/colors` | `{"colors":["#ff0000","#00ff00"]}` |
| `PUT` | `/api/colors` | Same format; saves the palette and returns it |

Colors are `#rrggbb` (the `#` is optional, upper or lower case). At most 16
colors; `{"colors":[]}` means random hues, `{"colors":["#000000"]}` turns
the LEDs off. A bare array `["#ff0000"]` is also
accepted. Errors return status 400 (or 500 if saving fails) with
`{"error":"..."}`. Examples:

```sh
curl http://led-signal-basis.local/api/colors
curl -X PUT -H 'Content-Type: application/json' \
     -d '{"colors":["#ff0000","#ff8000","#ffffff"]}' \
     http://led-signal-basis.local/api/colors
```

### REST API: light mode

```sh
curl http://led-signal-basis.local/api/mode
# {"mode":"signal"}
curl -X PUT -H 'Content-Type: application/json' -d '{"mode":"snow"}' http://led-signal-basis.local/api/mode
```

Names: `signal`, `candle`, `stars`, `string`, `fade`, `snow`, `ember`, `rocket`. An
unknown name or wrong JSON gives `400` with an `error` text.

### REST API: version

`GET /api/version` returns the firmware version, e.g. `{"version":"2026.1"}`
(see [Versioning](#versioning)).

## Bluetooth

The ESP advertises as a Bluetooth LE device (default name `LED Signal`, change
it on the Einstellungen → Bluetooth page). Bluetooth runs alongside Wi-Fi in both modes.

In **access point mode** (no client Wi-Fi), the first palette or light mode
written over Bluetooth shows on the strip right away (instead of the password) and switches
the access point, web site and mDNS off as soon as no device is connected to the
access point any more. Forwarding to ESP-NOW receivers keeps working. To reach
the access point again, switch the board off and on. In client Wi-Fi mode,
nothing is switched off.

There is no pairing: like the web site, anyone in range can change the colors.

| | UUID |
|---|---|
| Service "LED Signal Palette" | `a4ace06f-4b89-4738-86cf-f71f6f6d39e7` |
| Characteristic "Palette" (read, write with response) | `e5e16445-2813-4387-904d-6624f8aa0f03` |
| Characteristic "Light mode" (read, write with response) | `6504e676-fbfc-4052-9840-e1af0f75dc9e` |

The value of the characteristic is the palette in **binary**: 3 bytes per color
(red, green, blue), at most 16 colors = 48 bytes. 0 bytes means random hues.
Example: red and green = `FF 00 00 00 FF 00` (6 bytes).

- **Write**: sets the palette, saves it in flash and applies it at once (same
  as `PUT /api/colors`; the web site shows it too). A length that is not a
  multiple of 3 or more than 48 bytes is rejected with the ATT error
  "Invalid Attribute Value Length", and nothing changes. Values longer than
  the MTU (20 bytes by default) are sent as a long write; BLE libraries do this
  by themselves.
- **Read**: returns the current palette in the same format, including changes
  made on the web site.

The value of the **"Light mode"** characteristic is the mode name as ASCII
text without a terminating zero, the same names as in the
[REST API](#rest-api-light-mode): `signal`, `candle`, `stars`, `string`,
`fade`, `snow`, `ember`, `rocket` (e.g. `snow` = `73 6E 6F 77`).

- **Write**: switches at once, nothing is saved (same as `PUT /api/mode`; it
  is forwarded to ESP-NOW receivers). An empty value or one longer than 6 bytes
  is rejected with "Invalid Attribute Value Length", an unknown name with
  "Value Not Allowed" (ATT error 0x13); nothing changes.
- **Read**: returns the current mode, including changes from the web site.

Example script with Python and [bleak](https://github.com/hbldh/bleak)
(`pip install bleak`):

```sh
python tools/ble_set_colors.py "LED Signal" ff0000 00ff00   # set red and green
python tools/ble_set_colors.py "LED Signal"                 # read
python tools/ble_set_colors.py "LED Signal" --clear         # random hues
python tools/ble_set_colors.py "LED Signal" --mode snow     # light mode
```

Reading prints the palette and, on firmware that has it, the light mode. With
colors and `--mode` together, the palette is written first (it switches back
to Signal), then the mode.

## ESP-NOW

ESP-NOW lets ESPs send short messages to each other directly, without a router.
Every device has one of two roles (Einstellungen → ESP-NOW,
saved in flash, applied after the restart):

- **Gateway** (default): works as described above (Wi-Fi, web site, Bluetooth).
  Enter the **receivers** as a comma-separated list of MAC addresses
  (`aa:bb:cc:dd:ee:ff, 11:22:33:44:55:66`, `-` also works, at most 10).
  Every new palette and every light mode (web site, REST API or Bluetooth) is
  sent to all of them.
  An empty list means no forwarding.
- **Receiver**: takes colors and the light mode **only** over ESP-NOW from
  the one **gateway** MAC entered. No Wi-Fi client, no Bluetooth, no "Farben" page (it and
  `PUT /api/colors` answer with 403).

Use the MAC shown as "ESP-NOW-MAC" on the other device's page (it is also in the
serial log at boot: `main: ESP-NOW: MAC …`). It is the MAC of the Wi-Fi station
interface; the access point uses a different one, so don't take it from a
Wi-Fi scan.

**Receiver boot:** the receiver opens its access point for **60 seconds** with
the normal settings pages (password on the strip as usual). While a device
is connected, the access point stays open; 60 s after the last device has
left, the receiver switches the access point and web site off and starts
receiving. To change its settings later, switch it off and on again.

**Finding the channel:** ESP-NOW only works when both devices are on the same
Wi-Fi channel, and the gateway's channel is set by your router (or channel 1 in
access point mode). The receiver therefore tries channels 1–13 (country code
`DE`) in turn, sending a short "hello" to the gateway; the radio
acknowledgement tells it the right channel. While searching, the strip
**pulses blue**. Once found, it sends a hello every 30 s; if 3 in a row are not
acknowledged (router changed channel, gateway off) it searches again.

**Keeping in sync:** each hello carries a checksum of the receiver's palette
and light mode. If it differs from the gateway's, the gateway answers with its
palette and, unless it is Signal, its light mode, so a receiver that was off
or missed a message catches up within 30 s. Every palette from the gateway
switches a receiver to Signal first. Received palettes are saved in flash on
the receiver, too; the light mode is not (after a restart the receiver gets it
again with its first hello).

**Mixed firmware versions:** with Signal the checksum is the same as in older
versions. Older receivers ignore the light mode and keep twinkling; newer
receivers with an older gateway get palettes as before.

Notes:

- No encryption: a receiver only accepts messages from its gateway MAC, and a
  gateway only answers hellos from MACs in its list.
- With Bluetooth on, ESP-IDF requires Wi-Fi power saving on the gateway, so it
  can miss single hellos; the receiver repeats each hello 5 times per channel.
- All ESP-NOW timings are `#define`s at the top of `main/main.c`.

## Access point

- SSID: `led_signal_basis-XXXX` (WPA2), where `XXXX` are the last 4 hex digits
  of the ESP-NOW MAC, so several devices can be told apart
- Password: 16 letters, each `r`, `g` or `b`. It is created randomly on the
  first boot and stored in flash (NVS), so it stays the same after restarts.

**Reading the password from the strip** (while no device is connected):

The password is blinked one letter at a time, in 4 groups of 4 letters. All LEDs
show the same color, so it works with any number of LEDs, even a single one.
Each group is shown like this:

1. Short **white** blinks (0.3 seconds each) give the number of the group: one
   blink for group 1, up to four blinks for group 4.
2. After a pause come 4 color pulses of 1 second each, one per letter:
   red = `r`, green = `g`, blue = `b`. A dark gap (0.5 seconds) follows every
   pulse, so repeated letters can be told apart.
3. A longer pause ends the group.

After group 4 it starts over with group 1. One pass takes 38 seconds. If you
miss a group, just wait for its number to come round again.

Example: 1 × white, red, red, blue, green, 2 × white, … → password `rrbg…`

As soon as a device has joined, the strip twinkles. When the last device
leaves, the password is shown again.

Once a palette arrives over Bluetooth, the access point is switched off until
the next restart (see [Bluetooth](#bluetooth)).

**Reset everything** (new AP password, no client Wi-Fi, empty palette, default Bluetooth name, ESP-NOW gateway without receivers, default LED pin and count):
`idf.py -p /dev/ttyACM0 erase-flash`, then flash again.

## Hardware

- ESP32-C3 (e.g. SuperMini) with built-in USB (`/dev/ttyACM0`), or a classic ESP32
  (e.g. D1 mini, USB-serial chip, usually `/dev/ttyUSB0`), or an ESP32-C6 with built-in USB
  (`/dev/ttyACM0`); 4 MB flash, 1.5 MB app partition
  (`partitions_singleapp_large.csv`; NVS keeps its place, so settings survive the switch)
- WS2812B strip with 1–25 LEDs, GRB color order. By default 24 LEDs with data on
  GPIO10 (classic ESP32: GPIO21, ESP32-C6: GPIO1); pin and count can be changed on the web site
- A classic ESP32 works too (separate build, see "Build and flash"); the firmware detects
  the crystal frequency at startup, so boards with a 40 MHz or a 26 MHz crystal both work
- The strip is powered over USB, so brightness is capped at 35/255
- An ESP32-C6 works too (separate build, see "Build and flash"); it is built with size
  optimization (`-Os`), because Wi-Fi 6 makes the app too large for the partition otherwise
- Optional: push button from GPIO4 to GND for the decoration mode (all chips)

All fixed settings (default pin and LED count, selectable pins, brightness, timeouts, AP channel, animation
speed, default hostname, default Bluetooth name) are `#define`s at the top of `main/main.c`.

## Project layout

| Path | Content |
|------|---------|
| `main/` | Application: settings, boot flow (client, AP or decoration mode), `display`, `deco` and `button` FreeRTOS tasks |
| `components/led_signal/` | Hardware-independent logic: colors, rainbow and pulsing (`led_color.h`), twinkling (`led_twinkle.h`), decoration light modes and their names/JSON for the REST API (`led_deco.h`), button debouncing (`button_debounce.h`), short and long presses (`button_press.h`), color palette, its JSON and binary formats and checksum (`led_palette.h`), AP password (`led_password.h`), LED pin and count validation (`led_config.h`), Wi-Fi settings, AP SSID and Bluetooth name validation (`net_config.h`), form parsing and HTML pages (`web_form.h`), page language and messages in German and English (`web_lang.h`), ESP-NOW settings and MAC lists (`espnow_config.h`), ESP-NOW messages (`espnow_proto.h`), channel search (`espnow_scan.h`) |
| `components/system_info/` | Reads chip model, revision, cores, CPU clock, flash size, RAM, uptime and restart reason for the System page (`system_info_read()`, board only); chip names and restart reasons are mapped in host-tested code |
| `components/button_input/` | Push button input: GPIO with internal pull-up, read the level (`button_input.h`) |
| `components/led_output/` | Thin wrapper around the `espressif/led_strip` driver (SPI backend with DMA, so radio load does not cause flicker): `led_output_init()`, `led_output_show()`, and `led_output_park()` / `led_output_unpark()` to hold the data line low during deep sleep |
| `components/password_store/` | Loads the AP password from NVS, or creates and saves a new one |
| `components/config_store/` | Loads and saves the client Wi-Fi settings in NVS |
| `components/palette_store/` | Loads and saves the color palette in NVS |
| `components/ble_name_store/` | Loads and saves the Bluetooth device name in NVS |
| `components/led_store/` | Loads and saves the LED pin and count in NVS |
| `components/espnow_store/` | Loads and saves the ESP-NOW role and MAC addresses in NVS |
| `components/espnow_link/` | ESP-NOW radio: gateway (forward, answer hellos) and receiver (channel search, hellos, receive) tasks |
| `components/ble_api/` | Bluetooth palette read/write logic without the BLE stack (host-tested) |
| `components/ble_gatt/` | NimBLE glue: GATT service, advertising; forwards to `ble_api` (board only) |
| `components/wifi_ap/` | Starts the Wi-Fi access point, counts connected devices, remembers when the last one left, switches the access point off again |
| `components/wifi_sta/` | Joins a Wi-Fi as client with timeout, reconnects after drop-outs |
| `components/net_name/` | mDNS: `<hostname>.local` and the HTTP service; stop again |
| `components/web_server/` | HTTP server: `GET /` start page (colors as client, Wi-Fi settings as access point), `GET /wifi`, `/ble`, `/espnow`, `/led` settings subpages, `GET /status` and `GET /system` status subpages (operation, system info), `POST /config` save + restart, `GET /colors` palette page, `GET /style.css` stylesheet, `GET`/`PUT /api/colors` REST API, `POST /ble` Bluetooth name + restart, `POST /espnow` ESP-NOW role + restart, `POST /led` LED pin and count + restart, `GET /api/version` firmware version, `GET /modes` light mode page, `GET`/`PUT /api/mode` light mode |
| `docs/` | User guides for end users in German and English (Markdown) |
| `tools/` | `ble_set_colors.py`: example Bluetooth client (Python, bleak); `project_version.cmake`: version number from the Git tag; `docs_pdf.cmake`, `docs_links_to_pdf.lua`, `docs_pdf_style.typ`: user guides as PDF; `docs_booklet*`: A5 booklet version |
| `test/host/` | Unity + CMock tests that run on the Linux host, no board needed |

## Build and flash

```sh
. ~/esp/esp-idf/export.sh          # fish: . ~/esp/esp-idf/export.fish
idf.py build
idf.py -p /dev/ttyACM0 flash
```

**Classic ESP32** (needs the Xtensa toolchain: `~/esp/esp-idf/install.sh esp32`).
It has its own build folder and sdkconfig, so the ESP32-C3 build stays as it
is. Extra settings are in `sdkconfig.defaults.esp32`. Don't use
`idf.py set-target`: it deletes the C3's `sdkconfig`.

```sh
idf.py -B build_esp32 -D SDKCONFIG=sdkconfig.esp32 -D IDF_TARGET=esp32 build
idf.py -B build_esp32 -D SDKCONFIG=sdkconfig.esp32 -p /dev/ttyACM0 flash
```

**ESP32-C6**: the same way, with its own build folder and sdkconfig; extra
settings are in `sdkconfig.defaults.esp32c6`.

```sh
idf.py -B build_esp32c6 -D SDKCONFIG=sdkconfig.esp32c6 -D IDF_TARGET=esp32c6 build
idf.py -B build_esp32c6 -D SDKCONFIG=sdkconfig.esp32c6 -p /dev/ttyACM0 flash
```

### User guides as PDF

Every build also turns the user guides in `docs/` into PDFs in `build/docs/`
(`anleitung.pdf`, `user-guide.pdf`), with the firmware version as
subtitle. They are only rebuilt when a guide, the style or the version changes.
This needs [Pandoc](https://pandoc.org/) and [Typst](https://typst.app/)
(Arch: `pacman -S pandoc-cli typst`). Without them the build prints
`Anleitungen als PDF: übersprungen` and builds the firmware as usual.
Links between the guides point to the other PDF.

Each guide is also built in A5 as a booklet to print on A4:

- `anleitung-booklet.pdf`, `user-guide-booklet.pdf`: two A5 pages per A4
  landscape page, already in booklet order. Print **double-sided, flip on the
  short edge**, at **actual size** (no "fit to page"). Stack the sheets in
  print order, fold them in the middle, done (staple if you like).
  Missing pages up to the next multiple of 4 stay blank at the end.

  On Linux (CUPS), from the project folder:

  ```sh
  lp -o media=A4 -o sides=two-sided-short-edge build/docs/anleitung-booklet.pdf
  lp -o media=A4 -o sides=two-sided-short-edge build/docs/user-guide-booklet.pdf
  ```

  `lp` prints on the default printer (`lpstat -d` shows it); add
  `-d <printer>` for another one (`lpstat -p` lists them).
- `anleitung-a5.pdf`, `user-guide-a5.pdf`: the same A5 pages one by one,
  e.g. for the screen.

Font size and margins of the A5 version are in `tools/docs_booklet.yaml`;
they are chosen so each guide fits on 8 A5 pages (2 A4 sheets).

## Versioning

The firmware version follows [PEP 440](https://packaging.python.org/en/latest/specifications/version-specifiers/#version-specifiers)
with calendar-based releases `YYYY.N`: the year, then a running number that
starts at 1 each year (`2026.1`, `2026.2`, …, `2027.1`).

The version comes from the Git tag; no file has to be edited. To make a
release, tag the commit and build:

```sh
git tag v2026.1
```

Every build after a release is a PEP 440 *developmental release* of the next
one, numbered by the commits since the tag. If the build year is newer than
the last release, the next release is `<year>.1`. `tools/project_version.cmake`
works this out from `git describe` at build time:

| State | Version |
|-------|---------|
| On tag `v2026.1` | `2026.1` |
| 1 commit after the tag | `2026.2.dev1+gabc1234` |
| 3 commits after the tag | `2026.2.dev3+gdef5678` |
| Uncommitted changes | `2026.2.dev3+gdef5678.dirty` |
| Last tag `v2026.4`, built in 2027 | `2027.1.dev3+gdef5678` |
| No `vYYYY.N` tag yet (42 commits) | `<year>.1.dev42+gabc1234` |
| No Git | `0+unknown` |

They sort as expected: `2026.1 < 2026.2.dev1 < 2026.2.dev3 < 2026.2`. One
commit per feature (or squash-merged feature branches) makes `devN` count
features. The part after `+` (commit, uncommitted changes) is a PEP 440
*local version*.

The version appears in the boot log (`main: led_signal_basis Version 2026.1`),
on the *Status* page (*Betrieb*), and at `GET /api/version`.
CMake only reads the tag when the project is configured: after setting a new
tag, run `idf.py reconfigure` (or a clean build) so the version is updated.

### Publishing a release on GitHub

On a clean working tree with all tests passing, and with Pandoc and Typst
installed for the user guides (see [User guides as PDF](#user-guides-as-pdf);
version `2026.1` as example):

```sh
git tag -a v2026.1 -m "Release 2026.1"

# Build all chips; reconfigure reads the new tag. merge-bin writes merged-binary.bin
idf.py reconfigure build merge-bin
idf.py -B build_esp32 -D SDKCONFIG=sdkconfig.esp32 -D IDF_TARGET=esp32 reconfigure build merge-bin
idf.py -B build_esp32c6 -D SDKCONFIG=sdkconfig.esp32c6 -D IDF_TARGET=esp32c6 reconfigure build merge-bin

# Collect the files under the names used in "Install a release"
V=2026.1; mkdir -p dist
cp build/merged-binary.bin        dist/led_signal_basis-$V-esp32c3-full.bin
cp build/led_signal_basis.bin     dist/led_signal_basis-$V-esp32c3-app.bin
cp build_esp32/merged-binary.bin  dist/led_signal_basis-$V-esp32-full.bin
cp build_esp32/led_signal_basis.bin dist/led_signal_basis-$V-esp32-app.bin
cp build_esp32c6/merged-binary.bin  dist/led_signal_basis-$V-esp32c6-full.bin
cp build_esp32c6/led_signal_basis.bin dist/led_signal_basis-$V-esp32c6-app.bin
# Guides without version in the name, so the links between them work
cp build/docs/anleitung.pdf build/docs/user-guide.pdf dist/
(cd dist && sha256sum *.bin *.pdf > SHA256SUMS)

git push origin main v2026.1
gh release create v2026.1 dist/* --title "2026.1" --generate-notes
```

The build log must show `Projektversion (PEP 440): 2026.1`. With a `.devN` or
`.dirty` version, the tree is not exactly on the tag. It must also show
`Anleitungen als PDF: …/build/docs`; `Anleitungen als PDF: übersprungen` means
Pandoc or Typst is missing and the release would have no user guides. `dist/` is not committed.
Instead of `gh`, the release can also be created on the GitHub web page
(*Releases → Draft a new release*, choose the tag, attach the files from `dist/`).

## Run the tests

Requirements: Ruby (used by CMock to generate the mocks).

The tests use the ESP-IDF `linux` target and run on the PC. Some mocks read
their headers from the main project's `managed_components/`, so the main
project must have been configured once (`idf.py build` or
`idf.py reconfigure` in the project root).

```sh
cd test/host
idf.py set-target linux            # only once
idf.py build && ./build/led_signal_host_test.elf
```

The exit code is 0 when all tests pass.

Mocks in `test/host/components/`: `led_strip`, `nvs_flash`, `mdns`,
`esp_http_server`, `esp_driver_gpio` (only `gpio_config()`, `gpio_get_level()`,
`gpio_set_level()`, `gpio_hold_en()`, `gpio_hold_dis()` and
`gpio_deep_sleep_hold_en()` from a reduced `driver/gpio.h`; the real header needs HAL headers that do not
exist for the Linux target) and `esp_wifi` (only `esp_wifi.h`, `esp_wifi_default.h` and `esp_now.h`;
ESP-IDF's own Wi-Fi mock needs lwip, which does not build on the Linux host).
`esp_event`, `esp_netif` and `http_parser` use ESP-IDF's mocks from
`$IDF_PATH/tools/mocks`. The `led_strip` and `mdns` mocks read their headers
from the main project's `managed_components/`.

## Known build messages

`idf.py build` in the root prints 5 CMake warnings from `component_validation.cmake`
about private include folders shared between ESP-IDF's own `esp_wifi` and
`wpa_supplicant` components. They come from ESP-IDF v6.1, not from this project.

## License

Copyright (C) 2026 Theannor

This project is licensed under the GNU General Public License v3.0 or later
(`GPL-3.0-or-later`), see [LICENSE](LICENSE).
Dependencies fetched by the ESP-IDF component manager (`managed_components/`) and
ESP-IDF itself keep their own licenses.
