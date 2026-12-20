/*
  user_config_override.h - user configuration overrides my_user_config.h for Tasmota

  Copyright (C) 2021  Theo Arends

  This program is free software: you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published by
  the Free Software Foundation, either version 3 of the License, or
  (at your option) any later version.

  This program is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#ifndef _USER_CONFIG_OVERRIDE_H_
#define _USER_CONFIG_OVERRIDE_H_

/*****************************************************************************************************\
 * USAGE:
 *   To modify the stock configuration without changing the my_user_config.h file:
 *   (1) copy this file to "user_config_override.h" (It will be ignored by Git)
 *   (2) define your own settings below
 *
 ******************************************************************************************************
 * ATTENTION:
 *   - Changes to SECTION1 PARAMETER defines will only override flash settings if you change define CFG_HOLDER.
 *   - Expect compiler warnings when no ifdef/undef/endif sequence is used.
 *   - You still need to update my_user_config.h for major define USE_MQTT_TLS.
 *   - All parameters can be persistent changed online using commands via MQTT, WebConsole or Serial.
\*****************************************************************************************************/

// Customizations, if any
#if __has_include("user/galoped.h")
	#include "user/galoped.h"
#endif

// Main Galoped project defines
#undef PROJECT
#define PROJECT "galoped"

#undef MQTT_TOPIC
#define MQTT_TOPIC PROJECT "_%06X"

#undef FRIENDLY_NAME
#define FRIENDLY_NAME "Galoped"

// Enabke custom Galoped UI (not part of original Tasmota)
#define USE_GALOPED

// Advanced animation modules for RGB
#define USE_BERRY_ANIMATION

// Required features for this project:
// [I2cDriver43] Enable AHT20/AM2301B instead of AHT1x humidity and temperature sensor (I2C address 0x38) (+0k8 code)
#ifndef USE_AHT2x
    #define USE_AHT2x
#endif
// [I2cDriver10] Enable BMP085/BMP180/BMP280/BME280 sensors (I2C addresses 0x76 and 0x77) (+4k4 code)
#ifndef USE_BMP
    #define USE_BMP
#endif
// Add support for SenseAir K30, K70 and S8 CO2 sensor (+2k3 code)
#ifndef USE_SENSEAIR
    #define USE_SENSEAIR
#endif


// Enable WS2812 leds number (any HW model)
#undef WS2812_LEDS
// If RGB backlight is used, it will have 40 LED's
#define WS2812_LEDS 40

// Defaults, apply on flash reset
// Apply default backlight options, i.e. color and level
// Default color: #4D3912
#define GALOPED_DEFAULT_CMD "Power1 ON;Dimmer1 30;Color1 4D3912"

// Define chipset here
#if CONFIG_IDF_TARGET_ESP32
#define GALOPED_PLATFORM_ESP32
#elif CONFIG_IDF_TARGET_ESP32C6
#define GALOPED_PLATFORM_ESP32C6
// Disable RMT for TasmotaLED on c6 platform (only 2 RMT channels)
#define TASMOTALED_HARDWARE_RMT 0
#elif CONFIG_IDF_TARGET_ESP32S3
#define GALOPED_PLATFORM_ESP32S3
// Disable RMT for TasmotaLED on s3 platform (only 2 RMT channels)
#define TASMOTALED_HARDWARE_RMT 0
#else
#error "Unsupported platform"
#endif

// Defined Galoped models for pre-configuration
// Hardware (PCB) version:
//   1 - Galoped-S: ESP32 DevKit / ESP32-C6 / ESP32-S3 SuperMini boards (PCB v1 and v2)
//   3 - Galoped-C: ESP32-S3-WROOM-1 / ESP32-C6-WROOM-1 module on board (PCB v3)
#ifndef GALOPED_VERSION
#   define GALOPED_VERSION 1  // Default is the legacy board
#endif
#if GALOPED_VERSION == 3
#   if !defined(GALOPED_PLATFORM_ESP32S3) && !defined(GALOPED_PLATFORM_ESP32C6)
#       error "Galoped v3 is supported on ESP32-S3 and ESP32-C6 only"
#   endif
#elif GALOPED_VERSION != 1
#   error "Unsupported GALOPED_VERSION value (1 or 3)"
#endif

// Axis count (1 or 2)
#ifndef GALOPED_AXIS
#   define GALOPED_AXIS 1  // Default is single-axis
#endif

// Add support for VID6608 Automotive analog gauge driver (+0k7 code)
#define USE_VID6608

// Use HW RMT driver
#define VID6608_RMT 1

// Reset VID6608 on init (default: true), change if you control this manually
// Starting from 2026-04-03: reset is controlled from FW Galoped driver
#define VID6608_RESET_ON_INIT 0

// The bi-axial version with BKA30D-R5 require some precise steps-tuning,
// as it has jitter at the end-stops, this can cause resolution drop
#if GALOPED_AXIS == 2
#define VID6608_STEPS_1 3950 // 329.2°
#define VID6608_STEPS_2 3295 // 274.5°
// The BKA30D-R5 drive has to be pulled up a bit
#define VID6608_ZERO_PULLUP_STEPS 5
#else
// Default steps - same for singe- and bi-axial versions, 320° + 270°
#define VID6608_STEPS_1 12 * 320
#define VID6608_STEPS_2 12 * 275
// Default is not to use additional pull-up mode
#define VID6608_ZERO_PULLUP_STEPS 0
#endif

// Backlight
#define GALOPED_BACKLIGHT_RGB 0
#define GALOPED_BACKLIGHT_RETRO 1
#ifndef GALOPED_BACKLIGHT
#   define GALOPED_BACKLIGHT GALOPED_BACKLIGHT_RGB // Default is RGB
#endif

// Device pin configuration
// RGB versions use the modules built into Tasmota, defined per chip in
// tasmota/include/tasmota_template.h:
//   v1: GALOPED_MONO / GALOPED_BIAX ("Galoped-S"): ESP32, ESP32-C6, ESP32-S3
//   v3: GALOPED_C_MONO / GALOPED_C_BIAX ("Galoped-C"): ESP32-C6, ESP32-S3
#undef MODULE

#if GALOPED_BACKLIGHT == GALOPED_BACKLIGHT_RGB

#if GALOPED_AXIS == 1
#   if GALOPED_VERSION == 3
#       define MODULE GALOPED_C_MONO
#   else
#       define MODULE GALOPED_MONO
#   endif
#elif GALOPED_AXIS == 2
#   if GALOPED_VERSION == 3
#       define MODULE GALOPED_C_BIAX
#   else
#       define MODULE GALOPED_BIAX
#   endif
#else
#error "Unsupported GALOPED_AXIS value"
#endif

// Apply defaults on flash reset
#undef USER_BACKLOG
#define USER_BACKLOG GALOPED_DEFAULT_CMD

#else // GALOPED_BACKLIGHT_RETRO

// Retro (PWM backlight) version has no built-in module, it is still a user template
#ifndef GALOPED_PLATFORM_ESP32
#error "Retro backlight is supported on ESP32 only"
#endif
#if GALOPED_AXIS != 1
#error "Retro backlight is supported on single-axis version only"
#endif
#if GALOPED_VERSION != 1
#error "Retro backlight is supported on v1 hardware only"
#endif

#define USER_TEMPLATE "{\"NAME\":\"Galoped\",\"GPIO\":[1,1,1,1,1,1,1,1,1,1,416,0,1600,1632,1,1,0,640,608,1,0,1,12160,12192,0,0,0,0,1,1,32,1,1,0,0,1],\"FLAG\":0,\"BASE\":1,\"CMND\":\"" GALOPED_DEFAULT_CMD "\"}"

// Activate template on reset/flash new
#define MODULE USER_MODULE

#endif // GALOPED_BACKLIGHT

#endif  // _USER_CONFIG_OVERRIDE_H_
