#!/bin/bash -xe

CHIP=$1
BUILD_ENV=$2
VARIANT=$3

if [[ -z "$CHIP" ]] || [[ -z "$BUILD_ENV" ]] || [[ -z "$VARIANT" ]]; then
    echo "Usage: $0 <chipset> <env> <variant>"
    echo "Chipset: esp32, esp32c6, esp32s3 (fw name only)"
    echo "Env: tasmota32, tasmota32c6, tasmota32s3 (build arg)"
    echo "Variant: fw variant (fw name only)"
    exit 1
fi

echo "Building firmware for cipset: $CHIP, env: $BUILD_ENV, variant: $VARIANT"

FW_NAME=galoped-wifi-firmware-${CHIP}-${VARIANT}

cd firmware-wifi/tasmota

# Copy safeboot binary (if CI)
if [[ "$CI" = "true" ]]; then
    mkdir -p variants/tasmota/
    cp -rva ../safeboot/* variants/tasmota/
fi

# Make symlink to common config
(
    cd tasmota/
    rm -rf user_config_override.h
    ln -s ../../user_config_override.h user_config_override.h
)

# Build firmware
platformio run -e $BUILD_ENV

cp .pio/build/$BUILD_ENV/firmware.bin ../${FW_NAME}.bin
cd ..
tar -czf ${FW_NAME}.tar.gz ${FW_NAME}.bin

echo "Built firmware: firmware-wifi/${FW_NAME}.tar.gz"
