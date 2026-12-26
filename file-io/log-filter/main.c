#include <stdio.h>
#include <inttypes.h>
#include <string.h>
#include <stdlib.h>

#define SUCCESS             0
#define INVALID_PARAMETER   1
#define OPEN_FILE_ERROR     2
#define READ_FILE_ERROR     3
#define CLOSE_FILE_ERROR    4
#define OUT_OF_MEMORY       5
#define BAD_STR             6

#define RETURN_S            1
#define NEWLINE_S           1
#define NULL_S              1
#define USEFUL_S            120
#define STRING_MAX_LEN      (USEFUL_S + RETURN_S + NEWLINE_S + NULL_S)

#define ERROR_MARKER        "[ERROR] "

int isErrorString (
    const char *str
    )
{
    size_t strLen;

    if (str == NULL) {
        return INVALID_PARAMETER;
    }

    strLen = strlen(str);
    if (strLen < strlen(ERROR_MARKER)) {
        return BAD_STR;
    }

    if (memcmp(str, ERROR_MARKER, strlen(ERROR_MARKER))) {
        return BAD_STR;
    }

    for (size_t i = 0; i < strLen; i++) {
        if ((unsigned char) str[i] > 127) {
            return BAD_STR;
        }
    }

    return SUCCESS;
}

int getErrorsFromLog (
    const char  *path
    )
{
    FILE        *file;
    char        stringBuffer[STRING_MAX_LEN];
    uint64_t    stringNum = 0, errorsCount = 0;
    int readStatus;

    if (path == NULL) {
        return INVALID_PARAMETER;
    }

    file = fopen(path, "r");
    if (file == NULL) {
        return OPEN_FILE_ERROR;
    }

    while (fgets(stringBuffer, STRING_MAX_LEN, file)) {
        stringNum++;
        if(isErrorString(stringBuffer)) {
            continue;
        }

        errorsCount++;
        memset(stringBuffer + strcspn(stringBuffer, "\r\n"), 0x00, 1);
        printf("%zu: %s\n", stringNum, stringBuffer);
    }

    if (ferror(file)) {
        printf("read file error\n");
        readStatus = READ_FILE_ERROR;
    }

    printf("errors = %" PRIu64 "\n", errorsCount);

    if (feof(file)) {
        readStatus = SUCCESS;
    }

    if (fclose(file)) {
        printf("close file error\n");
        return CLOSE_FILE_ERROR;
    }

    return readStatus;
}

void printStatus (
    int     status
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
        case OPEN_FILE_ERROR:
            printf("OPEN_FILE_ERROR");
            break;
        case READ_FILE_ERROR:
            printf("READ_FILE_ERROR");
            break;
        case CLOSE_FILE_ERROR:
            printf("CLOSE_FILE_ERROR");
            break;
        case OUT_OF_MEMORY:
            printf("OUT_OF_MEMORY");
            break;
        case BAD_STR:
            printf("BAD_STR");
            break;
        default:
            printf("UKNOWN");
    }
    printf("\n");
}

void testGetErrorsFromLog (const char *path) {
    int status = getErrorsFromLog(path);

    if (path != NULL) {
        printf("getErrorsFromLog(\"%s\") ", path);
    } else {
        printf("getErrorsFromLog(NULL) ");
    }
    
    printStatus(status);
}

int main (void) {
    testGetErrorsFromLog("test_log.txt");
    testGetErrorsFromLog("notexist.txt");

    return 0;
}