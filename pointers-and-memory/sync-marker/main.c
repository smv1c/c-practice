#include <stdio.h>
#include <inttypes.h>
#include <string.h>
#include <stdbool.h>

const uint8_t *findFrameStart (
    const uint8_t   *dump,
    size_t          availSize,
    const uint8_t   *target,
    size_t          targetSize
    )
{

    if (dump == NULL || target == NULL ||
        availSize == 0 || targetSize == 0 ||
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
    size_t      expectedOffset,
    bool        expectNull        
    )
{
    const uint8_t *ptr = NULL;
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

    printf("\nExpect ");
    if (expectNull) {
        printf("null");
    } else {
        printf("offset = %zu", expectedOffset);
    }
    
    ptr = findFrameStart(dump, availSize, target, targetSize);

    if (ptr == NULL) {
        if (expectNull) {
            printf("\nTest passed:");
        } else {
            printf("\nTest failed:");
        }

        printf(" function returned NULL\n\n");
        return;
    } else {
        if (expectNull) {
            printf("\nTest failed: ");
            printf("offset = %zu (expected NULL)\n\n", ptr - dump);
            return;
        }
    }
    
    offset = ptr - dump;

    if (offset != expectedOffset) {
        printf("\nTest failed:");
    } else {
        printf("\nTest passed:");
    }
    printf(" offset = %zu\n\n", offset);
}

int main(void) {

    testFindFrameStart (
        (uint8_t[]){0x00, 0xAA, 0xAA, 0x55, 0x10},
        5,
        5,
        (uint8_t[]){0x10},
        1,
        4,
        false
    );

    testFindFrameStart (
        (uint8_t[]){0x00, 0xAA, 0xAA, 0x55, 0x10},
        5,
        5,
        (uint8_t[]){0xAA, 0x55},
        2,
        2,
        false
    );

    testFindFrameStart (
        (uint8_t[]){0x00, 0xAA, 0xAA, 0x55, 0x10},
        5,
        5,
        (uint8_t[]){0xAA, 0x55, 0x10},
        3,
        2,
        false
    );

    testFindFrameStart (
        (uint8_t[]){0xAA, 0x55, 0xAA, 0x55},
        4,
        4,
        (uint8_t[]){0xAA, 0x55},
        2,
        0,
        false
    );

    testFindFrameStart (
        (uint8_t[]){0x55, 0xAA},
        2,
        2,
        (uint8_t[]){0xAA, 0x55},
        2,
        0,
        true
    );

    testFindFrameStart (
        (uint8_t[]){0xAA, 0x55},
        2,
        0,
        (uint8_t[]){0xAA, 0x55},
        2,
        0,
        true
    );

    testFindFrameStart (
        (uint8_t[]){0xAA, 0x55},
        2,
        1,
        (uint8_t[]){0xAA, 0x55},
        2,
        0,
        true
    );

    return 0;
}