# papilio_wishbone_bram - AI Skill

This file provides machine-consumable details about the `papilio_wishbone_bram` library for AI assistants.

## Purpose
Block RAM (BRAM) Wishbone slave for high-speed burst transfer testing, DMA validation, and data integrity verification. Provides fast, predictable memory without register side effects.

## Hardware Specifications
- **Memory type**: Inferred block RAM (FPGA internal)
- **Access time**: Single-cycle read/write (pipelined)
- **Data widths supported**: 8, 16, 24, 32 bits
- **Configurable size**: 1KB to 64KB (via ADDR_WIDTH parameter)
- **Byte enable**: Full support via `wb_sel_i`
- **No external pins**: Internal FPGA component only

## Gateware Module

### wb_bram.v
Block RAM with standard Wishbone Classic Slave interface.

**Parameters:**
- `ADDR_WIDTH` (default 10): Number of address bits (10=1KB, 12=4KB, 16=64KB)
- `DATA_WIDTH` (default 32): Data bus width in bits (8, 16, 24, or 32)

**Ports:**
```verilog
module wb_bram #(
    parameter ADDR_WIDTH = 10,
    parameter DATA_WIDTH = 32
) (
    input  wire                     wb_clk_i,   // Wishbone clock
    input  wire                     wb_rst_i,   // Active-high reset
    input  wire                     wb_cyc_i,   // Cycle valid
    input  wire                     wb_stb_i,   // Strobe
    input  wire                     wb_we_i,    // Write enable
    input  wire [ADDR_WIDTH-1:0]    wb_adr_i,   // Address
    input  wire [DATA_WIDTH-1:0]    wb_dat_i,   // Write data
    input  wire [DATA_WIDTH/8-1:0]  wb_sel_i,   // Byte select
    output reg  [DATA_WIDTH-1:0]    wb_dat_o,   // Read data
    output reg                      wb_ack_o    // Acknowledge
);
```

**Memory Layout:**
- Word-aligned addressing (address is in bytes, but aligned to DATA_WIDTH/8)
- Byte enables allow partial writes within a word
- Zero-initialized on reset for predictable simulation

**Timing:**
- **Write**: Single-cycle, ACK on same clock as STB
- **Read**: Single-cycle pipelined (data registered), ACK on clock after STB
- **No wait states**: Maximum Wishbone bus throughput

## Memory Map
BRAM is an internal component with no fixed address. The address is determined by the top-level Wishbone interconnect that connects to this slave.

**Typical Usage:**
- Place at high address range (e.g., 0x8000-0x8FFF for 4KB BRAM)
- Keep below register spaces to avoid conflicts
- Recommended: Reserve upper address space for memory blocks

**Example Address Decoding:**
```verilog
// 4KB BRAM at 0x8000-0x8FFF (address bits [15:12] == 4'h8)
wire bram_sel = wb_cyc & (wb_adr[15:12] == 4'h8);
wb_bram #(.ADDR_WIDTH(12)) bram_inst (
    .wb_cyc_i(bram_sel),
    .wb_adr_i(wb_adr[11:0]),  // Use lower 12 bits as BRAM address
    // ... other ports
);
```

## Firmware API

### Class: PapilioBram

**Initialization:**
```cpp
PapilioBram(uint16_t baseAddress, uint16_t sizeBytes);
bool begin();
```

**Direct Access:**
```cpp
uint8_t read8(uint16_t offset);
uint16_t read16(uint16_t offset);
uint32_t read32(uint16_t offset);

void write8(uint16_t offset, uint8_t data);
void write16(uint16_t offset, uint16_t data);
void write32(uint16_t offset, uint32_t data);
```

**Burst Operations:**
```cpp
void writeBurst8(uint16_t startOffset, const uint8_t* data, uint16_t count);
void readBurst8(uint16_t startOffset, uint8_t* data, uint16_t count);

void writeBurst16(uint16_t startOffset, const uint16_t* data, uint16_t count);
void readBurst16(uint16_t startOffset, uint16_t* data, uint16_t count);

void writeBurst32(uint16_t startOffset, const uint32_t* data, uint16_t count);
void readBurst32(uint16_t startOffset, uint32_t* data, uint16_t count);
```

**Utility:**
```cpp
void fill(uint8_t value);                              // Fill entire BRAM
bool verify(const uint8_t* expected, uint16_t size);   // Compare contents
void dump(uint16_t startOffset, uint16_t wordCount);   // Debug print
```

## Common Operations

### Instantiate BRAM in Top Module
```verilog
// 4KB BRAM at 0x8000-0x8FFF
wb_bram #(
    .ADDR_WIDTH(12),  // 4KB = 2^12 bytes
    .DATA_WIDTH(32)   // 32-bit words
) bram_inst (
    .wb_clk_i(sys_clk),
    .wb_rst_i(reset),
    .wb_cyc_i(wb_cyc & bram_cs),  // Chip select from decoder
    .wb_stb_i(wb_stb),
    .wb_we_i(wb_we),
    .wb_adr_i(wb_adr[11:0]),  // Use lower 12 bits
    .wb_dat_i(wb_dat_m2s),
    .wb_sel_i(wb_sel),
    .wb_dat_o(bram_wb_dat),
    .wb_ack_o(bram_wb_ack)
);
```

### Firmware Burst Write Test
```cpp
#include <PapilioBram.h>

PapilioBram bram(0x8000, 4096);  // 4KB at 0x8000

void setup() {
    bram.begin();
    
    // Create test pattern
    uint32_t testData[256];
    for (int i = 0; i < 256; i++) {
        testData[i] = 0xDEAD0000 | i;
    }
    
    // Burst write
    bram.writeBurst32(0, testData, 256);
    
    // Burst read back
    uint32_t readData[256];
    bram.readBurst32(0, readData, 256);
    
    // Verify
    if (bram.verify((uint8_t*)testData, 1024)) {
        Serial.println("PASS: Data integrity verified");
    }
}
```

### DMA Performance Test
```cpp
// Measure throughput for different burst sizes
void benchmarkBurst(uint16_t wordCount) {
    uint32_t data[wordCount];
    
    unsigned long start = micros();
    bram.writeBurst32(0, data, wordCount);
    unsigned long writeTime = micros() - start;
    
    start = micros();
    bram.readBurst32(0, data, wordCount);
    unsigned long readTime = micros() - start;
    
    Serial.printf("Burst size: %d words\n", wordCount);
    Serial.printf("Write: %.2f KB/s\n", (wordCount * 4.0) / writeTime * 1000);
    Serial.printf("Read: %.2f KB/s\n", (wordCount * 4.0) / readTime * 1000);
}
```

## Use Cases

### 1. Burst Transfer Validation
Verify that burst write/read operations preserve data integrity across large transfers (256-1024 words).

### 2. FIFO Buffer Testing
Use BRAM to simulate FIFO behavior and validate buffering strategies for streaming data.

### 3. DMA Benchmarking
Measure end-to-end DMA throughput by timing burst transfers of various sizes.

### 4. Multi-Width Testing
Test 8/16/32-bit access patterns to validate Wishbone bridge width handling and byte-enable logic.

### 5. Data Pattern Verification
Write complex patterns (walking ones, PRBS, counters) and verify read-back to catch subtle bus errors.

## Notes for AI Assistants

### When Modifying This Library
- BRAM size affects FPGA resource usage (block RAMs)
- Maintain single-cycle ACK for performance testing validity
- Byte enables must work correctly for partial writes
- Address decoder in top module determines BRAM location
- No constraint files needed (internal component)

### Troubleshooting Patterns
- **Data corruption**: Check byte enables and address alignment
- **Slow performance**: Verify single-cycle ACK, check for wait states in bridge
- **Synthesis fails**: ADDR_WIDTH too large for target FPGA (reduce size)
- **Read data wrong**: Ensure pipelined read timing (1-cycle delay)

### Adding Features
- **ECC support**: Add parity/ECC logic in memory array
- **Dual-port access**: Modify to dual-port BRAM for simultaneous access
- **Write-through cache**: Add cache layer for faster repeated access
- **Debug interface**: Add read-only debug port for monitoring

### Integration Patterns
- **With papilio_wishbone_bus**: Primary use case for burst testing
- **With DMA controller**: Connect as DMA target for high-speed transfers
- **With address decoder**: Use wb_address_decoder modules for multiple BRAMs
- **With test harness**: Integrate in automated test frameworks

## Testing

### Simulation (Required)
Location: `tests/sim/tb_wb_bram.v`
- Verify single-word write/read operations
- Test burst transfers (sequential addresses)
- Validate byte enable functionality
- Check reset behavior (zero initialization)
- Test address boundary conditions

### Hardware Tests (Recommended)
Location: `tests/hw/test_bram.cpp`
- Basic write/read at various offsets
- Burst transfers of different sizes (1, 16, 64, 256 words)
- Data pattern testing (0x00, 0xFF, 0xAA, 0x55, counters)
- Performance benchmarking

## Resource Utilization

Typical FPGA resource usage (Gowin GW1NSR-4C):

| ADDR_WIDTH | Size | Block RAMs | LUTs |
|------------|------|------------|------|
| 10 | 1KB | 1 | ~20 |
| 12 | 4KB | 2-4 | ~20 |
| 14 | 16KB | 8-16 | ~25 |
| 16 | 64KB | 32-64 | ~30 |

Note: Block RAM count varies by FPGA architecture and DATA_WIDTH.

## Repository
https://github.com/Papilio-Labs/papilio_wishbone_bram

## Related Libraries
- `papilio_wishbone_bus`: Wishbone master for accessing BRAM
- `papilio_dev_tools`: Testing infrastructure for validation
- `papilio_wishbone_register`: Simpler register-based slave for comparison
