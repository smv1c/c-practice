#include <stdio.h>
#include <inttypes.h>
#include <string.h>

#define SUCCESS                 0
#define INVALID_PARAMETER       1
#define SRC_OPEN_FILE_ERROR     2
#define SRC_READ_FILE_ERROR     3
#define SRC_CLOSE_FILE_ERROR    4
#define DST_OPEN_FILE_ERROR     5
#define DST_READ_FILE_ERROR     6
#define DST_CLOSE_FILE_ERROR    7
#define DST_WRITE_FILE_ERROR    8
#define OUT_OF_MEMORY           9
#define FILES_NOT_EQUAL         10

#define BUFFER_SIZE             16

void printStatus (
    int status
    )
{
    printf("status = ");
    switch (status) {
        case SUCCESS:
            printf("SUCCESS");
            break;
        case INVALID_PARAMETER:
            printf("INVALID_PARAMETER");
            break;
        case SRC_OPEN_FILE_ERROR:
            printf("SRC_OPEN_FILE_ERROR");
            break;
        case SRC_READ_FILE_ERROR:
            printf("SRC_READ_FILE_ERROR");
            break;
        case SRC_CLOSE_FILE_ERROR:
            printf("SRC_CLOSE_FILE_ERROR");
            break;
        case DST_OPEN_FILE_ERROR:
            printf("DST_OPEN_FILE_ERROR");
            break;
        case DST_READ_FILE_ERROR:
            printf("DST_READ_FILE_ERROR");
            break;
        case DST_CLOSE_FILE_ERROR:
            printf("DST_CLOSE_FILE_ERROR");
            break;
        case DST_WRITE_FILE_ERROR:
            printf("DST_WRITE_FILE_ERROR");
            break;
        case FILES_NOT_EQUAL:
            printf("FILES_NOT_EQUAL");
            break;
        default:
            printf("UKNOWN");
    }
    printf("\n");
}

int copyBinaryFile (
    const char *srcPath,
    const char *dstPath
    )
{
    FILE *srcFile, *dstFile;
    uint8_t buffer[BUFFER_SIZE] = {0};
    size_t readSize = BUFFER_SIZE;
    int status = SUCCESS;

    if (srcPath == NULL || dstPath == NULL) {
        return INVALID_PARAMETER;
    }

    srcFile = fopen(srcPath, "rb");
    if (srcFile == NULL) {
        return SRC_OPEN_FILE_ERROR;
    }

    dstFile = fopen(dstPath, "wb");
    if (dstFile == NULL) {
        return DST_OPEN_FILE_ERROR;
    }

    while (readSize == BUFFER_SIZE) {
        readSize  = fread(buffer, sizeof(uint8_t), BUFFER_SIZE, srcFile);
        fwrite(buffer, sizeof(uint8_t), readSize, dstFile);
    }

    if (ferror(srcFile)) {
        printf("\nsource file read error\n");
        status = SRC_READ_FILE_ERROR;
    }
    if (ferror(dstFile)) {
        printf("\ndest file write error\n");
        status = DST_WRITE_FILE_ERROR;
    } 

    if (fclose(srcFile)) {
        status = SRC_CLOSE_FILE_ERROR;
    }
    if (fclose(dstFile)) {
        status = DST_CLOSE_FILE_ERROR;
    }

    return status;
}

int compareBinaryFile (
    const char *srcPath,
    const char *dstPath
    )
{
    FILE *srcFile, *dstFile;
    uint8_t buffer1[BUFFER_SIZE] = {0}, buffer2[BUFFER_SIZE] = {0};
    size_t readSize = BUFFER_SIZE;
    int status = SUCCESS;

    if (srcPath == NULL || dstPath == NULL) {
        return INVALID_PARAMETER;
    }

    srcFile = fopen(srcPath, "rb");
    if (srcFile == NULL) {
        return SRC_OPEN_FILE_ERROR;
    }

    dstFile = fopen(dstPath, "rb");
    if (dstFile == NULL) {
        return DST_OPEN_FILE_ERROR;
    }

    while (readSize == BUFFER_SIZE) {
        readSize = fread(buffer1, sizeof(uint8_t), BUFFER_SIZE, srcFile);
        fread(buffer2, sizeof(uint8_t), readSize, dstFile);
        if (memcmp(buffer1, buffer2, BUFFER_SIZE)) {
            printf("\nfiles arent equal\n");
        }
    }

    if (ferror(srcFile)) {
        printf("\nsource file read error\n");
        status = SRC_READ_FILE_ERROR;
    }
    if (ferror(dstFile)) {
        printf("\ndest file read error\n");
        status = DST_READ_FILE_ERROR;
    } 

    if (fclose(srcFile)) {
        status = SRC_CLOSE_FILE_ERROR;
    }
    if (fclose(dstFile)) {
        status = DST_CLOSE_FILE_ERROR;
    }

    return status;
}

void testCopyBinaryFile (
    const char *srcPath,
    const char *dstPath
    )
{
    int status;
    if (srcPath == NULL || dstPath == NULL) {
        return;
    }

    status = copyBinaryFile(srcPath, dstPath);
    printf("copyBinaryFile(%s, %s) ", srcPath, dstPath);
    printStatus(status);
    status = compareBinaryFile(srcPath, dstPath);
    printf("compareBinaryFile(%s, %s) ", srcPath, dstPath);
    printStatus(status);
}

int main(void) {
    testCopyBinaryFile("test.bin", "testcopy.bin");

    return 0;
}