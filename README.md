# omap310-dev

C headers for the TI OMAP310 of the Siemens SX1.

The OMAP310 has no public documentation.
Its description follows the public TI OMAP5910 documents.

The registers are described in [hwdb](https://github.com/siemens-mobile-hacks/hwdb) (`soc/omap/omap310.cfg`, `ip/ti/`), a sibling of this repository in the emulator tree.
After changing them, regenerate `include/gen` from the emulator tree:

```sh
hwdb/tools/bsp.sh
```

Symbols: [cpu-OMAP310.txt](https://siepatch.dev/hwdb/cpu-OMAP310.txt) (Ghidra), [cpu-OMAP310.idc](https://siepatch.dev/hwdb/cpu-OMAP310.idc) (IDA).

## Layout

| Path | Contents |
|---|---|
| `include/` | Headers: `omap.h`, the memory map in `omap-memory.h`, the generated registers in `gen/` |
| `lib/` | BSP library and CMake toolchain: start code, clocks, EMIF, UART console, stopwatch |
| `loaders/bsl/` | BSL: a small firmware at the reset vector that loads code over UART1 with the preloader89 protocol |
| `boot/` | Built BSL images, `bsl-<board>.bin` |
| `host/`, `boot.sh` | Host loader: loads a binary through the BSL and prints its output; serves the USB tests over USB/IP |
| `unit/` | Peripheral tests; their expectations come from the OMAP5910 documents, since no SX1 is available to check them |

The build needs `arm-none-eabi-gcc` and the `third_party/printf` submodule (`git submodule update --init`); the host loader needs Python 3 with pyserial.

## BSL

The OMAP310 has no boot ROM: it starts from flash chip select 0.
The BSL sets up the clocks and the SDRAM like the SX1 U-Boot, then serves `HELLO`, `WRITE` and `GO` of the [preloader89 protocol](https://github.com/Azq2/pmb887x-dev/blob/master/loaders/preloader/PROTOCOL.md) on UART1 at 115200 baud, without LZ4 and speed changes.

```sh
loaders/bsl/build.sh    # writes boot/bsl-siemens-sx1.bin
```

The unit test build pads it with erased flash to `unit/build/<board>/fullflash.bin`, which the emulator takes as the fullflash.
`boot.sh` loads a binary through the running BSL and prints its output:

```sh
./boot.sh unit/build/siemens-sx1/timer.bin --device /dev/ttyUSB0
```

## Unit tests

From pmb887x-emu:

```sh
tools/unit.py -d siemens-sx1 -f omap-bsp/unit/build/siemens-sx1/fullflash.bin --unit-root omap-bsp/unit -u timer -- --headless
```

The USB tests other than `usb` print `# HOST-CMD: USB_TEST`: `host/usbtest.py` then imports the device from the emulator's USB/IP server (`PMB887X_USB_IP`, which `tools/unit.py` sets for tests with `--usb-ip`), reads the test output from USB and runs the transfers the test asks for.
The protocol is described at the top of `host/usbtest.py`.
