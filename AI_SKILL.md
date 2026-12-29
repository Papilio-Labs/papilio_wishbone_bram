# papilio_wishbone_bram - AI Skill

Machine-consumable summary of the library. The README has the full user documentation.

## Purpose
Block RAM behind a Wishbone slave port for burst, FIFO and DMA tests and for general memory use.

## Hardware
- Inferred block RAM, single write port, registered read (maps to BSRAM in Gowin EDA and Yosys; 6 BSRAM for 1024 x 32 on the GW2A-18)
- One-clock acknowledge, byte enables through `wb_sel_i`, no external pins

## Gateware (`gateware/wb_bram.v`, README in `gateware/README.md`)
```verilog
module wb_bram #(parameter ADDR_WIDTH = 10, parameter DATA_WIDTH = 32) (
    input  wire clk, input wire rst,
    input  wire wb_cyc_i, input wire wb_stb_i, input wire wb_we_i,
    input  wire [ADDR_WIDTH-1:0]   wb_adr_i,    // word address
    input  wire [DATA_WIDTH-1:0]   wb_dat_i,
    input  wire [DATA_WIDTH/8-1:0] wb_sel_i,
    output reg  [DATA_WIDTH-1:0]   wb_dat_o,
    output reg  wb_ack_o);
```
- `ADDR_WIDTH` is the number of word-address bits: 2^ADDR_WIDTH words.
- Wire on the extended tier: `` `EXT_CONNECT(wb_bram #(.ADDR_WIDTH(10), .DATA_WIDTH(32)), ext_bram)); `` (enable `,`PWB_EXT_PORTS`).
- The bus passes the byte address straight through, and `PapilioWbBram` uses one word (lane 0) per byte, so the ESP32 byte window is 2^ADDR_WIDTH bytes (1 KB for ADDR_WIDTH 10).

## Memory map
Base address is chosen by the top-level wiring (extended tier starts at 0x2000). Byte `n` is at `base + n`.

## Firmware (`src/`)
- `PapilioWbBram(uint16_t baseAddress = 0x2000, uint16_t size = 1024)`, `bool begin()`
- `read8/16/32(offset)`, `write8/16/32(offset, value)` (little-endian, byte by byte), `fill(offset, length, value)`, `readBlock`, `writeBlock`, `getBaseAddress()`, `getSize()`
- Needs `wishboneInit(&spi, cs)` from `papilio_wishbone_bus`. SPI pins on the Papilio RetroCade: GPIO 1 (CLK), 2 (MOSI), 3 (CS), 4 (MISO). Never use GPIO 10-13.
- CLI plugin `PapilioWbBramOS` (only with `ENABLE_PAPILIO_OS`): `wb_bram info|read <addr> [8|16|32]|write <addr> <value> [8|16|32]|dump <start> [length]|fill <start> <end> <value>|tutorial|help`. Sketch loop calls `PapilioOS.handle()`.
- `papilio_os` is an optional dependency.

## Tests
- `tests/sim`: `python run_all_sims.py` runs `tb_wb_bram.v` with Icarus Verilog (reset, single/multiple words, byte enables, 16-word burst, patterns, last address).
- `tests/hw`: ESP32 sketch `main_bram_test.cpp`; needs the reference FPGA design in `papilio_wishbone_bus/tests/hw/fpga`.

## Notes for AI Assistants
- A larger `ADDR_WIDTH` uses more block RAM; the GW2A-18 has 46 BSRAM.
- Keep the memory map in this file, the README and `PapilioWbBram` in step with the gateware.
- Keep to the Papilio library standards (README, AI_SKILL.md, `src/`, `examples/`, `tests/sim`, `tests/hw`, `library.json`).

## Repository
https://github.com/Papilio-Labs/papilio_wishbone_bram
