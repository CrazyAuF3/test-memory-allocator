#include "allocator.h"
#include <stddef.h>
#include <assert.h>
#include "heap.h"

void *linear_allocate(size_t size)
{
    if (size <= 0) {
        return NULL;
    }

    assert(heap_size + size <= HEAP_CAP);
    void *ptr = heap + heap_size;
    heap_size += size;

    chunk_list_insert(&alloced_chunks, ptr, size);

    return ptr;
}

void linear_free(void *ptr)
{
    if (ptr == NULL) return;
    const int index = chunk_list_find(&alloced_chunks, ptr);
    assert(index >= 0);
    chunk_list_insert(&freed_chunks, alloced_chunks.chunks[index].start, alloced_chunks.chunks[index].size);
    chunk_list_remove(&alloced_chunks, (size_t)index);
}
