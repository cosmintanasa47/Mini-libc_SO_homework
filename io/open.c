// SPDX-License-Identifier: BSD-3-Clause

#include <fcntl.h>
#include <internal/syscall.h>
#include <stdarg.h>
#include <errno.h>

int open(const char *filename, int flags, ...)
{
	/* TODO: Implement open system call. */

	mode_t mode = 0;
	int result;
	if (flags & O_CREAT) {
		va_list v;
		va_start(v, flags);
		mode = va_arg(v, mode_t);
		va_end(v);
		result = syscall(2, filename, flags, mode);
	} else {
		result = syscall(2, filename, flags);
	}

    if (result < 0) {
        errno = -result;
        return -1;
    }

	return result;
}
