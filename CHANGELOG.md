# Changelog - Papilio WB BRAM

All notable changes to the Papilio Wishbone BRAM library will be documented in this file.

## [0.3.1] - 2026-12-29

### Changed
- The Papilio OS `tutorial` command is hidden from machine mode; requires papilio_os >=0.4.0

## [0.3.0] - 2026-01-16

### Fixed
- **Multi-Width Access**: Fixed 16/32-bit read/write operations
  - BRAM hardware only supports 8-bit atomic operations
  - Implemented byte-by-byte decomposition for 16/32-bit access
  - `write16()` now performs two sequential 8-bit writes
  - `write32()` now performs four sequential 8-bit writes
  - `read16()` combines two 8-bit reads into uint16_t
  - `read32()` combines four 8-bit reads into uint32_t
  - Little-endian byte order maintained
- **Boundary Checks**: Corrected off-by-one errors
  - 16-bit: `offset + 2 > size` (was `offset + 1 >= size`)
  - 32-bit: `offset + 4 > size` (was `offset + 3 >= size`)

### Changed
- **OS Plugin Tutorial**: Added ANSI colors for better readability
  - Cyan title
  - Yellow step numbers
  - Green completion message

### Documentation
- Updated inline comments explaining byte-by-byte approach
- Clarified BRAM hardware limitations in code

## [0.2.0]

### Added
- OS plugin for CLI commands
- Tutorial command with interactive guide
- Read/write/dump/fill commands

## [0.1.0] - Initial Release

### Added
- Basic BRAM access via Wishbone bus
- 4KB memory block at configurable base address
- Read/write methods for programmatic API
- Verilog gateware module
