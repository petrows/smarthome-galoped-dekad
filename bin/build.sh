#!/bin/bash -xe

CHIP=$1
BUILD_ENV=$2
VARIANT=$3

if [[ -z "$CHIP" ]] || [[ -z "$BUILD_ENV" ]] || [[ -z "$VARIANT" ]]; then
    echo "Usage: $0 <chipset> <env> <variant>"
    echo "Chipset: esp32, esp32c6, esp32s3 (fw name only)"
    echo "Env: tasmota32, tasmota32c6, tasmota32s3 (build arg)"
    echo "Variant: fw variant (features will be read from name, fw-name: biax-rgb, moax-rgb, moax-retro)"
    exit 1
fi

echo "Building firmware for cipset: $CHIP, env: $BUILD_ENV, variant: $VARIANT"

case "$VARIANT" in
  biax-rgb)
    export PLATFORMIO_BUILD_FLAGS="-DGALOPED_AXIS=2 -DGALOPED_BACKLIGHT=0"
    ;;
  moax-rgb)
    export PLATFORMIO_BUILD_FLAGS="-DGALOPED_AXIS=1 -DGALOPED_BACKLIGHT=0"
    ;;
  moax-retro)
    export PLATFORMIO_BUILD_FLAGS="-DGALOPED_AXIS=1 -DGALOPED_BACKLIGHT=1"
    ;;
  *)
    echo "Error: unknown variant ${VARIANT}"
    exit 2
    ;;
esac

echo "PLATFORMIO_BUILD_FLAGS = ${PLATFORMIO_BUILD_FLAGS}"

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
cp .pio/build/$BUILD_ENV/firmware.factory.bin ../${FW_NAME}.factory.bin
cd ..
tar -czf ${FW_NAME}.tar.gz ${FW_NAME}.bin ${FW_NAME}.factory.bin

echo "Built firmware: firmware-wifi/${FW_NAME}.tar.gz"
