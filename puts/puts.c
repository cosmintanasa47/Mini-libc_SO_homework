#include <../include/stdlib.h>
#include <../include/string.h>
#include <../include/internal/syscall.h>

int puts(const char* str) {
    int len = strlen(str);
    if (len < 1)
        return -1;

    char* buffer = (char*)malloc(len + 2);
    strcpy(buffer, str);
    buffer[len] = '\n';
    buffer[len + 1] = 0;
    len = strlen(buffer);
    int result = syscall(1, 1, buffer, len + 1);
    free(buffer);
    return result;
}
