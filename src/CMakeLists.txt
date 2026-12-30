cmake_minimum_required(VERSION 3.20)

get_filename_component(
    APP_NAME
    "${CMAKE_CURRENT_SOURCE_DIR}"
    NAME
)

project(${APP_NAME} C ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ==================================================
# STM32CubeWL repository
# ==================================================

set(STM32CUBEWL_ROOT
    "$ENV{HOME}/dev/stm32/STM32CubeWL"
    CACHE PATH "STM32CubeWL repository"
)

set(HAL_DIR
    "${STM32CUBEWL_ROOT}/Drivers/STM32WLxx_HAL_Driver"
)

set(CMSIS_DIR
    "${STM32CUBEWL_ROOT}/Drivers/CMSIS"
)

set(DEVICE_DIR
    "${CMSIS_DIR}/Device/ST/STM32WLxx"
)

set(BSP_DIR
    "${STM32CUBEWL_ROOT}/Drivers/BSP/STM32WLxx_Nucleo"
)

# ==================================================
# Check dependencies
# ==================================================

foreach(path IN ITEMS
    "${HAL_DIR}/Inc/stm32wlxx_hal.h"
    "${DEVICE_DIR}/Include/stm32wl55xx.h"
    "${CMSIS_DIR}/Include/core_cm4.h"
    "${BSP_DIR}/stm32wlxx_nucleo.c"
)
    if(NOT EXISTS "${path}")
        message(FATAL_ERROR "Missing dependency: ${path}")
    endif()
endforeach()

# ==================================================
# HAL sources
# ==================================================

set(HAL_MODULES
    stm32wlxx_hal
    stm32wlxx_hal_cortex
    stm32wlxx_hal_dma
    stm32wlxx_hal_dma_ex
    stm32wlxx_hal_exti
    stm32wlxx_hal_flash
    stm32wlxx_hal_flash_ex
    stm32wlxx_hal_gpio
    stm32wlxx_hal_pwr
    stm32wlxx_hal_pwr_ex
    stm32wlxx_hal_rcc
    stm32wlxx_hal_rcc_ex
    stm32wlxx_hal_tim
    stm32wlxx_hal_tim_ex
)

set(HAL_SOURCES)

foreach(module IN ITEMS ${HAL_MODULES})
    list(APPEND HAL_SOURCES
        "${HAL_DIR}/Src/${module}.c"
    )
endforeach()

# ==================================================
# Application sources
# ==================================================

set(APP_SOURCES
    Core/Src/main.c
    Core/Src/stm32wlxx_hal_msp.c
    Core/Src/stm32wlxx_it.c
    Core/Src/system_stm32wlxx.c
    Core/Src/led.c
    Core/Src/uart.c
    Core/Src/i2c.c

    Startup/startup_stm32wl55jcix.s
)

# ==================================================
# Firmware executable
# ==================================================

add_executable(${PROJECT_NAME}
    ${APP_SOURCES}
    ${HAL_SOURCES}
    ${BSP_DIR}/stm32wlxx_nucleo.c
)

set_target_properties(${PROJECT_NAME} PROPERTIES
    SUFFIX ".elf"
)

# ==================================================
# Include directories
# ==================================================

target_include_directories(${PROJECT_NAME} PRIVATE

    Core/Inc

    "${HAL_DIR}/Inc"
    "${HAL_DIR}/Inc/Legacy"

    "${CMSIS_DIR}/Include"
    "${DEVICE_DIR}/Include"

    "${BSP_DIR}"
)

# ==================================================
# Preprocessor definitions
# ==================================================

target_compile_definitions(${PROJECT_NAME} PRIVATE
    USE_HAL_DRIVER
    STM32WL55xx
    CORE_CM4
    DEBUG
)

# ==================================================
# Compiler options
# ==================================================

target_compile_options(${PROJECT_NAME} PRIVATE

    $<$<COMPILE_LANGUAGE:C>:-Og>
    $<$<COMPILE_LANGUAGE:C>:-g3>
    $<$<COMPILE_LANGUAGE:C>:-Wall>
    $<$<COMPILE_LANGUAGE:C>:-Wextra>
)

# ==================================================
# Linker
# ==================================================

set(LINKER_SCRIPT
    "${CMAKE_SOURCE_DIR}/linker/STM32WL55JCIX_FLASH.ld"
)

target_link_options(${PROJECT_NAME} PRIVATE
    "-T${LINKER_SCRIPT}"
    "-Wl,--gc-sections"
    "-Wl,-Map=${CMAKE_BINARY_DIR}/${PROJECT_NAME}.map"
)

set_property(TARGET ${PROJECT_NAME} APPEND PROPERTY
    LINK_DEPENDS "${LINKER_SCRIPT}"
)

# ==================================================
# Generate HEX and BIN
# ==================================================

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD

    COMMAND ${CMAKE_OBJCOPY}
        -O ihex
        $<TARGET_FILE:${PROJECT_NAME}>
        "${CMAKE_BINARY_DIR}/${PROJECT_NAME}.hex"

    COMMAND ${CMAKE_OBJCOPY}
        -O binary
        $<TARGET_FILE:${PROJECT_NAME}>
        "${CMAKE_BINARY_DIR}/${PROJECT_NAME}.bin"

    COMMAND ${CMAKE_SIZE}
        $<TARGET_FILE:${PROJECT_NAME}>

    COMMENT "Generating firmware HEX and BIN"
)
