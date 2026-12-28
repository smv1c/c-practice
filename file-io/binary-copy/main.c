#include <stdio.h>
#include <inttypes.h>

#define SUCCESS                 0
#define INVALID_PARAMETER       1
#define SRC_OPEN_FILE_ERROR     2
#define SRC_READ_FILE_ERROR     3
#define SRC_CLOSE_FILE_ERROR    4
#define DST_OPEN_FILE_ERROR     5
#define DST_READ_FILE_ERROR     6
#define DST_CLOSE_FILE_ERROR    7
#define OUT_OF_MEMORY           8

#define BUFFER_SIZE             16

int copyBinaryFile (
    const char *srcPath,
    const char *dstPath
    )
{
    FILE *srcFile, *dstFile;
    uint8_t buffer[BUFFER_SIZE] = {0};
    size_t readSize = BUFFER_SIZE;
    int srcStatus, dstStatus;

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
        readSize = fread(buffer, sizeof(uint8_t), BUFFER_SIZE, srcFile);
        
    }

}