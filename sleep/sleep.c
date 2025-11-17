#include <../include/time.h>
#include <../include/unistd.h>
#include <../include/errno.h>

unsigned int sleep(unsigned int seconds) {
    struct timespec duration;
    duration.tv_nsec = 0;
    duration.tv_sec = seconds;

    struct timespec remain;
    remain.tv_nsec = 0;
    remain.tv_sec = 0;

    int result = nanosleep(&duration, &remain);

    if (result < 0) {
        errno = -result;

        result = remain.tv_sec;
        if (remain.tv_nsec > 0)
            result++;

        return result;
    }

    return result;
}
