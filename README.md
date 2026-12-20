# omap310-dev

C headers for the registers of the TI OMAP310 (Siemens SX1), generated from register descriptions.

The OMAP310 has no public documentation.
It is the handset variant of the OMAP1510/OMAP5910, so the descriptions follow the public OMAP5910 documents: the data manual SPRS197, the SPRU reference guides and the silicon errata SPRZ016.
Each module file names its source.
Modules on the DSP side are not confirmed on the OMAP310.

## Usage

```sh
perl tools/gen_headers.pl
arm-none-eabi-gcc -DOMAP310 -Iinclude -mcpu=arm9tdmi ...
```

```c
#include <omap.h>

TIMER_CNTL_TIMER(TIMER1) = TIMER_CNTL_TIMER_ST | TIMER_CNTL_TIMER_PTV_DIV8;
```

GCC has no `-mcpu=arm925t`; the TI925T core is ARMv4T.

## Data format

`data/omap310.cfg` lists the module instances, tab-separated:

```
UART1		0xFFFB0000	UART		L2:14
MCBSP2		0xFFFB1000	MCBSP		TX=L1:4,RX=L1:5,RX_OVERFLOW=L2:31
```

- The module column names a file in `data/modules/`; `-` gives only the base and the IRQs.
- An IRQ `[NAME=]L1:n` or `L2:n` becomes `<INSTANCE>[_NAME]_IRQ`, defined as `IRQ_L1(n)` (0–31) or `IRQ_L2(n)` (32–63).

`data/modules/<NAME>.cfg` describes one IP block, indented with tabs:

```
.name TIMER
.descr MPU 32-bit OS/general-purpose timer (SPRU682A section 1)
.multi 1
.width 32

CNTL_TIMER	0x00	Control timer
	ST		0	1	Start/stop timer
		STOP=0
		START=1
```

- `.multi 1`: the instances share the layout and the macros take the instance base, `TIMER_CNTL_TIMER(TIMER1)`.
- `.width` sets the access width of the registers that follow, until the next `.width`.
- A register is `NAME OFFSET DESCR`, a register array `NAME START-END STEP DESCR`.
- A field is `NAME BIT SIZE DESCR`; named values are unshifted.

## Rules

1. Names are exactly TI's, without the module or instance prefix: `UART1_LSR` → `LSR`. Characters invalid in C become `_`, with the original in a comment. Never invent a name.
2. The SPRU reference guide wins over SPRS197 for names, offsets and widths; a conflict gets a comment with both values.
3. Leave out reserved bits and a field that covers the whole register.
4. Named values only where TI gives the encodings a meaning.
5. No reset values and no access types.
6. Repeated registers are arrays, not copies.
7. Comments only for document conflicts, errata and OMAP310 uncertainty, with the source.
