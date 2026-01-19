# Papilio Wishbone BRAM - Simulation Tests

This directory contains testbenches for verifying the Wishbone BRAM module.

## Test Files

### tb_wb_bram.v
Comprehensive testbench for `wb_bram.v` that validates:
- Reset behavior
- Single-word write/read operations
- Multiple address access
- Byte enable functionality (partial word writes)
- Sequential burst transfers (16 words)
- Data pattern verification (0xAA, 0x55, 0xFF, 0x00)
- Address boundary conditions (last word access)

**Configuration:**
- BRAM size: 4KB (ADDR_WIDTH=12)
- Data width: 32-bit
- Clock period: 10ns (100MHz)

**Expected Results:**
All tests should pass with zero errors, demonstrating:
- Single-cycle ACK for all operations
- Correct data retention across reads
- Proper byte-enable masking
- Full address range accessibility

## Running Simulations

### Method 1: Using run_all_sims.py (Recommended)
```bash
cd tests/sim
python run_all_sims.py
```

This script automatically:
1. Locates the workspace `papilio_dev_tools` library
2. Compiles all gateware modules (`gateware/*.v`)
3. Compiles all testbenches (`tb_*.v`)
4. Runs simulations with Icarus Verilog
5. Generates VCD waveforms for debugging

### Method 2: Manual Simulation
```bash
iverilog -o sim.vvp tb_wb_bram.v ../../gateware/wb_bram.v
vvp sim.vvp
gtkwave tb_wb_bram.vcd
```

## Test Coverage

| Test | Description | Coverage |
|------|-------------|----------|
| Reset | Verify clean initialization | Control logic |
| Single Word | Basic write/read cycle | Core functionality |
| Multiple Addresses | Non-sequential access | Address decoding |
| Byte Enables | Partial word writes | Byte-level control |
| Burst Transfer | 16-word sequential | High-speed operation |
| Data Patterns | Known bit patterns | Data integrity |
| Boundary | Last address access | Edge cases |

## Debugging

If tests fail, check the VCD waveform:
```bash
gtkwave tb_wb_bram.vcd
```

**Signals to monitor:**
- `wb_cyc_i`, `wb_stb_i`, `wb_ack_o` - Wishbone handshake
- `wb_adr_i` - Address being accessed
- `wb_dat_i`, `wb_dat_o` - Write/read data
- `wb_sel_i` - Byte enable mask
- `dut.mem[0]` - Memory array (for specific address inspection)

## Adding New Tests

To add a new testbench:
1. Create `tb_<feature>.v` in this directory
2. Follow the existing testbench structure
3. Use the `wb_write` and `wb_read` tasks for operations
4. Report results with `$display` statements
5. Run `run_all_sims.py` to include it automatically

## Dependencies

- **Icarus Verilog** (`iverilog`, `vvp`) - Simulation
- **GTKWave** (optional) - Waveform viewing
- **Python 3.7+** - Running automation scripts
- **papilio_dev_tools** - Simulation infrastructure

## Notes

- BRAM is initialized to zero for predictable simulation behavior
- Single-cycle ACK ensures maximum throughput
- Byte enables allow partial word updates without read-modify-write
- Address is word-aligned (provided by Wishbone bridge)
