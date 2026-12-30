set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)

# Non eseguire test di link durante la configurazione
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

# Compilatore ARM
set(CMAKE_C_COMPILER arm-none-eabi-gcc)
set(CMAKE_ASM_COMPILER arm-none-eabi-gcc)

# Strumenti binari
set(CMAKE_OBJCOPY arm-none-eabi-objcopy)
set(CMAKE_SIZE arm-none-eabi-size)

# Architettura Cortex-M4
set(ARM_FLAGS "-mcpu=cortex-m4 -mthumb")

set(CMAKE_C_FLAGS_INIT
    "${ARM_FLAGS} -ffunction-sections -fdata-sections -fno-common"
)

set(CMAKE_ASM_FLAGS_INIT
    "${ARM_FLAGS}"
)

set(CMAKE_EXE_LINKER_FLAGS_INIT
    "${ARM_FLAGS}"
)
