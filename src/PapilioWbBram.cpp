#include "PapilioWbBram.h"

PapilioWbBram::PapilioWbBram(uint16_t baseAddress, uint16_t size)
    : _baseAddress(baseAddress), _size(size) {
    // Constructor - initialization happens in begin()
}

bool PapilioWbBram::begin() {
    // No special initialization needed for BRAM
    return true;
}

uint8_t PapilioWbBram::read8(uint16_t offset) {
    if (offset >= _size) return 0;
    return wishboneRead8(_baseAddress + offset);
}

void PapilioWbBram::write8(uint16_t offset, uint8_t value) {
    if (offset >= _size) return;
    wishboneWrite8(_baseAddress + offset, value);
}

uint16_t PapilioWbBram::read16(uint16_t offset) {
    if (offset + 2 > _size) return 0;
    // BRAM only supports 8-bit access, do byte-by-byte read
    uint8_t low = wishboneRead8(_baseAddress + offset);
    uint8_t high = wishboneRead8(_baseAddress + offset + 1);
    return ((uint16_t)high << 8) | low;
}

void PapilioWbBram::write16(uint16_t offset, uint16_t value) {
    if (offset + 2 > _size) return;
    // BRAM only supports 8-bit access, do byte-by-byte write
    wishboneWrite8(_baseAddress + offset, (uint8_t)(value & 0xFF));
    wishboneWrite8(_baseAddress + offset + 1, (uint8_t)((value >> 8) & 0xFF));
}

uint32_t PapilioWbBram::read32(uint16_t offset) {
    if (offset + 4 > _size) return 0;
    // BRAM only supports 8-bit access, do byte-by-byte read
    uint8_t b0 = wishboneRead8(_baseAddress + offset);
    uint8_t b1 = wishboneRead8(_baseAddress + offset + 1);
    uint8_t b2 = wishboneRead8(_baseAddress + offset + 2);
    uint8_t b3 = wishboneRead8(_baseAddress + offset + 3);
    return ((uint32_t)b3 << 24) | ((uint32_t)b2 << 16) | ((uint32_t)b1 << 8) | b0;
}

void PapilioWbBram::write32(uint16_t offset, uint32_t value) {
    if (offset + 4 > _size) return;
    // BRAM only supports 8-bit access, do byte-by-byte write
    wishboneWrite8(_baseAddress + offset, (uint8_t)(value & 0xFF));
    wishboneWrite8(_baseAddress + offset + 1, (uint8_t)((value >> 8) & 0xFF));
    wishboneWrite8(_baseAddress + offset + 2, (uint8_t)((value >> 16) & 0xFF));
    wishboneWrite8(_baseAddress + offset + 3, (uint8_t)((value >> 24) & 0xFF));
}

void PapilioWbBram::fill(uint16_t offset, uint16_t length, uint8_t value) {
    uint16_t end = offset + length;
    if (end > _size) end = _size;
    
    for (uint16_t i = offset; i < end; i++) {
        write8(i, value);
    }
}

void PapilioWbBram::readBlock(uint16_t offset, uint8_t* buffer, uint16_t length) {
    for (uint16_t i = 0; i < length && (offset + i) < _size; i++) {
        buffer[i] = read8(offset + i);
    }
}

void PapilioWbBram::writeBlock(uint16_t offset, const uint8_t* buffer, uint16_t length) {
    for (uint16_t i = 0; i < length && (offset + i) < _size; i++) {
        write8(offset + i, buffer[i]);
    }
}
