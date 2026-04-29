# ESP32 MBI5020 LED Clock Controller

A firmware project for the ESP32 microcontroller that drives an MBI5020 LED controller to display information on an LED matrix or segmented display.

## Overview

This project provides firmware to control an LED display using the ESP32 and MBI5020 LED driver IC. The MBI5020 is a shift register-based LED controller that allows control of multiple LED segments with minimal GPIO pins.

## Hardware Requirements

- **Microcontroller**: ESP32
- **LED Controller**: MBI5020 LED Driver IC
- **LED Display**: 6-digit LED display or equivalent

### Pin Configuration

The following ESP32 GPIO pins are configured for MBI5020 communication:

| Signal | GPIO Pin | Description |
|--------|----------|-------------|
| CLK    | GPIO 18  | Clock signal for shift register |
| SDI    | GPIO 19  | Serial data input |
| LE     | GPIO 21  | Latch enable (output register latch) |
| OE     | GPIO 22  | Output enable (display on/off control) |


## Documentation

For detailed technical specifications about the MBI5020 LED controller, see the [MBI5020 Datasheet](https://www.micros.com.pl/mediaserver/UIMBI5020gp_0001.pdf).

## Resources & References
* Vscode build issues, "cannot read from compile_commands.json": https://github.com/microsoft/vscode-arduino/issues/1630
