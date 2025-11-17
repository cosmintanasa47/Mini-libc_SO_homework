// SPDX-License-Identifier: BSD-3-Clause

#include <sys/mman.h>
#include <errno.h>
#include <internal/syscall.h>

void *mmap(void *addr, size_t length, int prot, int flags, int fd, off_t offset)
{
	/* TODO: Implement mmap(). */
	if (length < 1 || fd < -1 || fd > 1024) {
		errno = EBADF;
		return MAP_FAILED;
	}
	if (flags & MAP_ANONYMOUS && !(flags & MAP_SHARED || flags & MAP_PRIVATE)) {
		errno = EINVAL;
		return MAP_FAILED;
	}

	void* result = (void*)syscall((long)9, addr, length, prot, flags, fd, offset);

	return result;
}

void *mremap(void *old_address, size_t old_size, size_t new_size, int flags)
{
	/* TODO: Implement mremap(). */

	if (old_size < 1 || new_size < 1) {
		errno = EBADF;
		return MAP_FAILED;
	}
	if (flags & MAP_ANONYMOUS && !(flags & MAP_SHARED || flags & MAP_PRIVATE)) {
		errno = EINVAL;
		return MAP_FAILED;
	}

	void* result = (void*)syscall((long)25, old_address, old_size, new_size, flags);

	return result;
}

int munmap(void *addr, size_t length)
{
	/* TODO: Implement munmap(). */

	int result = (int)syscall((long)11, addr, length);

	if (result < 0) {
        errno = -result;
        return -1;
    }

	return result;
}
