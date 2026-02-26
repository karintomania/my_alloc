#pragma once
#include <stddef.h>
#define MIN_SIZE 128


typedef struct header Header;

struct header {
	Header *next;
	size_t size; // size in units
};

void myfree(void *ptr);

void *myalloc(size_t);
