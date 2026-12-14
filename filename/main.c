#include <stdio.h>
#include <string.h>

int CopyFilename(const char *name, char *buff, size_t buffSize) {
    size_t nameSize;

    if (buffSize < 2) {
        return 1;
    }

    nameSize = strlen(name);

    if (nameSize == 0) {
        return 1;
    }

    nameSize++;

    if (buffSize < nameSize) {
        return 1;
    }

    memcpy(buff, name, nameSize);

    return 0;
}

int main(void) {
    int status = 0;
    char *test_name = "boot.log";
    char *test_name31 = "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA";
    char *test_name32 = "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA";
    char *test_name_spaces = "da budi da bu dai";
    char *empty_name = "";
    char buffer9[9];
    char buffer8[8];
    char buffer32[32] = "BBBBBBBBBBBBBBBBBBBBBBBBBBBBBBB";
    char buffer32_orig[32] = "BBBBBBBBBBBBBBBBBBBBBBBBBBBBBBB";

    status = CopyFilename(test_name, buffer9, sizeof(buffer9));
    if (!status) {
        printf("Success copy %s to buffer9\n", test_name);
    } else {
        printf("Failed copy %s to buffer9\n", test_name);
    }

    status = CopyFilename(test_name, buffer8, sizeof(buffer8));
    if (!status) {
        printf("Success copy %s to buffer8\n", test_name);
    } else {
        printf("Failed copy %s to buffer8\n", test_name);
    }

    status = CopyFilename(test_name32, buffer32, sizeof(buffer32));
    if (!status) {
        printf("Success copy %s (%zu + null terminator) to buffer32\n",
                            test_name32, strlen(test_name32));
    } else {
        printf("Failed copy %s (%zu + null terminator) to buffer32\n",
                            test_name32, strlen(test_name32));
    }

    if (!memcmp(buffer32, buffer32_orig, sizeof(buffer32))) {
        printf("buffer32 hasnt changed\n");
    } else {
        printf("buffer32 has changed\n");
    }

    status = CopyFilename(test_name31, buffer32, sizeof(buffer32));
    if (!status) {
        printf("Success copy %s (%zu + null terminator) to buffer32\n",
                            test_name31, strlen(test_name31));
    } else {
        printf("Failed copy %s (%zu + null terminator) to buffer32\n",
                            test_name31, strlen(test_name31));
    }

    if (!memcmp(buffer32, buffer32_orig, sizeof(buffer32))) {
        printf("buffer32 hasnt changed\n");
    } else {
        printf("buffer32 has changed\n");
    }

    status = CopyFilename(test_name_spaces, buffer32, sizeof(buffer32));
    if (!status) {
        printf("Success copy %s (%zu + null terminator) to buffer32\n",
                            test_name_spaces, strlen(test_name_spaces));
    } else {
        printf("Failed copy %s (%zu + null terminator) to buffer32\n",
                            test_name_spaces, strlen(test_name_spaces));
    }

    status = CopyFilename(empty_name, buffer32, sizeof(buffer32));
    if (!status) {
        printf("Success copy \"%s\" (empty string) to buffer32\n",
                            empty_name);
    } else {
        printf("Failed copy \"%s\" (empty string) to buffer32\n",
                            empty_name);
    }

    status = CopyFilename(test_name, buffer9, 0);
    if (!status) {
        printf("Success copy with size = 0\n");
    } else {
        printf("Failed copy with size = 0\n");
    }

    status = CopyFilename(test_name, buffer9, 1);
    if (!status) {
        printf("Success copy with size = 1\n");
    } else {
        printf("Failed copy with size = 1\n");
    }

    return 0;
}