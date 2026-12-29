# Hardware test: papilio_wishbone_bram

ESP32 sketch `main_bram_test.cpp` exercises the BRAM at 0x2000 (1 KB): 8/16/32-bit access, fill, block transfer, last byte and an address-line test. It prints `[FAIL]` lines for every mismatch and ends each pass with `RESULT: PASS` or `RESULT: FAIL`; it repeats every 5 s.

## Setup

1. Build the reference FPGA design from `papilio_wishbone_bus/tests/hw/fpga` (`pio run -e fpga_oss`) and load it to the board (SRAM load is enough).
2. Build and upload the sketch from this folder (`pio run -t upload`; `platformio.ini` here points at this checkout and pulls `papilio_wishbone_bus` and `papilio_spi_slave`).
3. Open the serial monitor at 115200 baud.

SPI pins: GPIO 1 (CLK), 2 (MOSI), 3 (CS), 4 (MISO). Do not use GPIO 10-13: GPIO12 couples into the reset line on GPIO13.
