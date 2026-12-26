# Master Clock 1.4

## Programmeren

1. Controleer het opschrift van de processor, de 5 V Nano-pinout en de klok van 16 MHz. Koppel MIDI en de externe voeding los voor het programmeren via USB. D0/RX is gedeeld met MIDI IN.
2. Open master-clock-firmware/master-clock-firmware.ino in Arduino IDE. Laat Application.h, Clock.h en Screen.h ernaast staan. Wire en EEPROM zijn inbegrepen bij de gebruikte cores.
3. Kies voor de LGT8F328P de LGT8fx-core 2.0.7, model P, LQFP32, externe 16 MHz, deler 1 en 115200 baud. Voor de klassieke ATmega328P kies je Arduino AVR Boards 1.8.7, Nano en ATmega328P. Kies de bootloader die bij je Nano hoort.
4. Selecteer de USB-poort, verifieer en upload. De afzonderlijke HEX-bestanden zijn alternatieven voor wie een eigen programmeertool gebruikt. Ze bevatten geen bootloader. Gebruik uitsluitend het bestand voor jouw chip.

## Bediening

Draai voor 20–300 BPM. Druk op de encoder voor CLK4, swing en de bestemming van CV2. Na drie seconden zonder bediening verschijnt het hoofdscherm. TAP stelt het tempo in. START schakelt de klok aan en uit. Handmatige wijzigingen worden vanaf vijf seconden na de laatste wijziging opgeslagen wanneer de klok stilstaat. Geldige instellingen van v1.3 blijven bruikbaar.

CV1 regelt het tempo. CV2 regelt swing, CLK4 of PulseW (5–100 ms, standaard 15 ms). Bij korte intervallen begrenst de software de pulsduur om de volgende flank vrij te houden. RUN is een niveau. De CV-ingangen gebruiken een tweede ADC-meting na kanaalwisseling en middelen acht waarden. Vanaf ADC-code 5 is CV actief, bij 2 of lager gelden weer de handmatige waarden. De ingang kan een aangesloten 0 V niet onderscheiden van een losse kabel.

Externe MIDI-clock heeft voorrang. Na een geldig gemeten interval neemt HOLD bij uitval het laatst gemeten tempo over. De eerste vervangende tick komt na 1,25 klokintervallen. Een expliciete Stop stopt de klok. MIDI kan opnieuw overnemen. Voor lokaal tempo tijdens HOLD kun je zonder actieve CV1 aan de tempoknop draaien of tappen, of CV1 opnieuw activeren. Zonder geldig paar klokberichten geldt een wachttijd van één seconde voor terugval.

Het scherm is een SSD1306 van 128 × 64 op I²C-adres 0x3C. De firmware tekent per rij van 128 bytes en probeert een ontbrekend scherm opnieuw te bereiken.
