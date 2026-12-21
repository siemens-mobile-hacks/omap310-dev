# omap310-dev

C headers for the TI OMAP310 (Siemens SX1).
The OMAP310 has no public documentation; its description follows the public TI OMAP5910 documents.

The register descriptions live in [hwdb](https://github.com/siemens-mobile-hacks/hwdb) (`soc/omap/omap310.cfg`, `ip/ti/`), included here as the `hwdb` submodule.
Regenerate `include/gen` after changing them:

```sh
hwdb/tools/gen_headers.pl omap include/gen
```

Symbols: [cpu-OMAP310.txt](https://siepatch.dev/hwdb/cpu-OMAP310.txt) (Ghidra), [cpu-OMAP310.idc](https://siepatch.dev/hwdb/cpu-OMAP310.idc) (IDA).
