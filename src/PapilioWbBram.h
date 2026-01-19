#ifndef PAPILIO_WB_BRAM_H
#define PAPILIO_WB_BRAM_H

#include <Arduino.h>
#include <WishboneSPI.h>

/**
 * @brief Wishbone BRAM (Block RAM) controller
 * 
 * Provides read/write access to a Wishbone-connected block RAM.
 * Supports 8, 16, and 32-bit data access with automatic bounds checking.
 * 
 * This class provides the programmatic API for the library. It is always
 * available and has no dependencies on papilio_os.
 * 
 * When ENABLE_PAPILIO_OS is defined, a CLI interface is also available
 * via the PapilioWbBramOS plugin.
 * 
 * Usage:
 * ```cpp
 * PapilioWbBram bram(0x2000, 1024);  // Base address, size in bytes
 * bram.begin();
 * 
 * bram.write8(0, 0x42);
 * uint8_t val = bram.read8(0);
 * ```
 */
class PapilioWbBram {
public:
    /**
     * @brief Construct BRAM controller
     * 
     * @param baseAddress Wishbone base address
     * @param size Size of BRAM in bytes
     */
    PapilioWbBram(uint16_t baseAddress = 0x2000, uint16_t size = 1024);

    /**
     * @brief Initialize the BRAM controller
     * @return true if successful
     */
    bool begin();

    /**
     * @brief Get base address
     * @return uint16_t Base address
     */
    uint16_t getBaseAddress() const { return _baseAddress; }

    /**
     * @brief Get BRAM size in bytes
     * @return uint16_t Size in bytes
     */
    uint16_t getSize() const { return _size; }

    // 8-bit operations
    uint8_t read8(uint16_t offset);
    void write8(uint16_t offset, uint8_t value);

    // 16-bit operations
    uint16_t read16(uint16_t offset);
    void write16(uint16_t offset, uint16_t value);

    // 32-bit operations
    uint32_t read32(uint16_t offset);
    void write32(uint16_t offset, uint32_t value);

    /**
     * @brief Fill a range of memory with a value
     * 
     * @param offset Starting offset
     * @param length Number of bytes to fill
     * @param value Value to fill with
     */
    void fill(uint16_t offset, uint16_t length, uint8_t value);

    /**
     * @brief Read multiple bytes
     * 
     * @param offset Starting offset
     * @param buffer Destination buffer
     * @param length Number of bytes to read
     */
    void readBlock(uint16_t offset, uint8_t* buffer, uint16_t length);

    /**
     * @brief Write multiple bytes
     * 
     * @param offset Starting offset
     * @param buffer Source buffer
     * @param length Number of bytes to write
     */
    void writeBlock(uint16_t offset, const uint8_t* buffer, uint16_t length);

private:
    uint16_t _baseAddress;
    uint16_t _size;
};

// Conditionally include OS plugin
#ifdef ENABLE_PAPILIO_OS
#include "PapilioWbBramOS.h"
#endif

#endif // PAPILIO_WB_BRAM_H
