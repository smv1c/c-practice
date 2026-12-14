#include <stdio.h>
#include <string.h>

int CopyFilename(const char *name, char *buff, size_t buffSize) {
    size_t nameLength = strlen(name);

    if (nameLength == 0 || nameLength >= buffSize) {
        return 1;
    }

    memcpy(buff, name, nameLength + 1);
    return 0;
}

void TestCopyFilename(const char *name, size_t capacity, int expectedStatus) {
    int status;
    char buffer[capacity];

    status = CopyFilename(name, buffer, capacity);

    if (status == expectedStatus) {
        printf("Test passed:\n");
    } else {
        printf("Test failed:\n");
    }

    if (!status) {
        printf("Successfully copied %s (%zu + null terminator) to buffer[%zu]\n",
                            name, strlen(name), capacity);
    } else {
        printf("Failed to copy %s (%zu + null terminator) to buffer[%zu]\n",
                            name, strlen(name), capacity);
    }
}

int main(void) {
    int status = 0;

    const char *test_name32 = "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA";
    char buffer32[32] = "BBBBBBBBBBBBBBBBBBBBBBBBBBBBBBB";
    char buffer32_orig[32] = "BBBBBBBBBBBBBBBBBBBBBBBBBBBBBBB";

    TestCopyFilename("boot.log", 8, 1);
    TestCopyFilename("boot.log", 9, 0);
    TestCopyFilename("AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA", 32, 0);
    TestCopyFilename("da budi da bu dai", 32, 0);
    TestCopyFilename("", 5, 1);
    TestCopyFilename("a", 0, 1);
    TestCopyFilename("a", 1, 1);
    TestCopyFilename("a", 2, 0);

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

    return 0;
}