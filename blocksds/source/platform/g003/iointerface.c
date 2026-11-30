// SPDX-License-Identifier: CC0-1.0
//
// SPDX-FileContributor: Antonio Niño Díaz, 2023
// SPDX-FileContributor: lifehackerhansol, 2023

#include <stdbool.h>
#include <stdint.h>

#include <common/libtwl_ext.h>

#include "g003.h"

#define BYTES_PER_READ 512

// Initialize the driver. Returns true on success.
bool DLDI_Startup(void) {
    // Confirm card is actually responding and is actually a GMP-Z003
    return (cardExt_RomReadData4Byte(G003_CMD_CARD_INFO, G003_CTRL_READ_4B) & 7) == 4;
}

// Returns true if a card is present and initialized.
bool DLDI_IsInserted(void) {
    // Confirm card is actually responding and is actually a GMP-Z003
    return (cardExt_RomReadData4Byte(G003_CMD_CARD_INFO, G003_CTRL_READ_4B) & 7) == 4;
}

// Reads 512 byte sectors into a buffer that may be unaligned. Returns true on
// success.
bool DLDI_ReadSectors(uint32_t sector, uint32_t num_sectors, void* buffer) {
    for (int i = 0; i < num_sectors; i++) {
        G003_SDReadSector((sector + i) << 1, buffer);
        buffer = (u8*)buffer + 0x200;
    }
    return true;
}

// Writes 512 byte sectors from a buffer that may be unaligned. Returns true on
// success.
bool DLDI_WriteSectors(uint32_t sector, uint32_t num_sectors, const void* buffer) {
    for (int i = 0; i < num_sectors; i++) {
        G003_SDWriteSector((sector + i) << 1, buffer);
        buffer = (u8*)buffer + 0x200;
    }
    return true;
}

// Clear error flags from the card. Returns true on success.
bool DLDI_ClearStatus(void) {
    return true;
}

// Shutdowns the card. This may never be called.
bool DLDI_Shutdown(void) {
    return true;
}
