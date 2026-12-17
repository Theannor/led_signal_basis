# led_signal_basis (ESP32-C3 / ESP32 / ESP32-C6)

Firmware for a WS2812B LED signal lamp, built with ESP-IDF.

## Hardware
- Board: ESP32 with built-in USB (port `/dev/ttyACM0`), 4 MB flash;
  here an ESP32-C3
- WS2812B strip, 24 LEDs, data on a configurable pin (e.g. **GPIO10**),
  color format GRB
- The strip is powered over USB → keep brightness at max. ~35/255,
  otherwise the current is not sufficient

## Environment & Commands
- ESP-IDF v6.1 in `~/esp/esp-idf`, target `esp32c3`
- Load the environment before every `idf.py` command. Claude uses bash/zsh:
  `. ~/esp/esp-idf/export.sh >/dev/null 2>&1 && idf.py build`
  (in my fish terminal: `. ~/esp/esp-idf/export.fish`)
- Build: `idf.py build`
- Flash: `idf.py -p /dev/ttyACM0 flash`
- **Do not start `idf.py monitor`**: it is interactive and blocks.
  To read output, at most use `timeout 15 idf.py -p /dev/ttyACM0 monitor`.
- Exit the monitor (for me): `Ctrl+T`, then `X`
- Host tests (Linux target, no board needed), in `test/host`:
  `idf.py set-target linux` once, then
  `idf.py build && ./build/led_signal_host_test.elf` (exit code 0 = all pass)
- CMock needs `ruby` (installed). The `led_strip` and `mdns` mocks in `test/host/components/`
  take their headers from `managed_components/` → run `idf.py reconfigure` in the root first
- Own mocks live in `test/host/components/` (led_strip, nvs_flash, esp_wifi, mdns, esp_driver_gpio,
  esp_http_server). Do not use
  `$IDF_PATH/tools/mocks/esp_wifi` or `lwip`: lwip's mock does not build on this host
- Known build warnings (not ours, do not "fix" in our code):
  - 5 CMake warnings from ESP-IDF's `component_validation.cmake` about
    esp_wifi/wpa_supplicant sharing private include folders
  - 1 CMake warning "Policy CMP0225 is not set" from `ExternalProject_Add(bootloader)`
    (CMake ≥ 4.5 with ESP-IDF v6.1; harmless, the bootloader has no install step;
    not fixed in ESP-IDF v6.1.1, release/v6.1, release/v6.2 or master as of 2026-12-03)
- Before every release: check whether these known warnings still appear
  (`idf.py reconfigure build`, all chips: C3, ESP32, C6). Remove any exception from this list
  that no longer occurs.

## Rules for Claude
- Ask for the target before the build
- Run `idf.py build` after every code change and fix any warnings.
- **Do not flash without being asked**: the board is connected to real hardware.
- Do not edit `sdkconfig` by hand. Persistent settings belong in
  `sdkconfig.defaults`; `sdkconfig` is generated from it.
- Add external libraries via `main/idf_component.yml`
  (`idf.py add-dependency ...`). Never edit `managed_components/` or
  `build/`, and do not commit them to Git.
- Pin numbers and configuration values as `#define` at the top of the file,
  not scattered around.
- No `git push`; at most `git commit`, and only if all existing tests pass.
- Do not change tests without asking.
- Always create new functions together with tests.
- Versioning: PEP 440, releases `YYYY.N`, set only by the Git tag `vYYYY.N`
  (`tools/project_version.cmake`). In between, builds are automatically
  `<next>.devN+g<hash>`. Never write version numbers into code or files by hand;
  do not create tags without being asked. After a new tag: `idf.py reconfigure`.
- Web UI is bilingual (German/English): every new visible text (pages, messages,
  API `error` texts) goes into both tables, `page_text_t` TEXT_DE/TEXT_EN in
  `web_form.c` and `web_msg_t` in `web_lang.c`, never as a hard-coded string.
  Format strings (`*_fmt`) need the same placeholders in the same order in both
  languages. Test new texts in both languages (`test/host/main/test_web_lang.c`).
- An English description for humans is kept in README.md and kept up to date.

## Code Style
- C, ESP-IDF style: 4 spaces, `snake_case`, comments in German
- Logging with `ESP_LOGI/W/E(TAG, ...)` instead of `printf`; one
  `static const char *TAG` per file
- Check return values of ESP-IDF functions: `ESP_ERROR_CHECK()` at startup,
  during operation log errors instead of crashing
- Wait only with `vTaskDelay(pdMS_TO_TICKS(ms))`, never busy loops
- Move longer-running work into separate FreeRTOS tasks, keep `app_main` lean
- Use Unity and CMock for the tests
