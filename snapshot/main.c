#include <stdio.h>
#include <inttypes.h>
#include <stdlib.h>
#include <string.h>

#define SUCCESS             0
#define INVALID_PARAMETER   1
#define OUT_OF_MEMORY       2
#define NULL_DATA           3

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

    if (buffer == NULL) {
        s->data = NULL;
        s->len  = 0;
        return SUCCESS;
    }

    dataPtr = malloc(bufferSize);
    if (dataPtr == NULL) {
        return OUT_OF_MEMORY;
    }

    memcpy(dataPtr, buffer, bufferSize);
    s->data = dataPtr;
    s->len  = bufferSize;
    
    return SUCCESS;
}

int freeSnapshot (
    snapshot    *s
    )
{
    if (s == NULL) {
        return INVALID_PARAMETER;
    }

    if (s->data == NULL) {
        return NULL_DATA;
    }

    free(s->data);
    s->data = NULL;
    s->len  = 0;

    return SUCCESS;
}

void printStatus(int status) {
    printf("status = ");
    switch (status) {
        case SUCCESS:
            printf("SUCCESS");
            break;
        case INVALID_PARAMETER:
            printf("INVALID_PARAMETER");
            break;
        case OUT_OF_MEMORY:
            printf("OUT_OF_MEMORY");
            break;
        case NULL_DATA:
            printf("NULL_DATA");
            break;
        default:
            printf("UKNOWN");
    }
    printf("\n");
}

void printBuffer (
    uint8_t *buffer,
    size_t  bufferSize,
    char    *name
    )
{
    if (buffer == NULL) {
        return;
    }

    if (name != NULL) {
        printf("%s ", name);
    }
    printf("buffer:\n");

    for (size_t i = 0; i < bufferSize; i++) {
        printf("%02X ", buffer[i]);
        if ((i + 1) % 8 == 0) {
            printf("\n");
        }
    }
    printf("\n");
}

void printSnapshot (
    snapshot *s
    )
{
    if (s == NULL) {
        return;
    }

    printf("snapshot info:\n");
    printf("data addr = %p\ndata length = %zu\n", s->data, s->len);
}

void localArrMakeSnapshot (
    snapshot *s
    )
{
    uint8_t buffer[] = {0x30, 0x00, 0xE1};

    makeSnapshot(s, buffer, sizeof(buffer));
}

void testSnapshot (
    uint8_t *buffer,
    size_t  bufferSize
    )
{
    snapshot s = {NULL, 0};
    int status;

    if (buffer == NULL && bufferSize != 0) {
        return;
    }
    
    printSnapshot(&s);
    printBuffer(buffer, bufferSize, NULL);
    printf("\n");

    status = makeSnapshot(&s, buffer, bufferSize);
    printf("make snapshot\n");
    printStatus(status);
    
    if (buffer != NULL) {
        memset(buffer, 0xFF, bufferSize);

        printBuffer(buffer, bufferSize, "changed");
        printf("\n");

        printSnapshot(&s);
        printBuffer(s.data, s.len, "snapshot");
        printf("\n");
    }

    status = freeSnapshot(&s);
    printf("free snapshot\n");
    printStatus(status);
    printSnapshot(&s);
    printf("\n");

    status = freeSnapshot(&s);
    printf("second free snapshot\n");
    printStatus(status);
    printSnapshot(&s);
}

int main (void) {
    printf("test 1\n");
    testSnapshot((uint8_t[]){0x00}, sizeof((uint8_t[]){0x00}));
    printf("------------\n");

    printf("test 2\n");
    testSnapshot(NULL, 0);
    printf("------------\n");

    printf("test 3\n");
    testSnapshot((uint8_t[]){0x30, 0xA5, 0x12, 0x43}, sizeof((uint8_t[]){0x30, 0xA5, 0x12, 0x43}));
    printf("------------\n");

    printf("test with buffer from function\n");
    snapshot s = {NULL, 0};
    localArrMakeSnapshot(&s);
    printSnapshot(&s);
    printBuffer(s.data, s.len, "snapshot");
    freeSnapshot(&s);

    return 0;
}

