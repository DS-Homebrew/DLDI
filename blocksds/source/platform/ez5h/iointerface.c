// SPDX-License-Identifier: CC0-1.0
//
// SPDX-FileContributor: Antonio Niño Díaz, 2023

#include <stdbool.h>
#include <stdint.h>

#include "ez5h.h"

#define BYTES_PER_READ 512

// Initialize the driver. Returns true on success.
bool DLDI_Startup(void) {
    return EZ5H_SDInitialize();
}

// Returns true if a card is present and initialized.
bool DLDI_IsInserted(void) {
    return true;
}

// Clear error flags from the card. Returns true on success.
bool DLDI_ClearStatus(void) {
    return true;
}

// Reads 512 byte sectors into a buffer that may be unaligned. Returns true on
// success.
bool DLDI_ReadSectors(uint32_t sector, uint32_t num_sectors, void* buffer) {
    for (int i = 0; i < num_sectors; i++) {
        bool result = EZ5H_SDReadSector(sector, buffer);
        if (!result) return false;
        sector++;
        buffer = (u8*)buffer + 0x200;
    }
    return true;
}

// Writes 512 byte sectors from a buffer that may be unaligned. Returns true on
// success.
bool DLDI_WriteSectors(uint32_t sector, uint32_t num_sectors, const void* buffer) {
    for (int i = 0; i < num_sectors; i++) {
        bool result = EZ5H_SDWriteSector(sector, buffer);
        if (!result) return false;
        sector++;
        buffer = (u8*)buffer + 0x200;
    }
    return true;
}

// Shutdowns the card. This may never be called.
bool DLDI_Shutdown(void) {
    return true;
}
