# Galoped PCB v3 (Ausf.C)

One board for two Espressif modules with native USB: **ESP32-S3-WROOM-1** and
**ESP32-C6-WROOM-1**. Both share the 18 × 25.5 mm outline and the two side rows
of pads, and the board uses only those shared pads.

This file records the design decisions that are not obvious from the schematic.
Nothing here has been verified on assembled hardware yet.

## Which module fits

| Module | Flash / PSRAM | Fits | Notes |
|---|---|---|---|
| ESP32-S3-WROOM-1-N8R2 | 8 MB / 2 MB | yes | default choice for S3 |
| ESP32-S3-WROOM-1-N4, N8, N16 | 4–16 MB / none | yes | |
| ESP32-S3-WROOM-1-N16R2 | 16 MB / 2 MB | yes | |
| ESP32-S3-WROOM-1-N4R8, N8R8, N16R8 | any / 8 MB | with losses | see "R8 modules" |
| ESP32-C6-WROOM-1-N4, N8 | 4–8 MB / none | yes | |
| ESP32-S3-WROOM-1U-*, ESP32-C6-WROOM-1U-* | | no | external-antenna variants; the layout relies on the PCB antenna overhanging the board edge |

JLCPCB part numbers: N8R2 is C2913204, C6 N8 is C5366877.

### What differs between S3 and C6

| | S3 | C6 |
|---|---|---|
| Radio | Wi-Fi 4, Bluetooth LE | Wi-Fi 6, Bluetooth LE, Zigbee, Thread |
| USB | full device (HID possible) | serial port and JTAG only |
| PSRAM | R2 / R8 variants | none |
| J6 pin 12 | IO41 | not connected |

## Footprint

The board carries the universal footprint
`pws-kicad-lib:PWS-ESP32-S3-C6-WROOM-1`. The module is soldered by hand: JLCPCB
fits ESP32 modules only with standard assembly, not economic.

- Only the two side rows have pads: 1–14 and 27–40. They are identical on the
  S3 and the C6.
- There is no centre ground pad. Its position differs by about 2 mm between the
  two modules and it cannot be reached with an iron. A keepout in the footprint
  and a rule area on the board keep tracks and vias out of both positions on
  the module side.
- The S3 bottom row (pads 15–26) has no pads either: nothing connects there and
  the C6 has no pads in that place. Tracks may pass under it. The bare pads of
  an S3 module then rest on solder mask, so keep vias out from under that row
  (board y ≈ 68.2–69.7 mm, x 127–143 mm) or make sure they are tented.
- DRC reports "No pad found for pin 15…26 / 41" for U5. This is expected: the
  symbol still has those pins.

`pws-kicad-lib:WIRELM-SMD_ESP32-S3-WROOM-1` is the full S3 footprint with all
pads and the centre pad, for factory assembly of S3 modules only.

## Pin assignment

Pad numbers follow the S3 module. Net names in the schematic use S3 GPIO numbers.

| Pad | S3 | C6 | Function |
|---|---|---|---|
| 3 | EN | EN | RESET button (SW2), RC 10 k / 1 µF, on J5 |
| 4 | IO4 | GPIO4 | J6 pin 5 |
| 5 | IO5 | GPIO5 | J6 pin 6 |
| 6 | IO6 | GPIO6 | RGB strip data (J1) |
| 7 | IO7 | GPIO7 | J6 pin 7 |
| 8 | IO15 | GPIO0 | S8 sensor TX → MCU RX |
| 9 | IO16 | GPIO1 | MCU TX → S8 sensor RX |
| 10 | IO17 | GPIO8 | J6 pin 8, pulled up by R12 |
| 11 | IO18 | GPIO10 | J6 pin 9 |
| 12 | IO8 | GPIO11 | J6 pin 10 |
| 13 | IO19 | GPIO12 | USB D− |
| 14 | IO20 | GPIO13 | USB D+ |
| 27 | IO0 | GPIO9 | BOOT button (SW1), on J5 |
| 28 | IO35 | GPIO18 | LINK LED |
| 29 | IO36 | GPIO19 | USER1 button (SW3) |
| 30 | IO37 | GPIO20 | J6 pin 11 |
| 31 | IO38 | GPIO21 | motor A step |
| 32 | IO39 | GPIO22 | motor A direction |
| 33 | IO40 | GPIO23 | motor B step |
| 34 | IO41 | not connected | J6 pin 12 |
| 35 | IO42 | GPIO15 | motor B direction |
| 36 | RXD0 | RXD0 | UART0, on J5 |
| 37 | TXD0 | TXD0 | UART0, on J5 |
| 38 | IO2 | GPIO3 | I2C SDA |
| 39 | IO1 | GPIO2 | I2C SCL |

The bottom row of the S3 module (pads 15–26) is not used and has no pads on
the board: the C6 has no pads there.

The pinout is not compatible with the v2 board. v3 needs its own firmware
configuration for each module.

## VID6608 pinout

The VID6608 datasheet (`datasheet/VID6608.pdf`) contradicts itself for the SOP-16
package: the "Pin Description" table swaps the control inputs of drivers A and B.
The "Pin Configuration" drawing is the correct one, and the schematic symbol
`pws-kicad-lib:VID6608` follows the drawing:

| Function | Driver A | Driver B | Table in the datasheet (wrong) |
|---|---|---|---|
| f(scx), step | pin 10 | pin 2 | 2 / 10 |
| CW/CCW, direction | pin 9 | pin 1 | 1 / 9 |
| Coil outputs | pins 3–6 | pins 11–14 | same |

So `MA-F` / `MA-CW` go to pins 10 / 9 and drive J2 (`MA`), `MB-F` / `MB-CW` go to
pins 2 / 1 and drive J3 (`MB`). This is intentional and matches the v2 board; do
not "fix" it to match the table.

## Buttons

| Ref | Name | Net | Circuit |
|---|---|---|---|
| SW1 | BOOT | IO0 / GPIO9 | R4 12 k pull-up, C4 100 nF to GND, R3 470 Ω in series to the module |
| SW2 | RESET | EN | straight to GND, in parallel with C8 1 µF; R9 10 k pull-up |
| SW3 | USER1 | IO36 / GPIO19 | R6 12 k pull-up, C5 100 nF to GND, R5 470 Ω in series to the module |

- Manual download mode: hold BOOT, press and release RESET, release BOOT.
- SW1 and SW3 have a 1.2 ms RC filter (12 k × 100 nF). It shortens contact
  bounce but does not remove it; USER1 still needs debouncing in firmware.
- Do not raise C4 above 100 nF. At power-up IO0 must be high before EN leaves
  reset: IO0 gets there in about 1.7 ms, EN is released after 3–14 ms. With
  220 nF the worst-case margin is gone and the module may start in download
  mode.
- J5 pin 6 (BOOT) connects to the module pad before R3, so an ESP-Prog is not
  slowed down by C4.
- SW2 needs no debouncing: EN rises through R9 and C8 in about 10 ms.

## R8 modules

On S3 modules with 8 MB PSRAM (`R8`) the module itself uses IO35, IO36 and IO37,
so pads 28–30 are dead. Only secondary functions sit there on purpose:

| Pad | Lost with an R8 module |
|---|---|
| 28 | LINK LED |
| 29 | USER1 button |
| 30 | J6 pin 11 |

Motors, both sensors, I2C, the RGB strip, USB, BOOT and the other seven J6 pins
keep working.

## Strapping pins

| Pad | Module | Pin | What the board does |
|---|---|---|---|
| 27 | both | IO0 / GPIO9 | BOOT button (SW1) with 12 k pull-up |
| 10 | C6 | GPIO8 | must be high when entering download mode; R12 (12 k to 3V3) provides it. Do not pull this J6 pin low at reset |
| 35 | C6 | GPIO15 | selects the JTAG source, but only if `EFUSE_JTAG_SEL_ENABLE` is burnt. With default eFuses the level is ignored. The pin has no internal pull, so it floats until firmware drives it |
| 4, 5 | C6 | GPIO4, GPIO5 | MTMS / MTDI straps; do not drive these J6 pins at reset |

If `EFUSE_JTAG_SEL_ENABLE` is ever burnt on a C6, add a pull resistor on pad 35.

S3 strapping pins IO3, IO45 and IO46 are in the unused bottom row.

## Connectors

| Ref | Purpose | Pins |
|---|---|---|
| J1 | RGB strip | 5V, IO6, GND |
| J2, J3 | motors A and B | VID6608 outputs |
| J4 | external power | 5V, GND |
| J5 | programming, ESP-Prog 2×3 order | 1 EN, 2 5V, 3 TXD0, 4 GND, 5 RXD0, 6 BOOT |
| J6 | spare GPIO | 1 5V, 2 3V3, 3–4 GND, 5 IO4, 6 IO5, 7 IO7, 8 IO17, 9 IO18, 10 IO8, 11 IO37, 12 IO41 |
| J7 | USB-C | power and USB data |

J5 pin 2 is tied to the 5V rail. An ESP-Prog set to 3.3 V will not power the board.

## Power

- USB-C with 5.1 k on both CC lines: the board draws 5 V from any source,
  including USB-PD chargers. It never negotiates a higher voltage.
- J4, J7 VBUS, J5 pin 2 and J1 pin 1 are one rail with no diode or fuse. Power
  applied to J4 back-feeds the USB host. Do not connect both at once.
- The regulator is AP2114H-3.3 (SOT-223, pinout GND / VOUT / VIN). Its input
  limit is 6 V, so J4 takes 5 V only.
  The `HA` variant (AP2114HA) has a different pinout and does not fit.
- C9 (47 µF electrolytic) is optional. Fit it when an RGB strip or the S8 sensor
  is connected, or when the supply cable is long. With C9 fitted the capacitance
  on VBUS exceeds the 10 µF USB limit; weak hubs may drop the port on plug-in.

## Assembly

Factory assembly covers the bottom side only: FRAM, regulator, USB ESD diode,
resistors and capacitors. Fitted by hand: the ESP32 module (U5 stays in the BOM
and placement file; deselect it when ordering), VID6608, the three buttons, USB
connector, LEDs, C9, all connectors, the S8 sensor and the AHT20 board.

The production files come from the Fabrication Toolkit plugin, which reads
footprint fields on the board (run Update PCB from Schematic first):

- `LCSC Part` holds the JLCPCB part number. Every factory-fitted part has one.
- Hand-fitted parts are marked "Exclude from BOM" in the schematic and
  "Exclude from position files" on the footprint, so they appear in neither
  file. A new hand-fitted part needs both flags.
- `FT Rotation Offset` corrects the placement angle of a single part. D1 has 90;
  the resulting orientation was checked in the JLCPCB placement preview.

| Parts | Value | JLCPCB part |
|---|---|---|
| C1–C5, C7 | 100 nF 50 V X7R | C49678 |
| C8 | 1 µF 50 V X7R | C28323 |
| C10 | 10 µF 25 V X5R | C15850 |
| C6, C11 | 22 µF 25 V X5R | C45783 |
| R1, R2 | 5.1 k | C27834 |
| R3, R5 | 470 Ω | C17710 |
| R9 | 10 k | C17414 |
| R10, R11 | 1 k | C17513 |
| R4, R6, R7, R8, R12 | 12 k | C17444 |
| U1 | MB85RC04V, SOIC-8 | C8738 |
| U5 | ESP32-S3-WROOM-1-N8R2 | C2913204 |
| U6 | AP2114H-3.3 | C150716 |
| D1 | USBLC6-2SC6 | C7519 |

All passives are 0805 from the JLCPCB basic list.

LED resistors R10 and R11 are 1 kΩ: low brightness from 3.3 V, checked on a
real LED.

LED polarity (D2 LINK, D3 PWR): the square pad is the cathode and goes to
ground. The short lead goes into the square pad, the long lead (anode) into the
round one. On a LED with trimmed leads the flat side of the body marks the
cathode (square pad).

## Layout rules

- `kicad-galoped-pcb-v3.kicad_dru` checks the USB data lines: no vias, length
  difference at most 2 mm.
- USB data, CC lines, the 5V and 3V3 rails and all ground vias are routed by
  hand and locked. Signals are autorouted around them.
- When ripping up the autorouted tracks, delete only unlocked items (Edit →
  Global Deletions, "Unlocked" only). Deleting all tracks also removes the
  locked power and ground vias.
- Net classes: signals 0.3 mm with 0.18 mm clearance, 5V and 3V3 0.8 mm with
  0.2 mm clearance.
- A rule area under the module forbids tracks and vias where the C6 ground pad
  lands (see "Footprint").
- The 3V3 pour under U6 on the bottom layer is the regulator heat spreader. A
  signal track across it can cut the regulator output off from the rest of the
  board, so check for unconnected 3V3 items after every autoroute. The same
  goes for ground: a button or capacitor pad can end up on a pour island with
  no via.
- The module antenna overhangs the top board edge. Keep copper and parts away
  from it.
