// SPDX-License-Identifier: BSD-3-Clause

#include <internal/mm/mem_list.h>
#include <internal/types.h>
#include <internal/essentials.h>
#include <sys/mman.h>
#include <string.h>
#include <stdlib.h>

void *malloc(size_t size)
{
	/* TODO: Implement malloc(). */

	if (size < 1)
		return NULL;

	size_t total_size = size + sizeof(size_t);
	void* zone = mmap(NULL, total_size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
	*((size_t*)zone) = total_size;

	return (char*)zone + sizeof(size_t);
}

void *calloc(size_t nmemb, size_t size)
{
	/* TODO: Implement calloc(). */

	if (nmemb < 1 && size < 1)
		return NULL;

	size_t total_size = size * nmemb + sizeof(size_t);
	void* zone = mmap(NULL, total_size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
	*((size_t*)zone) = total_size;

	return (char*)zone + sizeof(size_t);
}

void free(void *ptr)
{
	/* TODO: Implement free(). */

	if (ptr != NULL) {
		size_t* len = (size_t*)((char*)ptr - sizeof(size_t));
		void* zone = (void*)((char*)ptr - sizeof(size_t));
		munmap(zone, *len);
	}
}

void *realloc(void *ptr, size_t size)
{
	/* TODO: Implement realloc(). */

	if (size < 1)
		return NULL;

	void* old_size_ptr = (void*)((char*)ptr - sizeof(size_t));
	size_t new_total_size = size + sizeof(size_t);
	size_t old_total_size = *((size_t*)old_size_ptr);
	void* zone = mremap(old_size_ptr, old_total_size, new_total_size, MREMAP_MAYMOVE);
	*((size_t*)zone) = new_total_size;

	return (char*)zone + sizeof(size_t);
}

void *reallocarray(void *ptr, size_t nmemb, size_t size)
{
	/* TODO: Implement reallocarray(). */

	if (nmemb < 1 && size < 1)
		return NULL;

	void* old_size_ptr = (void*)((char*)ptr - sizeof(size_t));
	size_t new_total_size = size * nmemb + sizeof(size_t);
	size_t old_total_size = *((size_t*)old_size_ptr);
	void* zone = mremap(old_size_ptr, old_total_size, new_total_size, MREMAP_MAYMOVE);
	*((size_t*)zone) = new_total_size;

	return (char*)zone + sizeof(size_t);
}
