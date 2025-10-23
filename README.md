# YANES emulator port for Zephyr OS

**NOTE: only tested with `stm32f746g_disco` board.**

# Loading a ROM

ROM needs to be baked into the source code. Do

    mkdir src/rom
    xxd -i path_to_rom.nes > src/rom/rom_data.h

# Building and flashing

Activate python virtual environment:

    source ../../.venv/bin/active

Build:

    west build -b stm32f746g_disco (first time)
    west build

Flash:

    west flash

# Debugging

## VS Code

* Install Cortex-Debug extension
* Setup launch.json

      "name": "Cortex Debug: Zephyr (openocd)",
      "type": "cortex-debug",
      "request": "launch",
      "servertype": "openocd",
      "cwd": "${workspaceFolder}",
      "executable": "${workspaceFolder}/app/nes/build/zephyr/zephyr.elf",
      "gdbPath": "/Users/<user>/zephyr-sdk-0.17.4/arm-zephyr-eabi/bin/arm-zephyr-eabi-gdb",
      "device": "STM32F746NGHx",
      "interface": "swd",
      "runToEntryPoint": "main",
      "svdFile": "${workspaceFolder}/zephyr/modules/hal/st/stm32/stm32f7x.svd",
      "configFiles": [
          "${workspaceFolder}/zephyr/boards/st/stm32f746g_disco/support/openocd.cfg"
      ],
      "showDevDebugOutput": "raw"

# Zephyr log output

## MacOS

Find the serial device:

    ls /dev/tty.usbmodem*

Open a serial terminal:

    screen /dev/tty.usbmodemXXX 115200