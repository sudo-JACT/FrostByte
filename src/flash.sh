#!/bin/sh

set -eu

PROJECT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)

PROJECT_NAME=$(basename "$PROJECT_DIR")

: "${STM32CUBEWL_ROOT:?Set STM32CUBEWL_ROOT first}"

echo "\033[33m\033[1m======================================================="

echo "BUILDING $PROJECT_NAME"

echo "=======================================================\033[0m"

cmake -S "$PROJECT_DIR" \
    -B "$PROJECT_DIR/build" \
    -G Ninja \
    -DCMAKE_TOOLCHAIN_FILE="$PROJECT_DIR/cmake/arm-none-eabi.cmake" \
    -DSTM32CUBEWL_ROOT="$STM32CUBEWL_ROOT"

cmake --build "$PROJECT_DIR/build"

echo "\033[33m\033[1m======================================================="

echo "FLASHING $PROJECT_NAME"

echo "=======================================================\033[0m"

openocd \
    -f interface/stlink.cfg \
    -f target/stm32wlx.cfg \
    -c "program $PROJECT_DIR/build/$PROJECT_NAME.elf verify reset exit"

#    -f interface/stlink-dap.cfg \
#    -c "transport select dapdirect_swd" \
#    -f target/stm32wlx.cfg \
#    -c "reset_config srst_only srst_nogate connect_assert_srst" \
#    -c "adapter speed 50"

rm -rf ./build/

echo "\033[34m\033[1m======================================================="

echo "DONE Firmware programmed successfully"

echo "=======================================================\033[0m"
