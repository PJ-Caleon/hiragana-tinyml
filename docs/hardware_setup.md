# Hardware setup

| Black Pill | Connects to |
|---|---|
| PA9 (TX) | USB-TTL RXD |
| PA10 (RX) | USB-TTL TXD |
| PB6 / PB7 | OLED SCL / SDA |
| PA13 / PA14 | ST-Link SWDIO / SWCLK |
| 3V3, GND | OLED power; common GND with every adapter |

Set the USB-TTL adapter to **3.3 V** logic. Power the board from one source only.

**OLED assumption:** 128×64, I2C address 0x3C, SSD1306. If the picture is shifted 2 px with junk at the
edge, it is probably an SH1106: pass `col_offset = 2` to `oled_init`. Some modules use 0x3D.
Many modules have on-board pull-ups; if not, add 4.7 kΩ on SCL and SDA.

## NixOS
`nix-shell` gives the toolchain. For device access add to your configuration:
```nix
users.users.<you>.extraGroups = [ "dialout" ];
services.udev.packages = [ pkgs.stlink pkgs.openocd ];
```

## Flash and debug
`make flash`; `make debug` opens GDB through OpenOCD (`break main`, `continue`,
`x/8wx 0x40011000` shows USART1 registers). Terminal check: `nix-shell -p picocom --run "picocom -b 115200 /dev/ttyUSB0"`.
If OpenOCD cannot connect, hold BOOT0 while resetting, then flash.
