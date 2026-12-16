#include <stdio.h>
#include <inttypes.h>
#include <string.h>

#define FIRST_BYTE  0xAA
#define SECOND_BYTE 0x55

uint8_t *FindFrameStart(uint8_t *Dump, uint64_t AvailBytes) {
    uint8_t     target[] = {FIRST_BYTE, SECOND_BYTE};
    uint64_t    offset = 0;

    if (Dump == NULL || AvailBytes < 2) {
        return NULL;
    }

    for (uint64_t i = 0; i < AvailBytes - 1; i++) {
        if(!memcmp(Dump + i, target, sizeof(Target))) {
            return Dump + i;
        }
    }

    return NULL;
}