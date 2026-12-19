# Wrapper component: builds the same esp-32-vid6608-rmt sources, that the WiFi firmware uses
# (library copy inside the Tasmota submodule)
set(VID6608_LIB "${CMAKE_CURRENT_LIST_DIR}/../../../../firmware-wifi/tasmota/lib/libesp32/esp-32-vid6608-rmt")

if(NOT EXISTS "${VID6608_LIB}/src/esp32_vid6608_rmt.cpp")
    message(FATAL_ERROR "vid6608-rmt library not found, init submodules: git submodule update --init firmware-wifi/tasmota")
endif()

idf_component_register(
    SRCS "${VID6608_LIB}/src/esp32_vid6608_rmt.cpp"
    INCLUDE_DIRS "${VID6608_LIB}/src"
    REQUIRES esp_driver_rmt esp_driver_gpio
)
