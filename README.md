# Master Clock PCB

Through-hole PCB (rev B) and firmware 1.4 for a DIY master clock that syncs MIDI gear, Eurorack modules and Pocket Operators. This is the PCB version of the original stripboard build in [Master-clock](https://github.com/immoreel/Master-clock).

> **Not tested on hardware yet:** the design checks and simulated firmware tests pass, but rev B has not been measured and firmware 1.4 has not been flashed. Build one first.

## Features

- 20–300 BPM by encoder, tap tempo, CV or external MIDI clock
- 2 × MIDI out, 1 × MIDI in
- 4 clock outputs, plus a RUN output
- Pocket Operator sync output
- 2 CV inputs: tempo, and swing / CLK4 / pulse width
- 128 × 64 SSD1306 OLED (I²C, address 0x3C)
- Runs on an LGT8F328P or ATmega328P Nano
- 100 × 80 mm, 2 layers, four M3 mounting holes

**Power is 9 V DC, centre positive. Do not connect a Eurorack power cable to this board.**

## Files

| Path | Contents |
|---|---|
| `KiCad/` | KiCad 10 project |
| `Master-Clock-Gerbers-B.zip` | Gerbers for ordering the board |
| `Stuklijst-B.csv` | Parts list |
| `Master-Clock-schema-B.pdf` | Schematic |
| `Master-Clock-1op1-B.pdf` | 1:1 print to check that parts fit |
| `Firmware/` | Source and hex files for both processors |
| `Controle/` | Check reports, firmware tests and measuring plan |

The detailed documentation is in Dutch: [building and wiring](LEESMIJ.md), [flashing and operation](Firmware/Installatie.md), [checks and measuring plan](Controle/Samenvatting.md).

## License

[WTFPL](LICENSE), version 2. Do what the fuck you want to. Copyright © 2026 immoreel.

Provided as is, without any warranty. Building and using it is at your own risk.

Third-party code, including the Arduino core compiled into the hex files, and KiCad library parts keep their own licenses.
