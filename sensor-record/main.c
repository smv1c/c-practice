#include <stdio.h>
#include <stdbool.h>
#include <inttypes.h>

#define MSG_LEN             4
#define BYTE                8

#define ERR_CH_INDEX        0
#define VALUE_LSB_INDEX     1
#define VALUE_MSB_INDEX     2
#define MSRMNT_INDEX        3

#define ERR_MASK            0x80
#define CH_MASK             0x7F

typedef struct {
    bool        error;
    uint8_t     channel;
    uint16_t    value;
    uint8_t     measurement;
} sensorRecord;

int fillRecordFromMsg (
    const uint8_t *buff,
    size_t buffSize,
    sensorRecord *out
    )
{
    if (buff == NULL || buffSize < MSG_LEN || out == NULL) {
        return 1;
    }

    out->error = buff[ERR_CH_INDEX] & ERR_MASK;
    out->channel = buff[ERR_CH_INDEX] & CH_MASK;

    out->value = (buff[VALUE_MSB_INDEX] << BYTE) | buff[VALUE_LSB_INDEX];
    out->measurement = buff[MSRMNT_INDEX];

    return 0;
}

void testFillRecordFromMsg (
    const uint8_t   *buff,
    size_t          buffSize,
    int             expectedStatus,
    bool            expectedError,
    uint8_t         expectedChannel,
    uint16_t        expectedValue,
    uint8_t         expectedMeasurment
    )
{
    int status;
    sensorRecord record = {0};
    uint8_t error = 0;

    if (buff == NULL) {
        printf("Buffer is null. Exiting\n\n");
        return;
    }

    status = fillRecordFromMsg(buff, buffSize, &record);

    if (status != expectedStatus) {
        printf("Test failed: returned status (%d) doesnt match with expected (%d)\n\n",
                status, expectedStatus);
        return;
    }

    if (!status) {
        printf("Buffer: ");
        for (size_t i = 0; i < buffSize; i++) {
            printf("%02x ", buff[i]);
        }

        error += (record.error != expectedError);
        error += (record.channel != expectedChannel);
        error += (record.value != expectedValue);
        error += (record.measurement != expectedMeasurment);

        if (error) {
            printf("\nTest failed: %u fields doesnt match expectations", error);
        } else {
            printf("\nTest passed");
        }

        printf("\nStruct:\n");
        printf("\terror = %u\n\tchannel = %u\n\tvalue = %u\n\tmeasurement = %u\n\n",
                record.error, record.channel, record.value, record.measurement);
    } else {
        printf("Test passed: expected 1 status match returned\n\n");
    }
}

void testFillRecordFromMsgSimple (
    const uint8_t   *buff,
    size_t          buffSize,
    int             expectedStatus
    )
{
    testFillRecordFromMsg(
        buff, buffSize, expectedStatus,
        false, 0, 0, 0
    );
}

int main(void) {
    testFillRecordFromMsg(
        (uint8_t[]){0x83, 0x34, 0x12, 0x09},
        sizeof((uint8_t[]){0x83, 0x34, 0x12, 0x09}),
        0, true, 3, 4660, 9 
    );

    testFillRecordFromMsg(
        (uint8_t[]){0x01, 0x00, 0x80, 0x00},
        sizeof((uint8_t[]){0x01, 0x00, 0x80, 0x00}),
        0, false, 1, 32768, 0 
    );

    testFillRecordFromMsg(
        (uint8_t[]){0xFF, 0xFF, 0xFF, 0xFF},
        sizeof((uint8_t[]){0xFF, 0xFF, 0xFF, 0xFF}),
        0, true, 127, 65535, 255 
    );

    testFillRecordFromMsg(
        (uint8_t[]){0x01, 0x00, 0x80, 0x00, 0xFF},
        sizeof((uint8_t[]){0x01, 0x00, 0x80, 0x00, 0xFF}),
        0, false, 1, 32768, 0 
    );

    testFillRecordFromMsgSimple(
        (uint8_t[]){0x01, 0x00, 0x80, 0x00},
        0, 1
    );

    testFillRecordFromMsgSimple(
        (uint8_t[]){0x01, 0x00, 0x80, 0x00},
        3, 1
    );

    uint8_t msg[] = {0x00, 0x83, 0x34, 0x12, 0x09};
    testFillRecordFromMsg(
        &msg[1],
        sizeof(msg) - 1,
        0, true, 3, 4660, 9 
    );

    return 0;
}