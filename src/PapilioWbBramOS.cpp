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
    static const PapilioArgSpec readArgs[] = {
        {"addr", PAPILIO_ARG_INT, true, "Byte offset"},
        {"width", PAPILIO_ARG_INT, false, "8, 16 or 32 (default 8)"},
    };
    static const PapilioArgSpec writeArgs[] = {
        {"addr", PAPILIO_ARG_INT, true, "Byte offset"},
        {"value", PAPILIO_ARG_INT, true, "Value to write"},
        {"width", PAPILIO_ARG_INT, false, "8, 16 or 32 (default 8)"},
    };
    static const PapilioArgSpec dumpArgs[] = {
        {"start", PAPILIO_ARG_INT, true, "Start byte offset"},
        {"length", PAPILIO_ARG_INT, false, "Number of bytes"},
    };
    static const PapilioArgSpec fillArgs[] = {
        {"start", PAPILIO_ARG_INT, true, "First byte offset"},
        {"end", PAPILIO_ARG_INT, true, "Last byte offset"},
        {"value", PAPILIO_ARG_INT, true, "Fill value 0-255"},
    };
    PapilioOS.registerCommand("wb_bram", "help", handleHelp,
                              "Show all available commands", nullptr, 0, true);
    PapilioOS.registerCommand("wb_bram", "info", handleInfo,
                              "Show BRAM configuration", nullptr, 0, true);
    PapilioOS.registerCommand("wb_bram", "read", handleRead,
                              "Read from address: wb_bram read <addr> [8|16|32]", readArgs, 2, true);
    PapilioOS.registerCommand("wb_bram", "write", handleWrite,
                              "Write to address: wb_bram write <addr> <value> [8|16|32]", writeArgs, 3, false);
    PapilioOS.registerCommand("wb_bram", "dump", handleDump,
                              "Hex dump: wb_bram dump <start> [length]", dumpArgs, 2, true);
    PapilioOS.registerCommand("wb_bram", "fill", handleFill,
                              "Fill range: wb_bram fill <start> <end> <value>", fillArgs, 3, false);
    PapilioOS.registerCommand("wb_bram", "tutorial", handleTutorial,
                              "Interactive step-by-step tutorial");
    // Interactive tutorial: for people only, never listed or run in machine mode (papilio_os 0.4.0)
    PapilioOS.setHidden("wb_bram", "tutorial");
}

void PapilioWbBramOS::handleHelp(int argc, char** argv) {
    PapilioOS.out().println("\nPapilio WB BRAM Commands:");
    PapilioOS.out().println("  wb_bram info                      - Show BRAM configuration");
    PapilioOS.out().println("  wb_bram read <addr> [width]       - Read from address");
    PapilioOS.out().println("  wb_bram write <addr> <val> [width]- Write to address");
    PapilioOS.out().println("  wb_bram dump <start> [length]     - Hex dump memory");
    PapilioOS.out().println("  wb_bram fill <start> <end> <val>  - Fill range with value");
    PapilioOS.out().println("  wb_bram tutorial                  - Interactive tutorial");
    PapilioOS.out().println("\nAddress/value format: decimal (256) or hex (0x100)");
    PapilioOS.out().println("Width options: 8, 16, or 32 (default: 8)");
}

void PapilioWbBramOS::handleInfo(int argc, char** argv) {
    if (!_instance || !_instance->_bram) {
        PapilioOS.out().println("Error: BRAM not initialized");
        return;
    }
    
    PapilioOS.out().println("\nWB BRAM Device Info:");
    PapilioOS.out().printf("  Base Address: 0x%04X\n", _instance->_bram->getBaseAddress());
    PapilioOS.out().printf("  Size:         %d bytes\n", _instance->_bram->getSize());
    PapilioOS.out().printf("  Address Range: 0x%04X - 0x%04X\n", 
                  _instance->_bram->getBaseAddress(),
                  _instance->_bram->getBaseAddress() + _instance->_bram->getSize() - 1);
    PapilioOS.out().println("  Access:       8/16/32-bit read/write");
}

void PapilioWbBramOS::handleRead(int argc, char** argv) {
    if (!_instance || !_instance->_bram) {
        PapilioOS.out().println("Error: BRAM not initialized");
        return;
    }
    
    if (argc < 2) {
        PapilioOS.out().println("Usage: wb_bram read <offset> [8|16|32]");
        PapilioOS.out().println("  offset: Address offset from BRAM base");
        PapilioOS.out().println("  width:  8, 16, or 32 bits (default: 8)");
        return;
    }
    
    long offset = strtol(argv[1], NULL, 0);
    uint16_t size = _instance->_bram->getSize();
    
    if (offset < 0 || offset >= size) {
        PapilioOS.out().printf("Error: Offset must be 0 to %d\n", size - 1);
        return;
    }
    
    int width = 8;
    if (argc >= 3) {
        width = atoi(argv[2]);
        if (width != 8 && width != 16 && width != 32) {
            PapilioOS.out().println("Error: Width must be 8, 16, or 32");
            return;
        }
    }
    
    uint16_t addr = _instance->_bram->getBaseAddress() + (uint16_t)offset;
    
    switch (width) {
        case 8: {
            uint8_t val = _instance->_bram->read8((uint16_t)offset);
            PapilioOS.out().printf("[0x%04X] = 0x%02X (%d)\n", addr, val, val);
            break;
        }
        case 16: {
            uint16_t val = _instance->_bram->read16((uint16_t)offset);
            PapilioOS.out().printf("[0x%04X] = 0x%04X (%d)\n", addr, val, val);
            break;
        }
        case 32: {
            uint32_t val = _instance->_bram->read32((uint16_t)offset);
            PapilioOS.out().printf("[0x%04X] = 0x%08X (%u)\n", addr, val, val);
            break;
        }
    }
}

void PapilioWbBramOS::handleWrite(int argc, char** argv) {
    if (!_instance || !_instance->_bram) {
        PapilioOS.out().println("Error: BRAM not initialized");
        return;
    }
    
    if (argc < 3) {
        PapilioOS.out().println("Usage: wb_bram write <offset> <value> [8|16|32]");
        PapilioOS.out().println("  offset: Address offset from BRAM base");
        PapilioOS.out().println("  value:  Value to write");
        PapilioOS.out().println("  width:  8, 16, or 32 bits (default: 8)");
        return;
    }
    
    long offset = strtol(argv[1], NULL, 0);
    uint16_t size = _instance->_bram->getSize();
    
    if (offset < 0 || offset >= size) {
        PapilioOS.out().printf("Error: Offset must be 0 to %d\n", size - 1);
        return;
    }
    
    unsigned long value = strtoul(argv[2], NULL, 0);
    
    int width = 8;
    if (argc >= 4) {
        width = atoi(argv[3]);
        if (width != 8 && width != 16 && width != 32) {
            PapilioOS.out().println("Error: Width must be 8, 16, or 32");
            return;
        }
    }
    
    uint16_t addr = _instance->_bram->getBaseAddress() + (uint16_t)offset;
    
    switch (width) {
        case 8:
            _instance->_bram->write8((uint16_t)offset, (uint8_t)value);
            PapilioOS.out().printf("Wrote 0x%02X to [0x%04X]\n", (uint8_t)value, addr);
            break;
        case 16:
            _instance->_bram->write16((uint16_t)offset, (uint16_t)value);
            PapilioOS.out().printf("Wrote 0x%04X to [0x%04X]\n", (uint16_t)value, addr);
            break;
        case 32:
            _instance->_bram->write32((uint16_t)offset, (uint32_t)value);
            PapilioOS.out().printf("Wrote 0x%08X to [0x%04X]\n", (uint32_t)value, addr);
            break;
    }
}

void PapilioWbBramOS::handleDump(int argc, char** argv) {
    if (!_instance || !_instance->_bram) {
        PapilioOS.out().println("Error: BRAM not initialized");
        return;
    }
    
    if (argc < 2) {
        PapilioOS.out().println("Usage: wb_bram dump <start> [length]");
        PapilioOS.out().println("  start:  Starting offset (default: 0)");
        PapilioOS.out().println("  length: Bytes to dump (default: 256, max: 512)");
        return;
    }
    
    long start = strtol(argv[1], NULL, 0);
    uint16_t size = _instance->_bram->getSize();
    
    if (start < 0 || start >= size) {
        PapilioOS.out().printf("Error: Start must be 0 to %d\n", size - 1);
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
        PapilioOS.out().println("Error: BRAM not initialized");
        return;
    }
    
    if (argc < 4) {
        PapilioOS.out().println("Usage: wb_bram fill <start> <end> <value>");
        PapilioOS.out().println("  start: Starting offset");
        PapilioOS.out().println("  end:   Ending offset (inclusive)");
        PapilioOS.out().println("  value: Byte value to fill with");
        return;
    }
    
    long start = strtol(argv[1], NULL, 0);
    long end = strtol(argv[2], NULL, 0);
    long value = strtol(argv[3], NULL, 0);
    uint16_t size = _instance->_bram->getSize();
    
    if (start < 0 || start >= size) {
        PapilioOS.out().printf("Error: Start must be 0 to %d\n", size - 1);
        return;
    }
    
    if (end < start || end >= size) {
        PapilioOS.out().printf("Error: End must be %ld to %d\n", start, size - 1);
        return;
    }
    
    if (value < 0 || value > 255) {
        PapilioOS.out().println("Error: Value must be 0-255");
        return;
    }
    
    uint16_t length = (uint16_t)(end - start + 1);
    _instance->_bram->fill((uint16_t)start, length, (uint8_t)value);
    
    PapilioOS.out().printf("Filled %d bytes (0x%04X - 0x%04X) with 0x%02X\n",
                  length,
                  _instance->_bram->getBaseAddress() + (uint16_t)start,
                  _instance->_bram->getBaseAddress() + (uint16_t)end,
                  (uint8_t)value);
}

void PapilioWbBramOS::handleTutorial(int argc, char** argv) {
    // Non-blocking: Papilio OS runs one step per Enter and keeps loop() going
    static const PapilioTutorialStep steps[] = {
        {"View BRAM configuration and size", "wb_bram info"},
        {"Write a byte (0x42) to offset 0", "wb_bram write 0 0x42"},
        {"Read back the value from offset 0", "wb_bram read 0"},
        {"Write a 32-bit value (0xDEADBEEF) to offset 4", "wb_bram write 4 0xDEADBEEF 32"},
        {"Hex dump the first 32 bytes of memory", "wb_bram dump 0 32"},
        {"Fill bytes 16-31 with value 0xAA", "wb_bram fill 16 31 0xAA"},
        {"Dump again to see the filled range", "wb_bram dump 0 32"}
    };
    PapilioOS.startTutorial("BRAM tutorial", steps, sizeof(steps) / sizeof(steps[0]),
                            "Run 'wb_bram help' for the full command list.");
}

void PapilioWbBramOS::printHexDump(uint16_t startOffset, uint16_t length) {
    if (!_instance || !_instance->_bram) return;
    
    uint16_t baseAddr = _instance->_bram->getBaseAddress();
    
    PapilioOS.out().println();
    PapilioOS.out().println("Address   00 01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F  ASCII");
    PapilioOS.out().println("--------  -----------------------------------------------  ----------------");
    
    for (uint16_t i = 0; i < length; i += 16) {
        uint16_t lineOffset = startOffset + i;
        PapilioOS.out().printf("%04X:%04X ", baseAddr, lineOffset);
        
        // Hex bytes
        char ascii[17];
        ascii[16] = '\0';
        
        for (int j = 0; j < 16; j++) {
            if (i + j < length) {
                uint8_t val = _instance->_bram->read8(lineOffset + j);
                PapilioOS.out().printf("%02X ", val);
                ascii[j] = (val >= 32 && val < 127) ? (char)val : '.';
            } else {
                PapilioOS.out().print("   ");
                ascii[j] = ' ';
            }
        }
        
        PapilioOS.out().printf(" %s\n", ascii);
    }
}

#endif // ENABLE_PAPILIO_OS
