# Papilio Wishbone BRAM

A simple BRAM-based Wishbone slave for testing burst transfers, FIFO buffering, and DMA modes.

## Overview

This library provides a block RAM (BRAM) Wishbone slave that acts as fast, predictable memory for validating high-speed burst transfers. Unlike registers with side effects, this memory allows:

- **Large burst testing**: Write 256+ words and read them back
- **Data integrity verification**: Memory contents persist for verification
- **Throughput measurement**: Single-cycle ACK enables max-speed testing
- **DMA validation**: Handle large transfers (1KB-4KB) for DMA testing

## Features

- ✅ Standard Wishbone Servant (Slave) interface
- ✅ Single-cycle read/write access (pipelined)
- ✅ Configurable address and data width
- ✅ Byte-enable support (`wb_sel_i`)
- ✅ Inferred BRAM for efficient synthesis
- ✅ Zero-initialized for predictable simulation

## Module: `wb_bram`

### Parameters

| Parameter | Default | Description |
|-----------|---------|-------------|
| `ADDR_WIDTH` | 10 | Address bits (10 = 1KB, 12 = 4KB) |
| `DATA_WIDTH` | 32 | Data bus width in bits |

### Ports

Standard Wishbone Servant interface:

```verilog
module wb_bram #(
    parameter ADDR_WIDTH = 10,
    parameter DATA_WIDTH = 32
) (
    input  wire                     wb_clk_i,
    input  wire                     wb_rst_i,
    input  wire                     wb_cyc_i,
    input  wire                     wb_stb_i,
    input  wire                     wb_we_i,
    input  wire [ADDR_WIDTH-1:0]    wb_adr_i,
    input  wire [DATA_WIDTH-1:0]    wb_dat_i,
    input  wire [DATA_WIDTH/8-1:0]  wb_sel_i,
    output reg  [DATA_WIDTH-1:0]    wb_dat_o,
    output reg                      wb_ack_o
);
```

## Usage Example

### Integration into Top-Level Design

```verilog
// Instantiate 4KB BRAM at address 0x8000-0x8FFF
wb_bram #(
    .ADDR_WIDTH(12),  // 12 bits = 4KB
    .DATA_WIDTH(32)
) bram_inst (
    .wb_clk_i(clk),
    .wb_rst_i(rst),
    .wb_cyc_i(wb_cyc & (wb_adr[15:12] == 4'h8)),  // Address decode
    .wb_stb_i(wb_stb),
    .wb_we_i(wb_we),
    .wb_adr_i(wb_adr[11:0]),
    .wb_dat_i(wb_dat_m2s),
    .wb_sel_i(wb_sel),
    .wb_dat_o(bram_wb_dat),
    .wb_ack_o(bram_wb_ack)
);
```

### Firmware Testing

```cpp
#define BRAM_BASE 0x8000
#define BRAM_SIZE 4096  // 4KB

// Write burst test data
uint32_t testData[256];
for (int i = 0; i < 256; i++) {
    testData[i] = 0xDEAD0000 | i;
}

// Burst write to BRAM
wishboneWriteBurst32(BRAM_BASE, testData, 256);

// Burst read and verify
uint32_t readData[256];
wishboneReadBurst32(BRAM_BASE, readData, 256);

// Verify data integrity
bool pass = true;
for (int i = 0; i < 256; i++) {
    if (readData[i] != testData[i]) {
        pass = false;
        Serial.printf("FAIL at word %d\n", i);
    }
}
```

## Memory Map Recommendation

For testing the Papilio Wishbone Bus:

```
0x0000-0x00FF: 8-bit registers
0x0100-0x017F: 16-bit registers
0x0180-0x01FF: 24-bit registers
0x0200-0x02FF: 32-bit registers
0x8000-0x8FFF: BRAM (4KB) - burst/DMA test area
```

## Performance

- **Throughput**: Single-cycle ACK (max Wishbone bus speed)
- **Latency**: 1 clock cycle read, 1 clock cycle write
- **Resource Usage**: 
  - 4KB BRAM: 1-2 block RAMs (depending on FPGA)
  - Logic: ~20 LUTs (address decode + control)

## Use Cases

1. **Burst Mode Validation**: Write/read large sequential blocks
2. **FIFO Testing**: Verify FIFO buffering with sustained transfers
3. **DMA Benchmarking**: Measure end-to-end DMA throughput
4. **Data Integrity**: Check that complex transfer patterns preserve data
5. **Performance Profiling**: Compare burst vs single-word efficiency

## Implementation Notes

- **BRAM Inference**: Uses `reg [DATA_WIDTH-1:0] mem [...]` - synthesizer infers block RAM
- **Single-Cycle ACK**: No wait states for max-speed testing
- **Byte Enables**: Supports partial writes via `wb_sel_i`
- **Pipelined**: Read data registered for proper BRAM timing

## Dependencies

- None (standalone Wishbone slave)

## License

MIT License (matches parent project)

## Version History

- **1.0.0** (2026-01-13): Initial implementation for burst/FIFO/DMA testing

## Papilio OS CLI Interface (Optional)

This library includes an **optional** interactive CLI for memory inspection and manipulation. Enable it by defining `ENABLE_PAPILIO_OS` before including the library.

### Enabling CLI Mode

Add to your `platformio.ini`:

```ini
build_flags = 
    -DENABLE_PAPILIO_OS
```

Or in your sketch:

```cpp
#define ENABLE_PAPILIO_OS
#include <PapilioOS.h>
#include <PapilioWbBram.h>

void setup() {
    Serial.begin(115200);
    PapilioOS.begin();  // Initialize CLI framework
}

void loop() {
    PapilioOS.handle();  // Process CLI commands
    // Your code here...
}
```

### Available Commands

The `wb_bram` module provides these commands:

| Command | Description | Example |
|---------|-------------|---------|
| `wb_bram info` | Display BRAM configuration | `wb_bram info` |
| `wb_bram read <addr> [width]` | Read from memory address | `wb_bram read 0x8000 32` |
| `wb_bram write <addr> <value> [width]` | Write to memory | `wb_bram write 0x8000 0xDEADBEEF 32` |
| `wb_bram dump <start> [end]` | Hex dump memory range | `wb_bram dump 0x8000 0x80FF` |
| `wb_bram fill <start> <end> <value>` | Fill memory with pattern | `wb_bram fill 0x8000 0x80FF 0xAA` |
| `wb_bram tutorial` | Interactive step-by-step guide | `wb_bram tutorial` |
| `wb_bram help` | Show command help | `wb_bram help` |

### Width Parameter

Commands that access memory support an optional **width** parameter:

- `8` - Read/write 8-bit (1 byte)
- `16` - Read/write 16-bit (2 bytes)
- `32` - Read/write 32-bit (4 bytes, default)

### CLI Usage Examples

**Entering CLI Mode:**

```
Type "papilio" or press ESC to enter CLI...

[papilio] 
```

**Viewing BRAM Configuration:**

```
[papilio] wb_bram info

BRAM Configuration:
  Base Address: 0x8000
  Size:         4096 bytes (4.0 KB)
  Data Width:   32 bits
  End Address:  0x8FFF
```

**Reading Memory:**

```
[papilio] wb_bram read 0x8000
Read from 0x8000 (32-bit): 0x00000000

[papilio] wb_bram read 0x8000 8
Read from 0x8000 (8-bit): 0x00
```

**Writing to Memory:**

```
[papilio] wb_bram write 0x8000 0xDEADBEEF 32
Wrote 0xDEADBEEF to 0x8000 (32-bit)
Verification: 0xDEADBEEF

[papilio] wb_bram write 0x8000 0x42 8
Wrote 0x42 to 0x8000 (8-bit)
Verification: 0x42
```

**Hex Dump (Memory Viewer):**

```
[papilio] wb_bram dump 0x8000 0x807F

Address  | 00 01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F | ASCII
---------|--------------------------------------------------|------------------
00008000 | EF BE AD DE 00 00 00 00 AA AA AA AA 55 55 55 55 | ................
00008010 | 00 11 22 33 44 55 66 77 88 99 AA BB CC DD EE FF | .."3DUfw........
00008020 | 48 65 6C 6C 6F 20 57 6F 72 6C 64 21 00 00 00 00 | Hello World!....
00008030 | FF FF FF FF FF FF FF FF 00 00 00 00 00 00 00 00 | ................
...

Read 128 bytes from 0x8000 to 0x807F
```

**Fill Memory Pattern:**

```
[papilio] wb_bram fill 0x8000 0x80FF 0xAA
Filling 256 bytes from 0x8000 to 0x80FF with 0xAA...
Done. Wrote 256 bytes.

[papilio] wb_bram dump 0x8000 0x803F
Address  | 00 01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F | ASCII
---------|--------------------------------------------------|------------------
00008000 | AA AA AA AA AA AA AA AA AA AA AA AA AA AA AA AA | ................
00008010 | AA AA AA AA AA AA AA AA AA AA AA AA AA AA AA AA | ................
00008020 | AA AA AA AA AA AA AA AA AA AA AA AA AA AA AA AA | ................
00008030 | AA AA AA AA AA AA AA AA AA AA AA AA AA AA AA AA | ................
```

**Interactive Tutorial:**

```
[papilio] wb_bram tutorial

╔══════════════════════════════════════╗
║  Wishbone BRAM Tutorial              ║
╚══════════════════════════════════════╝

This tutorial will guide you through:
  1. Viewing BRAM configuration
  2. Reading from memory
  3. Writing to memory
  4. Dumping memory regions
  5. Filling memory with patterns

Step 1: View BRAM Info
----------------------
Try the command: wb_bram info

Your turn> wb_bram info
[Configuration displayed...]

Step 2: Read from Memory
------------------------
Try: wb_bram read 0x8000 32

Your turn> ...
```

### Hex Dump Format

The `dump` command displays memory in a standard hex dump format:

- **Address Column**: Shows absolute memory address
- **Hex Bytes**: 16 bytes per line, space-separated
- **ASCII Column**: Printable characters shown, dots (`.`) for non-printable
- **Summary**: Reports total bytes and address range

### Command Details

#### Address Formats

Addresses and values can be specified in:
- **Hexadecimal** with `0x` prefix: `0x8000`, `0xDEADBEEF`
- **Decimal**: `32768`, `3735928559`

#### Bounds Checking

All commands validate addresses against configured BRAM size:
```
[papilio] wb_bram read 0x9000
Error: Address 0x9000 is out of bounds (max: 0x8FFF)
```

#### Tutorial Mode

The tutorial provides an interactive, step-by-step introduction:
- Validates your commands at each step
- Provides hints if commands are incorrect
- Allows early exit by typing `exit` or `quit`
- Works even when no BRAM is configured (explains the situation)

### Programming Examples

**Programmatic Access (always available):**

```cpp
#include <PapilioWbBram.h>

PapilioWbBram bram;

void setup() {
    // Configure 4KB BRAM at 0x8000
    bram.configure(0x8000, 4096, 32);
    
    // Read/write programmatically
    uint32_t value = bram.read32(0x8000);
    bram.write32(0x8000, 0xDEADBEEF);
    
    // Different widths
    uint8_t byte = bram.read8(0x8001);
    bram.write16(0x8002, 0x1234);
}
```

**With CLI (when ENABLE_PAPILIO_OS is defined):**

```cpp
#define ENABLE_PAPILIO_OS
#include <PapilioOS.h>
#include <PapilioWbBram.h>

PapilioWbBram bram;

void setup() {
    Serial.begin(115200);
    PapilioOS.begin();
    
    // Configure BRAM - CLI now has access
    bram.configure(0x8000, 4096, 32);
}

void loop() {
    PapilioOS.handle();  // Required for CLI
    
    // Your application logic
    if (!PapilioOS.isInCLIMode()) {
        // Normal operation when not in CLI
        bram.write32(0x8000, millis());
    }
}
```

### Use Cases for CLI

1. **Debugging**: Inspect memory contents during development
2. **Data Verification**: Check that burst writes completed correctly
3. **Pattern Testing**: Fill memory with test patterns, verify with dump
4. **Memory Mapping**: Explore memory layout and verify address decoding
5. **Interactive Testing**: Manually test memory access without recompiling

### Important Notes

- **Optional Dependency**: The CLI functionality requires the `papilio_os` library, but it's conditionally compiled. Your code works normally without `ENABLE_PAPILIO_OS` defined.
- **Zero Overhead**: When `ENABLE_PAPILIO_OS` is not defined, there is no code size or runtime penalty.
- **Non-Intrusive**: CLI commands only execute when you explicitly enter CLI mode by typing "papilio" or pressing ESC.
- **Performance**: Dump and fill commands may take time for large ranges (progress shown for fills).
