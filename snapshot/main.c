#include <stdio.h>
#include <inttypes.h>
#include <stdlib.h>
#include <string.h>

#define SUCCESS             0
#define INVALID_PARAMETER   1
#define OUT_OF_MEMORY       2

typedef struct {
    uint8_t *data;
    size_t  len;
} snapshot;

int makeSnapshot (
    snapshot        *s,
    const uint8_t   *buffer,
    size_t          bufferSize
    )
{
    uint8_t *dataPtr = NULL;

    if (s == NULL || ((buffer == NULL) && (bufferSize != 0)) || ((buffer != NULL) && (bufferSize == 0))) {
        return INVALID_PARAMETER;
    }

    dataPtr = malloc(bufferSize);
    if (dataPtr == NULL) {
        return OUT_OF_MEMORY;
    }

    memcpy(dataPtr, buffer, bufferSize);
    


}

int main (void) {
    snapshot s = {NULL, 0};

    return 0;
}

