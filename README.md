# papilio_wishbone_bram

A block RAM behind a Wishbone slave port, for memory tests, burst and DMA experiments. Comes with an Arduino class (8/16/32-bit access, fill, block transfers) and optional `papilio_os` commands (`wb_bram ...`).

## Install

PlatformIO `lib_deps`:

```
https://github.com/Papilio-Labs/papilio_wishbone_bram.git
```

Needs `papilio_wishbone_bus` (SPI-to-Wishbone bridge and `WishboneSPI.h`) and `papilio_spi_slave`. `papilio_os` is optional.

## Files

| Path | What |
|------|------|
| `gateware/wb_bram.v` | Block RAM slave (top module of this library) |
| `gateware/README.md` | Gateware ports, parameters and addressing |
| `src/PapilioWbBram.h/.cpp` | Driver class |
| `src/PapilioWbBramOS.h/.cpp` | Optional CLI plugin, compiled only when `ENABLE_PAPILIO_OS` is defined for the build (`-DENABLE_PAPILIO_OS`) |
| `examples/BramCLI` | Sketch with API and CLI |
| `tests/sim`, `tests/hw` | Simulation and hardware tests |

## FPGA

Put the RAM on the extended tier (0x2000-0xFFFF) of the template's bus:

```verilog
`EXT_CONNECT(wb_bram #(.ADDR_WIDTH(10), .DATA_WIDTH(32)), ext_bram));
```

(and enable `,`PWB_EXT_PORTS` in the `pwb_wb_system` instance). For several extended-tier peripherals use `EXT_SLOT_CONNECT` instead; see `papilio_wishbone_bus`.

`wb_bram` has no pins, so there is no constraint file to add.

| Parameter | Default | Meaning |
|-----------|---------|---------|
| `ADDR_WIDTH` | 10 | Word-address bits, 2^ADDR_WIDTH words |
| `DATA_WIDTH` | 32 | Word width |

The ESP32 class stores one byte per word (lane 0), so `ADDR_WIDTH` 10 gives a 1 KB byte window; native 32-bit masters see 4 KB. Each access is acknowledged one clock after the request. The memory is zeroed in simulation and infers block RAM in synthesis (6 BSRAM for 1024 x 32 on the GW2A-18).

### Memory map

| Address | Content |
|---------|---------|
| base + 0 ... base + 2^ADDR_WIDTH - 1 | RAM (byte `n` at `base + n` through `PapilioWbBram`) |

## ESP32 API

```cpp
#include <WishboneSPI.h>
#include <PapilioWbBram.h>

SPIClass fpgaSPI;
PapilioWbBram bram(0x2000, 1024);        // base address, size in bytes

void setup() {
  fpgaSPI.begin(1 /*CLK*/, 4 /*MISO*/, 2 /*MOSI*/, 3 /*CS*/);
  wishboneInit(&fpgaSPI, 3);
  bram.begin();
  bram.write32(0, 0xDEADBEEF);
  uint32_t v = bram.read32(0);
}
```

| Call | Description |
|------|-------------|
| `PapilioWbBram(baseAddress = 0x2000, size = 1024)` | Base byte address and size in bytes |
| `bool begin()` | Always `true`; the bus is set up with `wishboneInit` |
| `read8/16/32(offset)`, `write8/16/32(offset, value)` | Little-endian access, done byte by byte; out-of-range offsets are ignored (reads return 0) |
| `fill(offset, length, value)` | Fill a range |
| `readBlock(offset, buf, length)`, `writeBlock(offset, buf, length)` | Block transfers |
| `getBaseAddress()`, `getSize()` | Configuration |

### SPI pins (Papilio RetroCade)

ESP32 GPIO 1 = SPI CLK (FPGA A9), GPIO 2 = MOSI (L12), GPIO 3 = CS (J11), GPIO 4 = MISO (F10). Do not use GPIO 10-13: GPIO12 couples into the reset line on GPIO13.

## CLI (papilio_os)

```cpp
// platformio.ini: build_flags = -DENABLE_PAPILIO_OS
#include <PapilioOS.h>
#include <PapilioWbBram.h>

PapilioWbBram bram(0x2000, 1024);

void setup() {
  // ... wishboneInit, bram.begin() ...
  static PapilioWbBramOS bramOS(&bram);   // registers the commands; build it here, not as a global
  PapilioOS.begin();
}
void loop()  { PapilioOS.handle(); }
```

Type `papilio` in the serial monitor to enter the CLI, then:

| Command | Description |
|---------|-------------|
| `wb_bram info` | Base address and size |
| `wb_bram read <addr> [8\|16\|32]` | Read from an offset |
| `wb_bram write <addr> <value> [8\|16\|32]` | Write to an offset |
| `wb_bram dump <start> [length]` | Hex dump |
| `wb_bram fill <start> <end> <value>` | Fill a range |
| `wb_bram tutorial` | Interactive tutorial |
| `wb_bram help` | List commands |

Without `ENABLE_PAPILIO_OS` the plugin is not compiled and there is no dependency on `papilio_os`.

## Tests

* `tests/sim`: `python run_all_sims.py` (Icarus Verilog). Reset, single and multiple words, byte enables, a 16-word burst, patterns and the last address.
* `tests/hw`: ESP32 sketch for the reference FPGA design; see its README.

## License

MIT, see `LICENSE`.
