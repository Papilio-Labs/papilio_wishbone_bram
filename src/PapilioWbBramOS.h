#ifndef PAPILIO_WB_BRAM_OS_H
#define PAPILIO_WB_BRAM_OS_H

#ifdef ENABLE_PAPILIO_OS

#include <PapilioOS.h>
#include "PapilioWbBram.h"

/**
 * @brief OS plugin for PapilioWbBram library
 * 
 * Provides CLI commands for interacting with Wishbone BRAM.
 * Auto-registers with Papilio OS when ENABLE_PAPILIO_OS is defined.
 * 
 * Commands:
 * - wb_bram info                     - Show BRAM configuration
 * - wb_bram read <addr> [width]      - Read from address
 * - wb_bram write <addr> <val> [width] - Write to address
 * - wb_bram dump <start> [end]       - Hex dump memory range
 * - wb_bram fill <start> <end> <val> - Fill memory range
 * - wb_bram tutorial                 - Interactive tutorial
 * - wb_bram help                     - Show command help
 */
class PapilioWbBramOS {
public:
    /**
     * @brief Construct and auto-register the plugin
     * @param bram Pointer to PapilioWbBram instance
     */
    PapilioWbBramOS(PapilioWbBram* bram);

    /**
     * @brief Set the BRAM instance
     * @param bram Pointer to PapilioWbBram instance
     */
    void setBram(PapilioWbBram* bram);

private:
    PapilioWbBram* _bram;
    
    void registerCommands();
    
    // Command handlers
    static void handleHelp(int argc, char** argv);
    static void handleInfo(int argc, char** argv);
    static void handleRead(int argc, char** argv);
    static void handleWrite(int argc, char** argv);
    static void handleDump(int argc, char** argv);
    static void handleFill(int argc, char** argv);
    static void handleTutorial(int argc, char** argv);
    
    // Tutorial implementation
    static void runTutorial();
    static bool tutorialStep(int stepNum, const char* description, const char* command);
    
    // Helper functions
    static void printHexDump(uint16_t startAddr, uint16_t length);
    
    static PapilioWbBramOS* _instance;
};

#endif // ENABLE_PAPILIO_OS

#endif // PAPILIO_WB_BRAM_OS_H
