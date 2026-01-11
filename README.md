# Matek H7A3-Slim USB CDC + UART Console Boilerplate

This project is a minimal STM32H7A3 (MatekH7A3-Slim) bring-up that provides:
- USB CDC console (Serial over USB)
- USART1 console (PB14/PB15, 115200 8N1)
- VBAT measurement via ADC1 (PC0, scaled)

It is intended as a stable starting point for new firmware on this board.

## Board
- Mateksys H7A3-Slim flight controller
- MCU: STM32H7A3xx
- USB: OTG1 (PA11/PA12, embedded FS PHY)
- USART1: PB14 (TX), PB15 (RX)
- VBAT: ADC1 channel 10 (PC0)

## Project Layout
- `src/main.c`  
  App entry point, console printing, VBAT heartbeat.
- `src/system_clock.c`  
  Clock setup (HSI + HSI48 for USB).
- `src/periph_init.c`  
  GPIO/UART/ADC/USB init. USB regulator is disabled (external VDDUSB).
- `src/usbd_*` and `lib/usb_device/*`  
  USB CDC device stack.
- `include/periph_init.h`  
  Peripheral handles and VBAT scaling constants.
- `platformio.ini`  
  PlatformIO build configuration and DFU upload flags.
- `ldscripts/`  
  Linker scripts for full flash or app offset.

## Build
Requires PlatformIO:

```sh
pio run
```

## Flash
Default upload uses DFU and writes at `0x08000000` (bootloader area is overwritten):

```sh
pio run -t upload
```

Manual DFU example:

```sh
dfu-util -a 0 --dfuse-address 0x08000000:leave -D .pio/build/matek_h7a3_slim/firmware.bin
```

If you want to keep the ArduPilot bootloader, use the app offset linker
script `ldscripts/matek_h7a3_slim_app.ld` and flash at `0x08008000`.

## Consoles
- **USART1**: PB14 (TX), PB15 (RX), 115200 8N1
- **USB CDC**: appears as `/dev/tty.usbmodem*` on macOS

The app prints a heartbeat every second to both consoles:
```
HB vbat=XXXXmV tick=YYYYY
```

## VBAT Measurement
VBAT is read from ADC1 channel 10 (PC0). Scaling is in `include/periph_init.h`:

```c
#define HAL_BATT_VOLT_SCALE 21.0f
```

Adjust the scale if your board or divider differs.

## USB Power Note (Important)
This board supplies **external VDDUSB**, so the internal USB regulator must be
disabled. The code does this in `src/periph_init.c`:

```c
HAL_PWREx_DisableUSBReg();
```

If you enable the internal regulator, USB CDC will not enumerate.

## Useful Commands
List USB serial devices (macOS):

```sh
ls /dev/tty.usb*
```

## References
- ArduPilot hwdef: `libraries/AP_HAL_ChibiOS/hwdef/MatekH7A3/hwdef.inc`
- Matek H7A3-Slim product page: https://www.mateksys.com/?portfolio=h7a3-slim

## Credits
Built with the help of Codex (GPT-5).
