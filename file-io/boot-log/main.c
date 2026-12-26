#include <stdio.h>
#include <string.h>

#define SUCCESS             0
#define INVALID_PARAMETER   1
#define BAD_REC             2
#define OPEN_FILE_ERROR     3
#define WRITE_FILE_ERROR    4
#define CLOSE_FILE_ERROR    5

int isRecOkay (
    const char *rec
    )
{
    size_t strLen;

    if (rec == NULL) {
        return INVALID_PARAMETER;
    }

    strLen = strlen(rec);
    if (strLen == 0) {
        return BAD_REC;
    }

    for (size_t i = 0; i < strLen; i++) {
        if (rec[i] == '\n' || rec[i] == '\r' || (unsigned char) rec[i] > 127) {
            return BAD_REC;
        }
    }

    return SUCCESS;
}

int recToLog (
    const char *path,
    const char *rec
    )
{
    FILE *file;
    int strLen, charsWritten, closeRet;

    if (path == NULL || rec == NULL) {
        return INVALID_PARAMETER;
    }

    if (isRecOkay(rec)) {
        return BAD_REC;
    }

    file = fopen(path, "a");
    if (file == NULL) {
        return OPEN_FILE_ERROR;
    }

    strLen = (int)strlen(rec) + 1;
    charsWritten = fprintf(file, "%s\n", rec);
    closeRet = fclose(file);

    if (charsWritten != strLen) {
        return WRITE_FILE_ERROR;
    }

    if (closeRet == 0) {
        return SUCCESS;
    } else {
        return CLOSE_FILE_ERROR;
    }
}

void printStatus (
    int     status,
    const   char    *path,
    const   char    *rec
    )
{
    if (path != NULL) {
        printf("path: %s\n", path);
    }
    if (rec != NULL) {
        printf("rec: %s\n", rec);
    }
    printf("status = ");
    switch (status) {
        case SUCCESS:
            printf("SUCCESS");
            break;
        case INVALID_PARAMETER:
            printf("INVALID_PARAMETER");
            break;
        case BAD_REC:
            printf("BAD_REC");
            break;
        case OPEN_FILE_ERROR:
            printf("OPEN_FILE_ERROR");
            break;
        case WRITE_FILE_ERROR:
            printf("WRITE_FILE_ERROR");
            break;
        case CLOSE_FILE_ERROR:
            printf("CLOSE_FILE_ERROR");
            break;
        default:
            printf("UKNOWN");
    }
    printf("\n");
}

void testRecToLog (
    const char *path,
    const char *rec
    )
{
    int status;

    if (path == NULL || rec == NULL) {
        return;
    }
    status = recToLog(path, rec);
    printStatus(status, path, rec);
    printf("\n");
}

int main(void) {
    testRecToLog("test_log.txt", "amogus\x80");
    testRecToLog("test_log.txt", "RAM 100%");
    testRecToLog("test_log.txt", "amo\ngus");
    testRecToLog("test_log.txt", "");
    testRecToLog("D:\\folder spaces\\csb.log", "fun");
    testRecToLog("D:\\dontexistingfolder\\csb.log", "it will not appear");
    
    return 0;
}