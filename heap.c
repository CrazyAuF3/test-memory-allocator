#include "heap.h"
#include <stddef.h>
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

char heap[HEAP_CAP] = {0};
size_t heap_size = 0;

Chunk_List alloced_chunks = {0};
Chunk_List freed_chunks = {0};

int chunk_start_compar(const void *a, const void *b)
{
    const Chunk *a_chunk = a;
    const Chunk *b_chunk = b;
    return a_chunk->start - b_chunk->start;
}

int chunk_list_find(const Chunk_List *list, void *ptr)
{
    Chunk key = {
        .start = ptr
    };

    Chunk *result = bsearch(&key, list->chunks, list->count, sizeof(list->chunks[0]), chunk_start_compar);

    if (result != NULL) {
        assert(list->chunks <= result);
        return (result - list->chunks) / sizeof(list->chunks[0]);
    } else {
        return -1;
    }
}

void chunk_list_remove(Chunk_List *list, size_t index)
{
    assert(index < list->count);
    for (size_t i = index; i < list->count - 1; i++) {
        list->chunks[i] = list->chunks[i+1];
    }
    list->count--;
}

void chunk_list_insert(Chunk_List *list, void *start, size_t size)
{
    assert(list->count < CHUNK_LIST_CAP);
    list->chunks[list->count].start = start;
    list->chunks[list->count].size = size;

    for (size_t i = list->count;
            i > 0 && list->chunks[i].start < list->chunks[i-1].start;
            i--) {
        const Chunk t = list->chunks[i];
        list->chunks[i] = list->chunks[i-1];
        list->chunks[i-1] = t;
    }

    list->count++;
}

void chunk_list_dump(const Chunk_List *list)
{
    printf("Chunks (%zu):\n", list->count);
    for (size_t i = 0; i < list->count; i++) {
        printf("\tstart: %p, size: %zu\n", list->chunks[i].start, list->chunks[i].size);
    }
}
