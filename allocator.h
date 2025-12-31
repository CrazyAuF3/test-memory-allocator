#ifndef _ALLOCATOR_H
#define _ALLOCATOR_H

#include <stddef.h>

void *linear_allocate(size_t size);
void linear_free(void *ptr);
// void *linear_reallocate();
// void *linear_reset();

#endif
