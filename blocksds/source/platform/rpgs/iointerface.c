// SPDX-License-Identifier: CC0-1.0
//
// SPDX-FileContributor: Antonio Niño Díaz, 2023
// SPDX-FileContributor: lifehackerhansol, 2023

#include <stdbool.h>
#include <stdint.h>

#include <common/rpg/iorpg.h>

#define BYTES_PER_READ 512

// Initialize the driver. Returns true on success.
bool DLDI_Startup(void) {
    return ioRPG_SDInitialize();
}

// Returns true if a card is present and initialized.
bool DLDI_IsInserted(void) {
    return ioRPG_CardReadChipID() == 0xFC2;
}

// Reads 512 byte sectors into a buffer that may be unaligned. Returns true on
// success.
bool DLDI_ReadSectors(uint32_t sector, uint32_t num_sectors, void* buffer) {
    if (num_sectors == 1)
        ioRPG_SDReadSingleSector(sector, buffer);
    else
        ioRPG_SDReadMultiSector(sector, num_sectors, buffer);
    return true;
}

// Writes 512 byte sectors from a buffer that may be unaligned. Returns true on
// success.
bool DLDI_WriteSectors(uint32_t sector, uint32_t num_sectors, const void* buffer) {
    if (num_sectors == 1)
        ioRPG_SDWriteSingleSector(sector, buffer);
    else
        ioRPG_SDWriteMultiSector(sector, num_sectors, buffer);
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
