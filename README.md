# bdmtoy-stlink

## ST-Link V2 clone (MPC5xx BDM)

On each New BDM reset the dongle holds HRESET low for 1 ms, then waits
1 ms after release before lowering DSCK. A target watchdog can still reset
the CPU during a long upload. Restore the RAM mapping on each BDM re-entry
and verify transferred data before starting the kernel.

Build the alternate STM32F103C8T6 firmware with GNU Arm Embedded:

```sh
cd firmware
make BOARD=stlink
```

The image is generated as `bin/stlink/firmware.bin` (flash address
`0x08000000`), with ELF and Intel HEX versions alongside it. The original
BDMToy build remains the default. Program the dongle through its own internal
SWD pads (PA13/PA14) using a separate probe.

This profile assumes the following common aluminum-case clone wiring. Check
continuity before connecting the target; clone layouts vary.

| Dongle header | STM32 GPIO | Standard MPC561 BDM header |
| --- | --- | --- |
| SWCLK | PA5 (output) | 4, DSCK |
| SWDIO | PB14 (output) | 8, DSDI |
| SWIM | PB7 (input, feedback path) | 10, DSDO |
| RST | PB6 (open drain) | 7, HRESET |
| GND | GND | 3 or 5, GND |

Pin mapping reference: https://juju.nz/michaelh/project/st_link_dev/ .
MPC561 BDM connector reference: https://www.nxp.com/docs/en/application-note/AN2000.pdf .
Use a separately powered target, with compatible signal levels for the
MPC561's 2.6 V outputs. Reset requires an external target-side pull-up.

This build supports New BDM only. Use memory reads for transfers because the SPI2 DMA dump requires the original board. The tracked firmware/bin/firmware.bin is for the original board.

## Upstream overview

! IMPORTANT ! IMPORTANT ! IMPORTANT ! IMPORTANT ! IMPORTANT ! IMPORTANT !
* Firmwares built / uploaded before 21/9/2022 must be updated to function with the current host code/apps.



Info will follow... Basically it's a oldbdm, newbdm, sbdm, jtag, nexus adapter ..thing.
I got really tired of having a bunch of different adapters for different targets so I started working on one to rule them all.

Currently supports:
* Old BDM: Trionic 5.2/5.5(Most replacement flash is supported too), 7, 8, 8 mcp.
* NEXUS: Confirmed working on mpc5566 but there is nothing supported due to their locked down nature.
* SBDM: SIU from 9-5 MY06+, SID from 9-5MY04-05 (Including their eeprom) and some toy code for a random BMW cluster I found in a box.
* New BDM: EDC16C39 main flash and eeprom.


The adapter is based around a simple stm32f103 board (with VERY ugly code atm).
Pinouts can be found in common.h inside the firmware folder.
Jumper cables works fine for SBDM but you really need a decent, preferably shielded, cable for old/new BDM since it can run at up to 12 MHz.

Currently only gui apps (Linux app pictured, there's also one for Windows)
![alt text](/bdmstuff.png)

Ain't many wires to keep track of:
![alt text](/pinout.png)
