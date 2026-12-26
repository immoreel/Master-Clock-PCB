# Master Clock PCB, rev B • firmware 1.4

100 x 80 mm, 2 lagen, alles through-hole, 4 M3-gaten op 5 mm van de randen.

## Wijzigingen voor rev B

Plaats 1 kΩ op R7, R8, R9, R10 en R13 voor CLK1–4 en RUN. Gebruik ¼ W metaalfilm, 1%, DIN 0207, steek 10,16 mm. Op een bestaande rev A passen ze op dezelfde plekken, ook als daar nog 100 Ω gedrukt staat. De sporen en gaten zijn gelijk gebleven. De overige twee weerstanden van 1 kΩ zijn R6 en R18. Bij 5 V en 10 kΩ belasting is de berekende uitgangsspanning 4,55 V. De serieweerstanden bieden geen volledige bescherming tegen verkeerd patchen.

J17 is voor 9 V DC met positieve middenpen. Sluit hier geen Eurorack-voedingskabel op aan. De draagprint is through-hole. Voor het bedieningspaneel zijn ook losse aansluitingen, schakelaars, encoder, led, OLED en bedrading nodig. Zie de tabel met aansluitingen.

Lees voor het programmeren Firmware/Installatie.md en voor ingebruikname Controle/Samenvatting.md. Open het KiCad-project via KiCad/master-clock.kicad_pro.

## Bestellen
Upload `Master-Clock-Gerbers-B.zip`. Kies 2 lagen, 1,6 mm, 1 oz koper en bijvoorbeeld HASL. Controleer in de bestelviewer de contour van 100 × 80 mm, 135 doorgemetalliseerde gaten en vier losse montagegaten van Ø 3,2 mm.

Print eerst `Master-Clock-1op1-B.pdf` op 100% (niet "passend maken") en leg je onderdelen erop.
Controleer vooral de Nano, de elco en de IC-voet.

## Stuklijst
| Aantal | Onderdeel | Referentie |
|---|---|---|
| 1 | Nano LGT8F328P (USB naar de bovenrand) | U1 |
| 2 | Female header 1x15, 2,54 mm (socket Nano) | U1 |
| 1 | 6N137 + 8-pins IC-voet | U2 |
| 5 | 220 ohm | R1-R5 |
| 7 | 1 kΩ | R6–R10, R13, R18 |
| 1 | 47k | R11 |
| 1 | 10k | R12 |
| 4 | 100k | R14-R17 |
| 5 | 1N4148 | D1-D5 |
| 1 | 1N4001 | D6 |
| 3 | 100 nF keramisch, steek 5 mm | C1, C3, C4 |
| 1 | 100 uF 25V, max. 8 mm diameter, steek 3,5 mm | C2 |
| 1 | Male pin header 2,54 mm, 41 pinnen | J1-J17 |

De nummering is nieuw en wijkt af van de oude stripboard-tekening.

## Aansluitingen
| Header | Pinnen |
|---|---|
| 9V DC | + , - (adapter center-positive) |
| MIDI IN | DIN 4, DIN 5. DIN 2 niet aansluiten |
| MIDI OUT1 / OUT2 | DIN 4, DIN 2, DIN 5 |
| CV1, CV2, CLK1-4, PO, RUN | S = tip, G = sleeve |
| LED | + (lange poot), - |
| OLED | GND, VCC, SCL, SDA |
| ENCODER | A, GND, B, SW, GND |
| START, TAP | SIG, GND |

De vijf DIN-pinnen liggen op een boog in de volgorde 1-4-2-5-3 (of gespiegeld, afhankelijk van de kant).
Pin 2 is altijd de middelste, 4 en 5 zitten er direct naast. Meet na welke 4 is en welke 5.

## Verschil met het stripboard
De 2N3904-inverter met R18/R19 is vervallen. De 6N137-uitgang is in rust al HIGH, precies wat RX verwacht.
De pull-up op de uitgang is 1k in plaats van 10k.
