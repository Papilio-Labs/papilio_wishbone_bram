# Gateware: papilio_wishbone_bram

`wb_bram.v` is the canonical (and only) module: a synchronous block RAM behind a Wishbone slave port.

| Parameter | Default | Meaning |
|-----------|---------|---------|
| `ADDR_WIDTH` | 10 | Word-address bits; the RAM holds 2^ADDR_WIDTH words |
| `DATA_WIDTH` | 32 | Word width (multiple of 8) |

| Port | Dir | Description |
|------|-----|-------------|
| `clk`, `rst` | in | Clock and active-high reset |
| `wb_adr_i[ADDR_WIDTH-1:0]` | in | Word address |
| `wb_dat_i`, `wb_dat_o` | in/out | Write and read data (registered read) |
| `wb_sel_i[DATA_WIDTH/8-1:0]` | in | Byte lane enables for writes |
| `wb_we_i`, `wb_cyc_i`, `wb_stb_i` | in | Classic Wishbone control |
| `wb_ack_o` | out | One-clock acknowledge, one clock after the request |

Addressing: the bus passes the byte address from the ESP32 straight to `wb_adr_i`, and the low `ADDR_WIDTH` bits select the word. With the ESP32 `PapilioWbBram` class every byte therefore lives in its own word (lane 0), so the usable byte window is 2^ADDR_WIDTH bytes (1 KB for `ADDR_WIDTH` 10). Native 32-bit Wishbone masters get the full 4 x 2^ADDR_WIDTH bytes.

Inference: the memory has a single write port and a registered read, so Gowin EDA and Yosys both map it to block RAM (1024 x 32 uses 6 BSRAM on the GW2A-18).

Constraints: none (no external pins).

Simulation: `../tests/sim` (`python run_all_sims.py`).
