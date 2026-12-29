// Hardware test for papilio_wishbone_bram on the Papilio RetroCade.
// FPGA: reference design in papilio_wishbone_bus/tests/hw/fpga (wb_bram ADDR_WIDTH 10, extended tier 0x2000).
// SPI pins: GPIO 1 (CLK), 2 (MOSI), 3 (CS), 4 (MISO). Never use GPIO 10-13.
#include <Arduino.h>
#include <SPI.h>
#include <WishboneSPI.h>
#include <PapilioWbBram.h>

#define SPI_CLK   1
#define SPI_MOSI  2
#define SPI_CS    3
#define SPI_MISO  4

SPIClass fpgaSPI;
PapilioWbBram bram(0x2000, 1024);   // ADDR_WIDTH 10: 1 KB of byte-addressable storage

static uint32_t gPass = 0, gFail = 0;

static void check(const char* what, uint32_t got, uint32_t want) {
  if (got == want) {
    gPass++;
  } else {
    gFail++;
    Serial.printf("[FAIL] %s: got 0x%08lX want 0x%08lX\n", what, (unsigned long)got, (unsigned long)want);
  }
}

static void runOnce() {
  gPass = gFail = 0;
  char name[48];

  // 8-bit access at consecutive offsets (all four byte lanes)
  for (uint16_t i = 0; i < 16; i++) bram.write8(i, 0x10 + i);
  for (uint16_t i = 0; i < 16; i++) {
    snprintf(name, sizeof(name), "write8/read8 offset %u", i);
    check(name, bram.read8(i), 0x10 + i);
  }
  // 16- and 32-bit access
  bram.write16(0x100, 0xBEEF);
  check("write16/read16", bram.read16(0x100), 0xBEEF);
  bram.write32(0x104, 0xDEADBEEF);
  check("write32/read32", bram.read32(0x104), 0xDEADBEEF);
  check("write32 byte 0", bram.read8(0x104), 0xEF);
  check("write32 byte 3", bram.read8(0x107), 0xDE);
  // Fill and block transfer
  bram.fill(0x200, 64, 0x5A);
  check("fill first", bram.read8(0x200), 0x5A);
  check("fill last", bram.read8(0x23F), 0x5A);
  check("fill beyond", bram.read8(0x240) == 0x5A ? 1 : 0, 0);
  uint8_t out[32], in[32];
  for (int i = 0; i < 32; i++) out[i] = (uint8_t)(i * 7 + 1);
  bram.writeBlock(0x300, out, sizeof(out));
  bram.readBlock(0x300, in, sizeof(in));
  uint32_t bad = 0;
  for (int i = 0; i < 32; i++) if (in[i] != out[i]) bad++;
  check("block mismatches", bad, 0);
  // Last byte of the 1 KB window
  bram.write8(1023, 0xC3);
  check("last byte", bram.read8(1023), 0xC3);
  // Address-unique pattern: catches aliased or stuck address lines
  for (uint16_t a = 0; a < 1024; a += 128) bram.write8(a, (uint8_t)(a >> 7) ^ 0x55);
  for (uint16_t a = 0; a < 1024; a += 128) {
    snprintf(name, sizeof(name), "address line test 0x%03X", a);
    check(name, bram.read8(a), (uint8_t)(a >> 7) ^ 0x55);
  }

  Serial.printf("papilio_wishbone_bram hw: passed=%lu failed=%lu\n", (unsigned long)gPass, (unsigned long)gFail);
  Serial.println(gFail == 0 ? "RESULT: PASS" : "RESULT: FAIL");
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("\n=== papilio_wishbone_bram hardware test ===");
  fpgaSPI.begin(SPI_CLK, SPI_MISO, SPI_MOSI, SPI_CS);
  wishboneInit(&fpgaSPI, SPI_CS);
  bram.begin();
  runOnce();
}

void loop() {
  delay(5000);
  runOnce();
}
