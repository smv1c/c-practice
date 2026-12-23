#include <stdio.h>
#include <inttypes.h>

#define SUCCESS             0
#define END_OF_JOURNAL      1   // end of journal
#define PACKET_BREAK        2   // packet break
#define INVALID_PARAMETER   3

#define PACKET_LEN_BYTE     1

int getPacketFromJournal (
    uint8_t **cursor,
    size_t  *restSize,
    uint8_t **packet,
    size_t  *packetSize
    )
{
    uint8_t *journalPtr;
    uint8_t pSize;  

    if (cursor == NULL || *cursor == NULL ||
        restSize == NULL || packet == NULL ||
        packetSize == NULL)
    {
        return INVALID_PARAMETER;
    }

    if (*restSize == 0) {
        return END_OF_JOURNAL;
    }

    journalPtr = *cursor;
    pSize = *(journalPtr++);

    if (pSize >= *restSize) {
        return PACKET_BREAK;
    }

    if (pSize == 0) {
        *packet = NULL;
    } else {
        *packet = journalPtr;
    }

    *packetSize = (size_t) pSize;

    journalPtr += pSize;
    *restSize -= PACKET_LEN_BYTE + pSize;
    *cursor = journalPtr;

    return SUCCESS;
}

void testGetPacketFromJournal(uint8_t *journal, size_t journalSize) {
    uint8_t *cursor     = journal;
    size_t  restSize    = journalSize;
    uint8_t *packet     = NULL;
    size_t  packetSize  = 0;

    int result = 0;

    while (result == SUCCESS) {
        printf("cursor = %p (%02X), restSize = %zu, packet = %p, packetSize = %zu\n",
            cursor, *cursor, restSize, packet, packetSize);
        
        printf("packet: ");
        if (packet != NULL) {
            for (size_t i = 0; i < packetSize; i++) {
                printf("%02X ", *(packet + i));
            }
        } else {
            printf("empty");
        }
        printf("\n");

        result = getPacketFromJournal(&cursor, &restSize, &packet, &packetSize);
    }

    printf("result = ");
    switch (result) {
        case END_OF_JOURNAL:
            printf("END_OF_JOURNAL");
            break;
        case PACKET_BREAK:
            printf("PACKET_BREAK");
            break;
        case INVALID_PARAMETER:
            printf("INVALID_PARAMETER");
            break;
    }
    printf("\n");
}

// todo: fix behavior with 03 10 20
// write a test function from main
int main(void) {
    uint8_t testJournal[] = {0x03, 0x10, 0x20};
    testGetPacketFromJournal(testJournal, sizeof(testJournal));

    return 0;
}
