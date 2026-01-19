#include "PapilioWbBramOS.h"

#ifdef ENABLE_PAPILIO_OS

#include <stdlib.h>

PapilioWbBramOS* PapilioWbBramOS::_instance = nullptr;

PapilioWbBramOS::PapilioWbBramOS(PapilioWbBram* bram) : _bram(bram) {
    _instance = this;
    registerCommands();
}

void PapilioWbBramOS::setBram(PapilioWbBram* bram) {
    _bram = bram;
}

void PapilioWbBramOS::registerCommands() {
    PapilioOS.registerCommand("wb_bram", "help", handleHelp, 
                              "Show all available commands");
    PapilioOS.registerCommand("wb_bram", "info", handleInfo, 
                              "Show BRAM configuration");
    PapilioOS.registerCommand("wb_bram", "read", handleRead, 
                              "Read from address: wb_bram read <addr> [8|16|32]");
    PapilioOS.registerCommand("wb_bram", "write", handleWrite, 
                              "Write to address: wb_bram write <addr> <value> [8|16|32]");
    PapilioOS.registerCommand("wb_bram", "dump", handleDump, 
                              "Hex dump: wb_bram dump <start> [length]");
    PapilioOS.registerCommand("wb_bram", "fill", handleFill, 
                              "Fill range: wb_bram fill <start> <end> <value>");
    PapilioOS.registerCommand("wb_bram", "tutorial", handleTutorial, 
                              "Interactive step-by-step tutorial");
}

void PapilioWbBramOS::handleHelp(int argc, char** argv) {
    Serial.println("\nPapilio WB BRAM Commands:");
    Serial.println("  wb_bram info                      - Show BRAM configuration");
    Serial.println("  wb_bram read <addr> [width]       - Read from address");
    Serial.println("  wb_bram write <addr> <val> [width]- Write to address");
    Serial.println("  wb_bram dump <start> [length]     - Hex dump memory");
    Serial.println("  wb_bram fill <start> <end> <val>  - Fill range with value");
    Serial.println("  wb_bram tutorial                  - Interactive tutorial");
    Serial.println("\nAddress/value format: decimal (256) or hex (0x100)");
    Serial.println("Width options: 8, 16, or 32 (default: 8)");
}

void PapilioWbBramOS::handleInfo(int argc, char** argv) {
    if (!_instance || !_instance->_bram) {
        Serial.println("Error: BRAM not initialized");
        return;
    }
    
    Serial.println("\nWB BRAM Device Info:");
    Serial.printf("  Base Address: 0x%04X\n", _instance->_bram->getBaseAddress());
    Serial.printf("  Size:         %d bytes\n", _instance->_bram->getSize());
    Serial.printf("  Address Range: 0x%04X - 0x%04X\n", 
                  _instance->_bram->getBaseAddress(),
                  _instance->_bram->getBaseAddress() + _instance->_bram->getSize() - 1);
    Serial.println("  Access:       8/16/32-bit read/write");
}

void PapilioWbBramOS::handleRead(int argc, char** argv) {
    if (!_instance || !_instance->_bram) {
        Serial.println("Error: BRAM not initialized");
        return;
    }
    
    if (argc < 2) {
        Serial.println("Usage: wb_bram read <offset> [8|16|32]");
        Serial.println("  offset: Address offset from BRAM base");
        Serial.println("  width:  8, 16, or 32 bits (default: 8)");
        return;
    }
    
    long offset = strtol(argv[1], NULL, 0);
    uint16_t size = _instance->_bram->getSize();
    
    if (offset < 0 || offset >= size) {
        Serial.printf("Error: Offset must be 0 to %d\n", size - 1);
        return;
    }
    
    int width = 8;
    if (argc >= 3) {
        width = atoi(argv[2]);
        if (width != 8 && width != 16 && width != 32) {
            Serial.println("Error: Width must be 8, 16, or 32");
            return;
        }
    }
    
    uint16_t addr = _instance->_bram->getBaseAddress() + (uint16_t)offset;
    
    switch (width) {
        case 8: {
            uint8_t val = _instance->_bram->read8((uint16_t)offset);
            Serial.printf("[0x%04X] = 0x%02X (%d)\n", addr, val, val);
            break;
        }
        case 16: {
            uint16_t val = _instance->_bram->read16((uint16_t)offset);
            Serial.printf("[0x%04X] = 0x%04X (%d)\n", addr, val, val);
            break;
        }
        case 32: {
            uint32_t val = _instance->_bram->read32((uint16_t)offset);
            Serial.printf("[0x%04X] = 0x%08X (%u)\n", addr, val, val);
            break;
        }
    }
}

void PapilioWbBramOS::handleWrite(int argc, char** argv) {
    if (!_instance || !_instance->_bram) {
        Serial.println("Error: BRAM not initialized");
        return;
    }
    
    if (argc < 3) {
        Serial.println("Usage: wb_bram write <offset> <value> [8|16|32]");
        Serial.println("  offset: Address offset from BRAM base");
        Serial.println("  value:  Value to write");
        Serial.println("  width:  8, 16, or 32 bits (default: 8)");
        return;
    }
    
    long offset = strtol(argv[1], NULL, 0);
    uint16_t size = _instance->_bram->getSize();
    
    if (offset < 0 || offset >= size) {
        Serial.printf("Error: Offset must be 0 to %d\n", size - 1);
        return;
    }
    
    unsigned long value = strtoul(argv[2], NULL, 0);
    
    int width = 8;
    if (argc >= 4) {
        width = atoi(argv[3]);
        if (width != 8 && width != 16 && width != 32) {
            Serial.println("Error: Width must be 8, 16, or 32");
            return;
        }
    }
    
    uint16_t addr = _instance->_bram->getBaseAddress() + (uint16_t)offset;
    
    switch (width) {
        case 8:
            _instance->_bram->write8((uint16_t)offset, (uint8_t)value);
            Serial.printf("Wrote 0x%02X to [0x%04X]\n", (uint8_t)value, addr);
            break;
        case 16:
            _instance->_bram->write16((uint16_t)offset, (uint16_t)value);
            Serial.printf("Wrote 0x%04X to [0x%04X]\n", (uint16_t)value, addr);
            break;
        case 32:
            _instance->_bram->write32((uint16_t)offset, (uint32_t)value);
            Serial.printf("Wrote 0x%08X to [0x%04X]\n", (uint32_t)value, addr);
            break;
    }
}

void PapilioWbBramOS::handleDump(int argc, char** argv) {
    if (!_instance || !_instance->_bram) {
        Serial.println("Error: BRAM not initialized");
        return;
    }
    
    if (argc < 2) {
        Serial.println("Usage: wb_bram dump <start> [length]");
        Serial.println("  start:  Starting offset (default: 0)");
        Serial.println("  length: Bytes to dump (default: 256, max: 512)");
        return;
    }
    
    long start = strtol(argv[1], NULL, 0);
    uint16_t size = _instance->_bram->getSize();
    
    if (start < 0 || start >= size) {
        Serial.printf("Error: Start must be 0 to %d\n", size - 1);
        return;
    }
    
    uint16_t length = 256;
    if (argc >= 3) {
        length = (uint16_t)strtol(argv[2], NULL, 0);
        if (length > 512) length = 512;
    }
    
    // Clamp to BRAM size
    if (start + length > size) {
        length = size - start;
    }
    
    printHexDump((uint16_t)start, length);
}

void PapilioWbBramOS::handleFill(int argc, char** argv) {
    if (!_instance || !_instance->_bram) {
        Serial.println("Error: BRAM not initialized");
        return;
    }
    
    if (argc < 4) {
        Serial.println("Usage: wb_bram fill <start> <end> <value>");
        Serial.println("  start: Starting offset");
        Serial.println("  end:   Ending offset (inclusive)");
        Serial.println("  value: Byte value to fill with");
        return;
    }
    
    long start = strtol(argv[1], NULL, 0);
    long end = strtol(argv[2], NULL, 0);
    long value = strtol(argv[3], NULL, 0);
    uint16_t size = _instance->_bram->getSize();
    
    if (start < 0 || start >= size) {
        Serial.printf("Error: Start must be 0 to %d\n", size - 1);
        return;
    }
    
    if (end < start || end >= size) {
        Serial.printf("Error: End must be %ld to %d\n", start, size - 1);
        return;
    }
    
    if (value < 0 || value > 255) {
        Serial.println("Error: Value must be 0-255");
        return;
    }
    
    uint16_t length = (uint16_t)(end - start + 1);
    _instance->_bram->fill((uint16_t)start, length, (uint8_t)value);
    
    Serial.printf("Filled %d bytes (0x%04X - 0x%04X) with 0x%02X\n",
                  length,
                  _instance->_bram->getBaseAddress() + (uint16_t)start,
                  _instance->_bram->getBaseAddress() + (uint16_t)end,
                  (uint8_t)value);
}

void PapilioWbBramOS::handleTutorial(int argc, char** argv) {
    runTutorial();
}

void PapilioWbBramOS::printHexDump(uint16_t startOffset, uint16_t length) {
    if (!_instance || !_instance->_bram) return;
    
    uint16_t baseAddr = _instance->_bram->getBaseAddress();
    
    Serial.println();
    Serial.println("Address   00 01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F  ASCII");
    Serial.println("--------  -----------------------------------------------  ----------------");
    
    for (uint16_t i = 0; i < length; i += 16) {
        uint16_t lineOffset = startOffset + i;
        Serial.printf("%04X:%04X ", baseAddr, lineOffset);
        
        // Hex bytes
        char ascii[17];
        ascii[16] = '\0';
        
        for (int j = 0; j < 16; j++) {
            if (i + j < length) {
                uint8_t val = _instance->_bram->read8(lineOffset + j);
                Serial.printf("%02X ", val);
                ascii[j] = (val >= 32 && val < 127) ? (char)val : '.';
            } else {
                Serial.print("   ");
                ascii[j] = ' ';
            }
        }
        
        Serial.printf(" %s\n", ascii);
    }
}

void PapilioWbBramOS::runTutorial() {
    Serial.println("\n\033[1;36m========================================");
    Serial.println("   WB BRAM Interactive Tutorial");
    Serial.println("========================================\033[0m\n");
    
    Serial.println("This tutorial will guide you through BRAM operations.");
    Serial.println("Type 'exit' at any prompt to quit the tutorial.\n");
    
    delay(1000);
    
    if (!_instance || !_instance->_bram) {
        Serial.println("Note: BRAM not initialized. Tutorial will show commands anyway.");
        Serial.println("In your sketch, create the BRAM in setup():\n");
        Serial.println("  PapilioWbBram bram(0x2000, 1024);  // Base addr, size");
        Serial.println("  bram.begin();\n");
        delay(1000);
    }
    
    // Step 1: Check info
    if (!tutorialStep(1, "View BRAM configuration and size",
                      "wb_bram info")) {
        return;
    }
    
    // Step 2: Write a value
    if (!tutorialStep(2, "Write a byte (0x42) to offset 0",
                      "wb_bram write 0 0x42")) {
        return;
    }
    
    // Step 3: Read it back
    if (!tutorialStep(3, "Read back the value from offset 0",
                      "wb_bram read 0")) {
        return;
    }
    
    // Step 4: Write 32-bit value
    if (!tutorialStep(4, "Write a 32-bit value (0xDEADBEEF) to offset 4",
                      "wb_bram write 4 0xDEADBEEF 32")) {
        return;
    }
    
    // Step 5: Dump memory
    if (!tutorialStep(5, "Hex dump the first 32 bytes of memory",
                      "wb_bram dump 0 32")) {
        return;
    }
    
    // Step 6: Fill a range
    if (!tutorialStep(6, "Fill bytes 16-31 with value 0xAA",
                      "wb_bram fill 16 31 0xAA")) {
        return;
    }
    
    // Step 7: Dump again to see fill result
    if (!tutorialStep(7, "Dump again to see the filled range",
                      "wb_bram dump 0 32")) {
        return;
    }
    
    Serial.println("\n\033[1;32m========================================");
    Serial.println("   Tutorial Complete!");
    Serial.println("========================================\033[0m\n");
    
    Serial.println("You've learned how to:");
    Serial.println("  - View BRAM configuration");
    Serial.println("  - Read and write at different widths (8/16/32)");
    Serial.println("  - Hex dump memory ranges");
    Serial.println("  - Fill memory with a pattern");
    Serial.println("\nFor more info, run: wb_bram help");
}

bool PapilioWbBramOS::tutorialStep(int stepNum, const char* description, 
                                    const char* command) {
    Serial.printf("\n\033[1;33mStep %d:\033[0m %s\n", stepNum, description);
    Serial.printf("Try the command: \033[1;36m%s\033[0m\n", command);
    Serial.print("\nPress Enter when ready (or type 'exit' to quit): ");
    
    while (!Serial.available()) {
        delay(10);
    }
    
    String input = Serial.readStringUntil('\n');
    input.trim();
    Serial.println();
    
    if (input.equalsIgnoreCase("exit") || input.equalsIgnoreCase("quit")) {
        Serial.println("Tutorial exited.");
        return false;
    }
    
    Serial.printf("> %s\n", command);
    
    // Parse and execute
    char cmdCopy[128];
    strncpy(cmdCopy, command, sizeof(cmdCopy) - 1);
    cmdCopy[sizeof(cmdCopy) - 1] = '\0';
    
    char* argv[10];
    int argc = 0;
    char* token = strtok(cmdCopy, " ");
    while (token && argc < 10) {
        argv[argc++] = token;
        token = strtok(nullptr, " ");
    }
    
    // Route to handler (skip module name "wb_bram")
    if (argc >= 2) {
        if (strcmp(argv[1], "info") == 0) {
            handleInfo(argc - 1, &argv[1]);
        } else if (strcmp(argv[1], "read") == 0) {
            handleRead(argc - 1, &argv[1]);
        } else if (strcmp(argv[1], "write") == 0) {
            handleWrite(argc - 1, &argv[1]);
        } else if (strcmp(argv[1], "dump") == 0) {
            handleDump(argc - 1, &argv[1]);
        } else if (strcmp(argv[1], "fill") == 0) {
            handleFill(argc - 1, &argv[1]);
        }
    }
    
    delay(1000);
    return true;
}

#endif // ENABLE_PAPILIO_OS
