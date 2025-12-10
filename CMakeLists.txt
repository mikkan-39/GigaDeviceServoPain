cmake_minimum_required(VERSION 3.13)
project(gd32f130-template C ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_COMPILER /Applications/ArmGNUToolchain/14.3.rel1/arm-none-eabi/bin/arm-none-eabi-gcc)
set(CMAKE_ASM_COMPILER /Applications/ArmGNUToolchain/14.3.rel1/arm-none-eabi/bin/arm-none-eabi-gcc)
set(CMAKE_OBJCOPY /Applications/ArmGNUToolchain/14.3.rel1/arm-none-eabi/bin/arm-none-eabi-objcopy)

set(LIBOPENCM3_DIR "${CMAKE_SOURCE_DIR}/lib/libopencm3")
include_directories(${LIBOPENCM3_DIR}/include)

add_compile_options(-Wall -Wextra -Os -ffunction-sections -fdata-sections)
set(LINKER_SCRIPT ${CMAKE_SOURCE_DIR}/linker_script.ld)
set(CMAKE_EXE_LINKER_FLAGS "-T${LINKER_SCRIPT} -Wl,--gc-sections")

# libopencm3 source files
set(LIBOPENCM3_SRC
    ${LIBOPENCM3_DIR}/lib/stm32/f1/gpio.c
    ${LIBOPENCM3_DIR}/lib/stm32/f1/rcc.c
    ${LIBOPENCM3_DIR}/lib/stm32/f1/timer.c
)


# project source files
add_executable(firmware
  src/main.c
  src/pwm.c
  ${LIBOPENCM3_SRC}
)

target_compile_definitions(firmware PRIVATE STM32F1)

# generate binary and hex
add_custom_command(TARGET firmware POST_BUILD
  COMMAND ${CMAKE_OBJCOPY} -O binary firmware firmware.bin
  COMMAND ${CMAKE_OBJCOPY} -O ihex firmware firmware.hex
)
