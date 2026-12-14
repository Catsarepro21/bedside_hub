# Bedside Hub

A custom ESP32-S3 bedside hub that controls my room fan and lights over 433 MHz RF, charges my phone via MagSafe, lights up the desk with a warm-white LED strip, and has an I2S speaker and mic so I can eventually run a voice assistant on it.

<img width="1017" height="670" alt="Bedside Hub PCB and Enclosure" src="https://github.com/user-attachments/assets/3a2cb1a1-3b1d-42d1-86b9-f4a9a43cc777" />
<img width="779" height="448" alt="Bedside Hub Detail View" src="https://github.com/user-attachments/assets/6815b66c-c40b-4f69-a7a8-194e17cd0d6b" />


## Rev 3R assembly

Use [the Rev 3R Gerbers](Production/GERBERS.zip) with the [matching enclosure and wiring instructions](Production/CAD/FIT.md). Check the radio orientation before powering the board. The square pad at the lower left of J2 when viewed from the rear is GND. Use direct leads at J5.

## Quick Start

Needs Python 3, the **19.5 V Dell brick powered on** (`X1` leaves `VBUS` unconnected by design), and a USB-C data cable plugged into `X1` (or flash `Production/firmware.bin` directly):

```bash
cd code
python -m pip install -U platformio
python -m platformio run -t upload
```

Swap `SSID` and `PASS` on lines 10-11 of `code/src/main.cpp` with your Wi-Fi info before flashing.

## Features

- 2.0" IPS SPI display (`ST7789`, 240x320) that pulls the time over Wi-Fi NTP and dims its backlight in night mode
- 433 MHz `CC1101` (`E07-M1101D-TH`) radio to control my ceiling fan and room lights without needing the separate remote
- `SK6812` RGBWW LED halo behind the case, driven through an `SN74AHCT125N` 5 V level shifter and dimmed with the front knob
- `EC11` rotary encoder (with push switch) and 3 Cherry MX switches for toggling the light, RF fan/light command, and night mode
- `MAX98357A` 3 W I2S amp wired to a salvaged 40 mm Echo Dot speaker, plus an `SPH0645` I2S MEMS mic behind a 2.5 mm pinhole on the faceplate
- Built-in MagSafe phone charger powered off the same 19.5 V Dell laptop brick as the rest of the hub

## Assembly Guide

1. Solder all SMD passives (`R1-R10`, `C1-C18`), protection diodes (`D2`, `D3` on `F.Cu`; `U5` is optional for iron-only bring-up due to its 0.3 mm DRT-3 pads), inductor (`L1`), and regulators (`U2`, `U3`, `C19`) following `bedside_hub.kicad_sch`. Reflow `U2` (`AP64200SP-13`) with solder paste + hot air/hot plate, or heat the unmasked `B.Cu` thermal pad from below with flux after soldering the 8 legs.
2. Solder `ESP32-S3-WROOM-1` (`U1`), `SN74AHCT125N` (`U4`), fuse (`F1`, `RUEF250`), switches (`SW1-SW6`), and headers. Solder the three Phoenix terminal blocks (`J1`, `J7`, `J8`) on `B.Cu` (double-check polarity before powering `J7`/`J8`, and keep combined 19.5 V draw `<= 2.5 A`). Keep the assembled height of `J3` and `J4` within 7.5 mm. Align the SPH0645 acoustic port with the faceplate pinhole and dry-fit `X1` with its cable.
3. Before plugging in the breakouts, check for shorts on the 19.5 V, 5 V, and 3.3 V rails with a multimeter, then apply 19.5 V to `J1` and verify 5.0 V at `U2` and 3.3 V at `U3`.
4. Print the STLs in `Production/CAD/` (~250-300 g of **PETG**—avoid PLA due to `U3`/`D3` heat inside the closed case), press 4 M2 heat-set inserts into the faceplate standoffs, and screw the PCB onto the front panel.
5. Mount the 40 mm speaker, `SW3516` + MagSafe driver, display (`J6` uses 10-pin DFR0664 pinout; re-pin individually if using an 8-pin AliExpress ST7789), LED strip (solder directly to `J5` from the rear, 1 = +5 V, 2 = DIN, 3 = GND; cap brightness in firmware to stay within `U2`'s 2 A 5 V limit), and USB-C breakout (`X1`), feed the 19.5 V cord through the 11 mm rubber grommet into `J1`, and screw the faceplate onto the rear shell.
6. Push the printed knob onto `SW1`, snap on the 3 keycaps, plug in USB-C, and flash `Production/firmware.bin` (or build from `code/` with `python -m platformio run -t upload`).

## Pinout (Rev 3R)

| Subsystem | Module / Header | ESP32-S3 GPIOs |
| --- | --- | --- |
| Display (SPI) | 2.0" ST7789 (`J6`) | `SCLK=12`, `MOSI=11`, `CS=10`, `DC=4`, `RST=5`, `BL=6` |
| LED Halo | SK6812 RGBWW (`J5`) | `DATA=17` (through `U4` level shifter) |
| 433 MHz RF (SPI) | CC1101 (`J2`) | `SCK=13`, `MISO=2`, `MOSI=15`, `CSN=14`, `GDO0=16` |
| Speaker Amp (I2S) | MAX98357A (`J3`) | `BCLK=41`, `LRC=42`, `DIN=7`, `SD=8` |
| MEMS Mic (I2S) | SPH0645 (`J4`) | `BCLK=9`, `WS=38`, `DOUT=1` |
| Rotary Encoder | Bourns PEC11R (`SW1`) | `ENC_A=18`, `ENC_B=21`, `ENC_SW=48` |
| Macro Keys | Cherry MX (`SW2-SW4`) | `KEY1=39`, `KEY2=40`, `KEY3=47` |
| USB-C Debug | Adafruit 4090 (`X1`) | `D-=19`, `D+=20` (ESD via `U5`) |
| Boot / Reset | Tactile (`SW5`, `SW6`) | `BOOT=IO0`, `RESET=EN` |

## Bill of Materials


[Onshape design](https://cad.onshape.com/documents/2d314fe6577eaa8f9a1b59d4/w/64ee49ea90fe639d35d80e3a/e/36dfaf1252c3de195b4f4806?renderMode=0&uiState=6b1de21a9f30fffbfe40f495) · [Rev 3R print files](Production/CAD/) · [KiCad reports](Checks/)

Use the Rev 3R STLs for printing. The Onshape model predates the latest enclosure changes.

### PCB Component BOM ([order list](Bedside%20Hub%20Final%20Order%20BOM.csv))

| Reference | Value | Footprint | Candidate MPN | Rating |
| --- | --- | --- | --- | --- |
| C1 | 10uF 50V X7R | BedsideHub:C_1206_3216Metric | CGA5L1X7R1H106K160AC | 50 V X7R |
| C2 | 10uF 50V X7R | BedsideHub:C_1206_3216Metric | CGA5L1X7R1H106K160AC | 50 V X7R |
| C3 | 0.1µF | BedsideHub:C_0805_2012Metric_Pad1.18x1.45mm_HandSolder | CL21B104KBCNNNC | 50 V X7R |
| C4 | 22µF | BedsideHub:C_1206_3216Metric_Pad1.33x1.80mm_HandSolder | GRM31CR61E226KE15L | 25 V X5R |
| C5 | 22 µF | BedsideHub:C_1206_3216Metric_Pad1.33x1.80mm_HandSolder | GRM31CR61E226KE15L | 25 V X5R |
| C6 | 22 µF | BedsideHub:CP_EIA-3216-18_Kemet-A_HandSolder | T491A226K010AT | 10 V tantalum |
| C7 | 0.1µF | BedsideHub:C_0805_2012Metric_Pad1.18x1.45mm_HandSolder | CL21B104KBCNNNC | 50 V X7R |
| C8 | 1µF | BedsideHub:C_0805_2012Metric_Pad1.18x1.45mm_HandSolder | CL21B105KBFNNNE | 50 V X7R |
| C9 | 0.1µF | BedsideHub:C_0805_2012Metric_Pad1.18x1.45mm_HandSolder | CL21B104KBCNNNC | 50 V X7R |
| C10 | 0.1µF | BedsideHub:C_0805_2012Metric_Pad1.18x1.45mm_HandSolder | CL21B104KBCNNNC | 50 V X7R |
| C11 | 0.1µF | BedsideHub:C_0805_2012Metric_Pad1.18x1.45mm_HandSolder | CL21B104KBCNNNC | 50 V X7R |
| C12 | 0.1µF | BedsideHub:C_0805_2012Metric_Pad1.18x1.45mm_HandSolder | CL21B104KBCNNNC | 50 V X7R |
| C13 | 0.1µF | BedsideHub:C_0805_2012Metric_Pad1.18x1.45mm_HandSolder | CL21B104KBCNNNC | 50 V X7R |
| C14 | 5.6nF | BedsideHub:C_0805_2012Metric_Pad1.18x1.45mm_HandSolder | GRM21BR71H562KA01L | 50 V X7R |
| C15 | 10uF | BedsideHub:C_0805_2012Metric_Pad1.18x1.45mm_HandSolder | CL21A106KPFNNNE | 10 V X5R |
| C16 | 0.1uF | BedsideHub:C_0805_2012Metric_Pad1.18x1.45mm_HandSolder | CL21B104KBCNNNC | 50 V X7R |
| C17 | 10uF | BedsideHub:C_0805_2012Metric_Pad1.18x1.45mm_HandSolder | CL21A106KPFNNNE | 10 V X5R |
| C18 | 0.1uF | BedsideHub:C_0805_2012Metric_Pad1.18x1.45mm_HandSolder | CL21B104KBCNNNC | 50 V X7R |
| C19 | 100uF 16V | BedsideHub:CP_Elec_6.3x5.8 | EEE-FK1C101P | 16 V aluminum electrolytic |
| D2 | SMBJ22A | BedsideHub:D_SMB | | |
| D3 | STPS5L60U | BedsideHub:D_SMB | | |
| F1 | RUEF250 | BedsideHub:RUEF400 | | 2.5 A hold / 5 A trip |
| J1 | Dell_DC_IN | BedsideHub:Phoenix_Contact_1715721_MKDS-1.5-2-5.08 | | |
| J2 | CC1101 Breakout Board | BedsideHub:Sullins_PPPC042LFBN-RC_2x04 | | |
| J3 | Adafruit_3006_Amp | BedsideHub:Adafruit_3006_MAX98357A_Mono | | |
| J4 | Adafruit_3421_Mic | BedsideHub:Adafruit_3421_SPH0645_I2S_Mic | | |
| J5 | SK6812_LED_STRIP | BedsideHub:LED_Wire_1x03_P2mm | | |
| J6 | DFR0664_Display | BedsideHub:DFRobot_DFR0664_Carrier_Socket_1x10 | | |
| J7 | SW3516_VIN | BedsideHub:Phoenix_Contact_1715721_MKDS-1.5-2-5.08 | | |
| J8 | Front_Charge_Board_VIN | BedsideHub:Phoenix_Contact_1715721_MKDS-1.5-2-5.08 | | |
| L1 | 10 µH | BedsideHub:Bourns_SRP7028A-100M | | |
| R1 | 52.3kΩ | BedsideHub:R_0805_2012Metric_Pad1.20x1.40mm_HandSolder | RC0805FR-0752K3L | 1% 125 mW |
| R2 | 10kΩ | BedsideHub:R_0805_2012Metric_Pad1.20x1.40mm_HandSolder | RC0805FR-0710KL | 1% 125 mW |
| R3 | 10kΩ | BedsideHub:R_0805_2012Metric_Pad1.20x1.40mm_HandSolder | RC0805FR-0710KL | 1% 125 mW |
| R4 | 10kΩ | BedsideHub:R_0805_2012Metric_Pad1.20x1.40mm_HandSolder | RC0805FR-0710KL | 1% 125 mW |
| R5 | 330Ω | BedsideHub:R_0805_2012Metric_Pad1.20x1.40mm_HandSolder | RC0805FR-07330RL | 1% 125 mW |
| R6 | 10kΩ | BedsideHub:R_0805_2012Metric_Pad1.20x1.40mm_HandSolder | RC0805FR-0710KL | 1% 125 mW |
| R7 | 10kΩ | BedsideHub:R_0805_2012Metric_Pad1.20x1.40mm_HandSolder | RC0805FR-0710KL | 1% 125 mW |
| R8 | 10kΩ | BedsideHub:R_0805_2012Metric_Pad1.20x1.40mm_HandSolder | RC0805FR-0710KL | 1% 125 mW |
| R9 | 200kΩ | BedsideHub:R_0805_2012Metric_Pad1.20x1.40mm_HandSolder | RC0805FR-07200KL | 1% 125 mW |
| R10 | 14kΩ | BedsideHub:R_0805_2012Metric_Pad1.20x1.40mm_HandSolder | RC0805FR-0714KL | 1% 125 mW |
| SW1 | RotaryEncoder_Switch | BedsideHub:Bourns_PEC11R-4015F-S0024 | | |
| SW2 | SW_Push | BedsideHub:SW_Cherry_MX_1.00u_PCB | | |
| SW3 | SW_Push | BedsideHub:SW_Cherry_MX_1.00u_PCB | | |
| SW4 | SW_Push | BedsideHub:SW_Cherry_MX_1.00u_PCB | | |
| SW5 | BOOT | BedsideHub:TE_1825910-6_Tactile | | |
| SW6 | RESET | BedsideHub:TE_1825910-6_Tactile | | |
| TP1 | UART0_RX | BedsideHub:TestPoint_Pad_D1.0mm | | |
| TP2 | UART0_TX | BedsideHub:TestPoint_Pad_D1.0mm | | |
| TP3 | GND | BedsideHub:TestPoint_Pad_D1.0mm | | |
| U1 | ESP32-S3-WROOM-1-N16R8 | BedsideHub:Espressif_ESP32-S3-WROOM-1 | | |
| U2 | AP64200SP-13 | BedsideHub:AP64200_SO8EP | | |
| U3 | AMS1117-3.3 | BedsideHub:EVVO_AMS1117-3.3_SOT223 | | |
| U4 | SN74AHCT125N | BedsideHub:TI_SN74AHCT125N_PDIP14 | | |
| U5 | TPD2EUSB30DRTR | BedsideHub:Texas_DRT-3 | | |
| X1 | Adafruit_4090_USB_Debug | BedsideHub:Adafruit_4090_RevB_Downstream_USB_C | | |

## Repo Layout

```text
bedside_hub/
├── PCB/                                              # KiCad 10 Rev 3R project, schematic, board and symbols
├── BedsideHub.pretty/                                # Footprint library
├── Models/                                           # 3D models for KiCad
├── CAD/                                              # PCB STEP model
├── Production/                                       # Gerbers, firmware.bin, STLs
└── code/                                             # PlatformIO firmware
```

## What's Next

Once the PCBs and parts arrive, I'm planning to sniff my actual ceiling fan/light 433 MHz remote codes, add on-device wake word detection (`microWakeWord`) connected to a Raspberry Pi voice assistant, and swap the basic status UI for LVGL with a sunrise alarm and BLE room presence.

## Credits

Built with [KiCad 10](https://www.kicad.org/), [Onshape](https://www.onshape.com/), [PlatformIO](https://platformio.org/), [LovyanGFX](https://github.com/lovyan03/LovyanGFX), [Adafruit NeoPixel](https://github.com/adafruit/Adafruit_NeoPixel), and [SmartRC-CC1101-Driver-Lib](https://github.com/LSatan/SmartRC-CC1101-Driver-Lib).
