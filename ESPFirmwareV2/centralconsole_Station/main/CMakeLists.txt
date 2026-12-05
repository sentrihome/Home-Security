idf_component_register(SRCS "mdns.cpp" "httpendpoints.cpp" "keypad.cpp" "core.cpp" "jsonhandler.cpp" "app_uart.cpp" "connectivity_esp.cpp" "main.cpp"
                            "storage.cpp"
                            "display.cpp"
                            "uielements.c"
                            "pair.cpp"
                       PRIV_REQUIRES spi_flash
                       INCLUDE_DIRS "."
                       REQUIRES espressif__arduino-esp32 TFT_eSPI esp_wifi
                       espressif__mdns esp_netif
                       nvs_flash esp_event esp_http_server esp_driver_uart
                       esp_driver_gpio)