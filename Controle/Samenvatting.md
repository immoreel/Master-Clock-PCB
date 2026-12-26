# Master Clock • controle van rev B en firmware 1.4

## Ontwerp en productie

KiCad 10.0.0 meldt na hervullen geen DRC-fouten, geen open verbindingen en geen schema-printverschillen. De 46 waarschuwingen betreffen afwijkende bibliotheekfootprints. De vergelijking met de geïnstalleerde bibliotheek vond gelijke padnummers, posities, maten en boringen en 63 afwijkende padvormcodes. ERC geeft nul fouten en twee bibliotheekwaarschuwingen voor U1 en U2. Behoud de meegeleverde symbolen en footprints bij het openen. Controleer wijzigingen opnieuw als je bibliotheekonderdelen vervangt.

De koppelingen van de 51 onderdelen zijn hersteld. Alle 135 elektrische penaansluitingen en 139 boringen komen overeen met rev A. De kopercontrole op de geëxporteerde Gerbers vergeleek 9.045 padparen op een raster van 20 µm. Geen kortsluitingen of onderbrekingen gevonden. Zie DRC.rpt, ERC.txt, Netlijst.txt en Gerbers.txt.

## Firmware

Arduino CLI 1.4.1 compileerde beide varianten. De ATmega328P gebruikt 10.866 bytes flash en de LGT8F328P 11.320 bytes. Beide gebruiken 728 bytes statisch RAM. De resterende 1.320 bytes zijn beschikbaar vóór stack en eventuele dynamische allocaties. De volledige OLED-buffer van 1.024 bytes is vervallen. Zie Compilatie.txt voor de instellingen en eventuele waarschuwingen uit de platformcode.

Voer vanuit de uitgepakte projectmap met een C++17-compiler het commando `sh Controle/Test/run.sh` uit. De tests gebruiken de meegeleverde firmwarecode, een gesimuleerde timer van 100 µs en vervangende randapparatuur. Zie Tests.txt voor alle uitkomsten.

- Alle 270 combinaties van tempo, CLK4, swing en pulsduur slaagden, evenals 50.000 snelle wijzigingen.
- Bij de sprong van 20 naar 300 BPM kwamen in 2 ms één in plaats van veertien MIDI-klokopdrachten.
- Na MIDI-uitval bij 120 BPM kwam de eerste vervangende tick in de simulatie na 26,1 ms. In v1.3 duurde dit 1.020,8 ms. Ook terugkeer, Start, Stop en Continue zijn getest.
- CV-selectie, herstel van de handmatige waarde, PulseW, TAP, menu, EEPROM, schermoverdracht en herstel na een ontbrekend scherm slaagden.

## Meetplan voor het eerste exemplaar

De firmware is niet geflasht. De simulaties meten geen interruptduur, jitter, voedingsmarge, werkelijke stackruimte of analoge niveaus.

1. Controleer passing met de afdruk op 100%, polariteit van D6 en C2, oriëntatie van U1 en U2 en kortsluiting tussen voeding en massa. Gebruik bij de eerste start stroombegrenzing. Controleer VIN, 5 V en warmte met het scherm aan.
2. Meet CLK1–4, RUN en PO met een oscilloscoop, ook belast. Controleer bij 120 BPM CLK1 op 500 ms periode en standaard 15 ms puls. Test 300 BPM met CLK4 ×4, maximale swing en PulseW. Controleer dat elke puls terugkeert naar laag.
3. Controleer beide MIDI-uitgangen op 24 ticks per kwartnoot, gemiddeld 20,83 ms bij 120 BPM. Test kabel los en terug, stoppen en hervatten. Meet jitter bij actieve encoder en scherm en controleer de vrije stackruimte.
4. Test CV1 en CV2 afwisselend bij 0, 1, 5 en 10 V. Let op overspraak, vooral bij snelle wisselingen door de 100 kΩ-delers. Controleer na stoppen en opslaan de instellingen bij herstart.
5. J8 houdt R11 van 47 kΩ en R12 van 10 kΩ. Bij 5 V is de berekende piek circa 0,88 V onbelast en 0,48 V bij 10 kΩ belasting. Meet op het linker sync-kanaal met de echte Pocket Operator en controleer of deze betrouwbaar volgt. Bouw eerst één proefexemplaar.
