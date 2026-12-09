# CMock-Mock für den GPIO-Treiber (driver/gpio.h) in den Host-Tests.
# Ersetzt im Testprojekt die Komponente esp_driver_gpio von ESP-IDF; der
# echte Header braucht HAL-Header, die es für das Ziel linux nicht gibt.
# stub_include/driver zusätzlich, weil der erzeugte Mock "gpio.h" ohne Ordner einbindet
idf_component_mock(INCLUDE_DIRS "stub_include" "stub_include/driver"
                   MOCK_HEADER_FILES "${CMAKE_CURRENT_LIST_DIR}/stub_include/driver/gpio.h")
