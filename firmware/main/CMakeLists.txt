# Wi-Fi, mDNS (espressif/mdns, main/idf_component.yml), the web pages, MCP, updates over Wi-Fi and
# the USB keyboard (espressif/usb_host_hid)
idf_component_register(
    SRCS "main.c" "core.c" "typist.c" "proto.c" "ch446q.c" "locks.c" "wifi.c" "web.c" "auth.c" "mcp.c"
         "usbkbd.c" "hidmap.c" "ota.c" "setup.c"
    INCLUDE_DIRS "."
    REQUIRES driver esp_driver_usb_serial_jtag esp_driver_uart nvs_flash esp_timer vfs
             esp_wifi esp_netif esp_event esp_http_server json usb app_update esp_https_ota esp_http_client mbedtls
             espressif__led_strip
    EMBED_TXTFILES "web/index.html" "web/keymap.html" "web/setup.html"
)
# The board build (idf.py -DBOARD=wifikey, make build BOARD=wifikey): its pins and its own parts
if(BOARD STREQUAL "wifikey")
    target_sources(${COMPONENT_LIB} PRIVATE "board.c")
    target_compile_definitions(${COMPONENT_LIB} PRIVATE BOARD_WIFIKEY=1)
endif()
# 40/80 starts open (40 columns): the 128D's own key decides until it is set here
target_compile_definitions(${COMPONENT_LIB} PRIVATE LOCK_4080_DEFAULT=0)
