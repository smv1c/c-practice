#include <stdio.h>
#include <inttypes.h>
#include <string.h>

#define FIRST_BYTE  0xAA
#define SECOND_BYTE 0x55

// 00 AA AA 55 10

uint8_t *findFrameStart (
    uint8_t     *dump,
    size_t      availSize,
    uint8_t     *target,
    size_t      targetSize
    )
{

    if (dump == NULL || target == NULL ||
        availSize < targetSize) {
        return NULL;
    }

    for (size_t i = 0; i < availSize - targetSize + 1; i++) {
        if(!memcmp(dump + i, target, targetSize)) {
            return dump + i;
        }
    }

    return NULL;
}

void testFindFrameStart (
    uint8_t     *dump,
    size_t      dumpSize,
    size_t      availSize,
    uint8_t     *target,
    size_t      targetSize,
    size_t    expected_offset
    )
{
    uint8_t *ptr = NULL;
    size_t offset = 0;

    printf("Dump:\n");
    for (size_t i = 0; i < dumpSize; i++) {
        if ((i + 1) % 8 == 0) {
            printf("\n");
        }
        printf("%02X ", *(dump + i));
    }
    printf("\nTarget: ");
    for (size_t i = 0; i < targetSize; i++) {
        printf("%02X ", *(target + i));
    }
    
    ptr = findFrameStart(dump, availSize, target, targetSize);
    if (ptr != NULL) {
        offset = ptr - dump;
    } else {
        printf("\nFunction returned NULL!\n\n");
        return;
    }
    
    if (offset != expected_offset) {
        printf("\nTest failed:\n");
    } else {
        printf("\nTest passed:\n");
    }
    printf("offset = %zu\n\n", offset);
}

int main(void) {

    testFindFrameStart (
        (uint8_t[]){0x00, 0xAA, 0xAA, 0x55, 0x10},
        5,
        5,
        (uint8_t[]){0x10},
        1,
        4
    );

    testFindFrameStart (
        (uint8_t[]){0x00, 0xAA, 0xAA, 0x55, 0x10},
        5,
        5,
        (uint8_t[]){0xAA, 0x55},
        2,
        2
    );

    testFindFrameStart (
        (uint8_t[]){0x00, 0xAA, 0xAA, 0x55, 0x10},
        5,
        5,
        (uint8_t[]){0xAA, 0x55, 0x10},
        3,
        2
    );

    testFindFrameStart (
        (uint8_t[]){0xAA, 0x55, 0xAA, 0x55},
        4,
        4,
        (uint8_t[]){0xAA, 0x55},
        2,
        0
    );

    testFindFrameStart (
        (uint8_t[]){0x55, 0xAA},
        2,
        2,
        (uint8_t[]){0xAA, 0x55},
        2,
        0
    );

    return 0;
}