#include <../include/time.h>
#include <../include/errno.h>
#include <../include/internal/syscall.h>

int nanosleep(const struct timespec *duration, struct timespec *remain) {
    int result = syscall(35, duration, remain);

    if (result < 0) {
        errno = -result;
        return -1;
    }

    return 0;
}
