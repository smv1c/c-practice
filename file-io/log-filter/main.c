#include <stdio.h>
#include <inttypes.h>
#include <string.h>
#include <stdlib.h>

#define SUCCESS             0
#define INVALID_PARAMETER   1
#define OPEN_FILE_ERROR     2
#define WRITE_FILE_ERROR    3
#define CLOSE_FILE_ERROR    4
#define OUT_OF_MEMORY       5
#define BAD_STR             6

#define MAX_STRING          121
#define ERROR_MARKER        "[ERROR] "

typedef struct {
    char *string;
    uint64_t stringNum;
} errString;

int isStringOkayError (
    const char *str
    )
{
    size_t strLen;

    if (str == NULL) {
        return INVALID_PARAMETER;
    }

    strLen = strlen(str);
    if (strLen < 1 || strLen < sizeof(ERROR_MARKER)) {
        return BAD_STR;
    }

    if (memcmp(str, ERROR_MARKER, sizeof(ERROR_MARKER))) {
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
    const char  *path,
    errString   **errors,
    uint64_t    *errorsSize
    )
{
    FILE        *file;
    char        stringBuffer[MAX_STRING];
    uint64_t    stringNum = 1;


    if (path == NULL || errors == NULL || errorsSize == NULL) {
        return INVALID_PARAMETER;
    }

    file = fopen(path, "r");
    if (file == NULL) {
        return OPEN_FILE_ERROR;
    }

    while (fgets(&stringBuffer, MAX_STRING, file)) {
        if(isStringOkayError(stringBuffer)) {
            stringNum++;
            continue;
        }

        *errors = malloc(sizeof(errString));
    }



}

int main (void) {
    errString   *errors = NULL;
    uint64_t    errorsSize = 0;




    return 0;
}