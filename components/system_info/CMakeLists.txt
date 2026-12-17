# Zuordnungen (Chip-Name, Neustart-Grund) laufen auch im Host-Test; das Auslesen
# der Hardware nur auf dem Chip
if(IDF_TARGET STREQUAL "linux")
    idf_component_register(SRCS "system_info_map.c"
                           INCLUDE_DIRS "include"
                           REQUIRES led_signal esp_hw_support esp_system)
else()
    idf_component_register(SRCS "system_info_map.c" "system_info.c"
                           INCLUDE_DIRS "include"
                           REQUIRES led_signal esp_hw_support esp_system
                           PRIV_REQUIRES heap spi_flash esp_timer log)
endif()
