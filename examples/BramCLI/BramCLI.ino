/**
 * @file BramCLI.ino
 * @brief Example demonstrating papilio_wb_bram with OS CLI support
 * 
 * This example shows both programmatic API usage and CLI commands.
 * 
 * Programmatic API:
 *   bram.read8(offset)          - Read 8-bit value
 *   bram.write8(offset, val)    - Write 8-bit value
 *   bram.read16/32(offset)      - Read 16/32-bit values
 *   bram.write16/32(offset, val)- Write 16/32-bit values
 *   bram.fill(start, len, val)  - Fill memory range
 *   bram.readBlock(off, buf, len)  - Read block of bytes
 *   bram.writeBlock(off, buf, len) - Write block of bytes
 * 
 * CLI Commands (type "papilio" to enter CLI mode):
 *   wb_bram info                - Show BRAM configuration
 *   wb_bram read <addr> [width] - Read from address
 *   wb_bram write <addr> <val> [width] - Write to address
 *   wb_bram dump <start> [len]  - Hex dump memory
 *   wb_bram fill <start> <end> <val> - Fill range
 *   wb_bram tutorial            - Interactive tutorial
 *   wb_bram help                - Show all commands
 */

// The plugin code lives in the library, so it must be enabled for the whole build:
// platformio.ini  ->  build_flags = -DENABLE_PAPILIO_OS
#ifndef ENABLE_PAPILIO_OS
#error "Add -DENABLE_PAPILIO_OS to build_flags in platformio.ini to build this CLI example"
#endif
#include <PapilioOS.h>
#include <PapilioWbBram.h>

#include <SPI.h>
#include <WishboneSPI.h>

// Papilio RetroCade SPI pins (GPIO 1-4). Never use GPIO 10-13: GPIO12 couples into the reset line on GPIO13.
#define SPI_CLK   1
#define SPI_MOSI  2
#define SPI_CS    3
#define SPI_MISO  4

SPIClass fpgaSPI;

// BRAM on the extended tier at 0x2000, 1 KB of byte-addressable storage (wb_bram with ADDR_WIDTH 10)
PapilioWbBram bram(0x2000, 1024);


void setup() {
    Serial.begin(115200);
    delay(1000);
    
    Serial.println("\n=== Papilio WB BRAM CLI Example ===\n");
    
    // Initialize Wishbone bus (required for hardware access)
    fpgaSPI.begin(SPI_CLK, SPI_MISO, SPI_MOSI, SPI_CS);
    wishboneInit(&fpgaSPI, SPI_CS);
    
    // Initialize BRAM
    bram.begin();
    
    // Create the plugin here, not as a global: PapilioOS is a global object in another file, and a
    // plugin built before it exists could register its commands into an object that is then reset.
    static PapilioWbBramOS bramOS(&bram);   // registers the wb_bram commands

    // Initialize Papilio OS CLI
    PapilioOS.begin();
    
    // Example programmatic usage:
    Serial.println("Programmatic API Demo:");
    
    // Write some test data
    bram.write8(0, 0x48);   // 'H'
    bram.write8(1, 0x65);   // 'e'
    bram.write8(2, 0x6C);   // 'l'
    bram.write8(3, 0x6C);   // 'l'
    bram.write8(4, 0x6F);   // 'o'
    
    // Write a 32-bit value
    bram.write32(8, 0xDEADBEEF);
    
    // Read back
    Serial.print("  String at 0: ");
    for (int i = 0; i < 5; i++) {
        Serial.print((char)bram.read8(i));
    }
    Serial.println();
    
    Serial.printf("  32-bit at 8: 0x%08X\n", bram.read32(8));
    
    // Fill a range
    bram.fill(16, 8, 0xAA);
    Serial.println("  Filled bytes 16-23 with 0xAA");
    
    Serial.println("\nType 'papilio' to enter CLI mode");
    Serial.println("Then try: wb_bram tutorial\n");
}

void loop() {
    // Handle CLI input
    PapilioOS.handle();
    
    // Your application code here...
    // Use PapilioOS.isInCLIMode() to suppress output during CLI
    
    static unsigned long lastPrint = 0;
    if (!PapilioOS.isInCLIMode() && millis() - lastPrint > 10000) {
        // Example: periodically check BRAM
        // Serial.printf("BRAM[0] = 0x%02X\n", bram.read8(0));
        lastPrint = millis();
    }
}
