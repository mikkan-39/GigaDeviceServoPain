# GigaDeviceServoPain

## A cautionary tale in silicon form.

Welcome to GigaDeviceServoPain, the repo that exists because cheap knockoff MCUs are fun… until they aren’t.

If you’ve ever stared at a board full of GD32F130F8 chips and wondered “what fresh hell is this?”, congratulations: you’re in the right place.

## The Story

Once upon a time, there were 24 servo boards, each harboring a tiny GD32F130F8 — a chip that looks suspiciously like an STM32F103… but refuses to behave in any sane way.

You might think: “I’ll just reflash the firmware.”
Ha. Ha. Ha.

The original code? Garbage.

The datasheets? Obfuscated.

The clones? They sometimes exist, sometimes do not.

So, naturally, I decided: let’s rewrite the entire thing, because apparently soldering TSSOP‑20s is easier than dealing with vendor software.

## What This Repo Is

Firmware for GD32F130F8-based servo boards.

Built with libopencm3, because ST’s STM32 headers kinda sorta work for GD32.

Fully toolchain-friendly on macOS — no proprietary IDEs required.

Handles PWM, clocks, timers, and all the MCU basics that the manufacturer forgot to document.

In other words: a homegrown, open-source survival kit for your GD32 atrocities.

## Quick Build
rm -rf build
cmake -B build -DCMAKE_TOOLCHAIN_FILE=arm-none-eabi-toolchain.cmake
cmake --build build