// SPDX-License-Identifier: CC0-1.0
//
// SPDX-FileContributor: Antonio Niño Díaz, 2023
// SPDX-FileContributor: lifehackerhansol, 2024

#include <stdbool.h>
#include <stdint.h>

#include "ez5n.h"

#define BYTES_PER_READ 512

// Initialize the driver. Returns true on success.
bool DLDI_Startup(void) {
    return (EZ5N_CardReadChipID() & 7) == 2;
}

// Returns true if a card is present and initialized.
bool DLDI_IsInserted(void) {
    return (EZ5N_CardReadChipID() & 7) == 2;
}

// Reads 512 byte sectors into a buffer that may be unaligned. Returns true on
// success.
bool DLDI_ReadSectors(uint32_t sector, uint32_t num_sectors, void* buffer) {
    EZ5N_SDReadSectors(sector, num_sectors, buffer);
    return true;
}

// Writes 512 byte sectors from a buffer that may be unaligned. Returns true on
// success.
bool DLDI_WriteSectors(uint32_t sector, uint32_t num_sectors, const void* buffer) {
    EZ5N_SDWriteSectors(sector, num_sectors, buffer);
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
