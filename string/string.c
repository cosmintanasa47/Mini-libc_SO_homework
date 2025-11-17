// SPDX-License-Identifier: BSD-3-Clause

#include <string.h>

char *strcpy(char *destination, const char *source)
{
	/* TODO: Implement strcpy(). */

	int index = 0;
	destination[index] = source[index];
	do {
		index++;
		destination[index] = source[index];
	} while (source[index] != 0);

	return destination;
}

char *strncpy(char *destination, const char *source, size_t len)
{
	/* TODO: Implement strncpy(). */

	if (len <= 0)
		return destination;

	int index = 0;
	destination[index] = source[index];
	do {
		index++;
		destination[index] = source[index];
	} while (source[index] != 0 && index < (int)len);

	destination[index + 1] = 0;

	return destination;
}

char *strcat(char *destination, const char *source)
{
	/* TODO: Implement strcat(). */

	int steps = 0;
	while (destination[steps] != 0)
		steps++;

	strcpy(&(destination[steps]), source);

	return destination;
}

char *strncat(char *destination, const char *source, size_t len)
{
	/* TODO: Implement strncat(). */

	int steps = 0;
	while (destination[steps] != 0)
		steps++;

	strncpy(&(destination[steps]), source, len);
	destination[steps + len] = 0;

	return destination;
}

int strcmp(const char *str1, const char *str2)
{
	/* TODO: Implement strcmp(). */

	int index = -1;
	do {
		index++;
		if (str1[index] != str2[index])
			return str1[index] - str2[index];
	} while (str1[index] != 0 && str2[index] != 0);

	return 0;
}

int strncmp(const char *str1, const char *str2, size_t len)
{
	/* TODO: Implement strncmp(). */

	int index = -1;
	do {
		index++;
		if (str1[index] != str2[index])
			return str1[index] - str2[index];
	} while (str1[index] != 0 && str2[index] != 0 && index < (int)len - 1);

	return 0;
}

size_t strlen(const char *str)
{
	size_t i = 0;

	for (; *str != '\0'; str++, i++)
		;

	return i;
}

char *strchr(const char *str, int c)
{
	/* TODO: Implement strchr(). */

	while (*str != 0) {
		if (*str == c)
			return (char*)str;
		str++;
	}

	return NULL;
}

char *strrchr(const char *str, int c)
{
	/* TODO: Implement strrchr(). */

	int steps = 0;
	while (*str != 0) {
		steps++;
		str++;
	}

	while (steps > 0) {
		steps--;
		str--;
		if (*str == c)
			return (char*)str;
	}

	return NULL;
}

char *strstr(const char *haystack, const char *needle)
{
	/* TODO: Implement strstr(). */

	while (haystack != NULL && haystack != 0) {
		haystack = strchr(haystack, *needle);
		if(haystack != NULL && strncmp(haystack, needle, strlen(needle)) == 0)
			return (char*)haystack;
		if (haystack != NULL)
			haystack++;
	}

	return NULL;
}

char *strrstr(const char *haystack, const char *needle)
{
	/* TODO: Implement strrstr(). */

	char* last_found = (char*)haystack;
	int index_last_found = 0;
	while (last_found != NULL) {
		last_found = strstr(haystack + index_last_found, needle);
		if (last_found != NULL)
			index_last_found = last_found - haystack + 1;
	}

	if (haystack + index_last_found != haystack)
		return (char*)haystack + index_last_found - 1;

	return NULL;
}

void *memcpy(void *destination, const void *source, size_t num)
{
	/* TODO: Implement memcpy(). */

	char* dest = (char*)destination;
	char* src = (char*)source;
	for (int i = 0; i < (int)num; i++) {
		dest[i] = src[i];
	}

	return destination;
}

void *memmove(void *destination, const void *source, size_t num)
{
	/* TODO: Implement memmove(). */

	char* src = (char*)source;
	char* dest = (char*)destination;
	int steps = 0;
	int index_src = 0;
	while (steps < (int)num) {
		if(src == dest){
			index_src = 0;
		} else {
			dest[steps] = src[index_src];
			steps++;
			index_src++;
		}
	}

	return destination;
}

int memcmp(const void *ptr1, const void *ptr2, size_t num)
{
	/* TODO: Implement memcmp(). */

	if(num == 0)
		return 0;

	char* left = (char*)ptr1;
	char* right = (char*)ptr2;

	for (int i = 0; i < (int)num; i++) {
		if (left[i] != right[i])
			return left[i] - right[i];
	}

	return 0;
}

void *memset(void *source, int value, size_t num)
{
	/* TODO: Implement memset(). */

	char byte = (char)value;
	char* src = (char*)source;

	for (int i = 0; i < (int)num; i++) {
		src[i] = byte;
	}

	return source;
}
