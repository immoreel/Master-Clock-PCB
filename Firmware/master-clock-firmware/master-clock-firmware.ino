/*
 * Master Clock 1.4 | 5 V Nano ATmega328P or LGT8F328P LQFP32, 16 MHz.
 * DIN on hardware UART. CLK 1..4 = D7..D10, PO = D11, RUN = D12.
 * Panel and MIDI wiring unchanged from rev A. Use 1k on CLK1..4 and RUN.
 * Only Wire and EEPROM (bundled with the target core) are required.
 */
#include <Arduino.h>
#include <EEPROM.h>
#include <util/atomic.h>
#include "Application.h"

void setup(){ app::begin(); }
void loop(){ app::poll(); }
ISR(TIMER1_COMPA_vect){ app::interruptSlot(); }
