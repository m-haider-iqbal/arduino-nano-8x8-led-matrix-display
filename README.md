# Arduino Nano 8×8 LED Matrix Display

A hand-built 64-LED dot-matrix display using an Arduino Nano, discrete red LEDs and soldered row/column interconnections on perfboard. The project demonstrates GPIO control, multiplexing and basic embedded graphics.

![Hand-built Arduino Nano 8x8 LED matrix](design-visuals/assembled-8x8-led-matrix.webp)

## Hardware

- Arduino Nano (classic 5 V board assumed for the reference design)
- 64 red LEDs arranged in eight rows and eight columns
- Eight current-limiting resistors and a hand-soldered perfboard
- Row/column multiplexing via 16 GPIO signals

## Firmware

The [Arduino sketch](firmware/led_matrix_demo/led_matrix_demo.ino) runs a startup pixel test, heart icon, alternating checkerboard, moving diagonal and scrolling HELLO text. It uses single-pixel multiplexing with high-impedance inactive lines, without external libraries.

## Getting started

1. Read the [technical and wiring guide](documentation/led-matrix-technical-guide.pdf) and verify your actual row/column connections and LED polarity with a multimeter.
2. Use the reference pin map in the guide or adjust the sketch's `ROWS`, `COLS` and `ROWS_ARE_ANODES` settings to match your verified wiring. Use one 1 kΩ resistor per column for the reference circuit.
3. Open `firmware/led_matrix_demo/led_matrix_demo.ino` in Arduino IDE, select the classic Arduino Nano and the processor/bootloader matching your board, then upload.
4. Power the reference circuit through USB and observe the startup pixel test. Check the wiring before troubleshooting patterns.

## Project files

- [Firmware](firmware/) — Arduino demonstration sketch.
- [Design visuals](design-visuals/) — three original prototype photographs.
- [Technical guide](documentation/led-matrix-technical-guide.pdf) — architecture, reference wiring and operation.

The photos document the original prototype. The sketch and pin map are newly recreated reference material, not recovered original firmware. The original wiring, polarity, resistor values and power connection have not been independently verified. The demo was tested with a host-side Arduino API mock, not on the physical board.

**Designer:** M Haider Iqbal | [eemhi.com](https://eemhi.com)
