# omap310-dev

C headers for the TI OMAP310 of the Siemens SX1.

The OMAP310 has no public documentation.
Its description follows the public TI OMAP5910 documents.

The registers are described in [hwdb](https://github.com/siemens-mobile-hacks/hwdb) (`soc/omap/omap310.cfg`, `ip/ti/`), the `hwdb` submodule here.
After changing them, regenerate `include/gen`:

```sh
git submodule update --init
hwdb/tools/gen_headers.pl omap include/gen
```

Symbols: [cpu-OMAP310.txt](https://siepatch.dev/hwdb/cpu-OMAP310.txt) (Ghidra), [cpu-OMAP310.idc](https://siepatch.dev/hwdb/cpu-OMAP310.idc) (IDA).
