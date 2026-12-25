#include <stdio.h>
#include <inttypes.h>
#include <stdlib.h>
#include <string.h>

#define SUCCESS             0
#define INVALID_PARAMETER   1
#define OUT_OF_MEMORY       2
#define OUT_OF_DUMP_MEMORY  3

#define DUMP_SIZE_MAX       1024

typedef struct {
    uint8_t *data;
    size_t  size;
} dump;

int bufferToDump (
    dump    *d,
    uint8_t *buffer,
    size_t  bufferSize
    )
{
    uint8_t *tmp = NULL;

    if (d == NULL || (buffer == NULL && bufferSize != 0)) {
        return INVALID_PARAMETER;
    }

    if (bufferSize == 0) {
        return SUCCESS;
    }

    if ((d->size + bufferSize) > DUMP_SIZE_MAX) {
        return OUT_OF_DUMP_MEMORY;
    }

    tmp = realloc(d->data, d->size + bufferSize);
    if (tmp == NULL) {
        return OUT_OF_MEMORY;
    }

    memcpy(tmp + d->size, buffer, bufferSize);
    d->data = tmp;
    d->size += bufferSize;

    return SUCCESS;
}

void freeDump (
    dump *d
    )
{
    if (d == NULL) {
        return;
    }

    free(d->data);
    d->data = NULL;
    d->size = 0;
}

void initDump (
    dump *d
    )
{
    if (d == NULL) {
        return;
    }

    d->data = NULL;
    d->size = 0;
}

void printStatus (
    int     status,
    char    *name
    )
{
    if (name != NULL) {
        printf("%s ", name);
    }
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
        case OUT_OF_DUMP_MEMORY:
            printf("OUT_OF_DUMP_MEMORY");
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
        printf("%s:\n", name);
    }

    for (size_t i = 0; i < bufferSize; i++) {
        printf("%02X ", buffer[i]);
        if ((i + 1) % 8 == 0) {
            printf("\n");
        }
    }
    printf("\n");
}

void printDump (
    dump *d
    )
{
    if (d == NULL || d->data == NULL) {
        return;
    }

    printf("dump (size = %zu):\n", d->size);
    printBuffer(d->data, d->size, NULL);
}

void baseDumpTest (void) {
    dump d;
    int status;

    initDump(&d);

    status = bufferToDump(&d, (uint8_t[]){0x30, 0x01}, sizeof((uint8_t[]){0x30, 0x01}));
    printStatus(status, "bufferToDump");
    printDump(&d);

    status = bufferToDump(&d, (uint8_t[]){0x00}, sizeof((uint8_t[]){0x00}));
    printStatus(status, "bufferToDump");
    printDump(&d);

    status = bufferToDump(&d, (uint8_t[]){0xEF, 0x0B}, sizeof((uint8_t[]){0xEF, 0x0B}));
    printStatus(status, "bufferToDump");
    printDump(&d);

    freeDump(&d);
}

void overflowDumpTests (void) {
    dump d;
    int status;
    uint8_t buffer[1022];
    memset(&buffer, 0xFF, sizeof(buffer));

    initDump(&d);

    status = bufferToDump(&d, (uint8_t[]){0x30}, sizeof((uint8_t[]){0x30}));
    printStatus(status, "bufferToDump");
    printDump(&d);

    status = bufferToDump(&d, (uint8_t[]){0x00}, DUMP_SIZE_MAX);
    printStatus(status, "bufferToDump (BUFFER MAX SIZE)");
    printDump(&d);

    status = bufferToDump(&d, buffer, sizeof(buffer));
    printStatus(status, "bufferToDump (1 + 1022)");

    status = bufferToDump(&d, (uint8_t[]){0x00}, sizeof((uint8_t[]){0x00}));
    printStatus(status, "bufferToDump (1023 + 1)");
    
    status = bufferToDump(&d, (uint8_t[]){0x00}, sizeof((uint8_t[]){0x00}));
    printStatus(status, "bufferToDump (1024 + 1)");

    status = bufferToDump(&d, (uint8_t[]){0x00}, 0);
    printStatus(status, "bufferToDump (1024 + 0)");


    freeDump(&d);
}

int main(void) {
    baseDumpTest();
    printf("\n");
    overflowDumpTests();

    return 0;
}