#include "diskDriver.h"
#include "config.h"
#include "asm.h"

static int wait_for_data(void) {
    for (uint32_t timeout; timeout < 10000000; timeout++)
    {
        uint32_t status = inb(ATA_STATUS);

        if (status & (ATA_STATUS_ERR | ATA_STATUS_DF))
            return 0;

        if (!(status & ATA_STATUS_BSY) && (status & ATA_STATUS_DRQ))
            return 1;
        
    }
    // timed out
    return 0;
}

void* read_sector(int sector, void* buffer){
        
}