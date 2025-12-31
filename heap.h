#ifndef _HEAP_H
#define _HEAP_H

#include <stddef.h>

#define HEAP_CAP (640000)
#define CHUNK_LIST_CAP (1024)

#define UNIMPLEMENTED() do { assert(0 && "not implemented"); } while (0)

typedef struct {
    char *start;
    size_t size;
} Chunk;

typedef struct {
    size_t count;
    Chunk chunks[CHUNK_LIST_CAP];
} Chunk_List;

extern char heap[HEAP_CAP];
extern size_t heap_size;

extern Chunk_List alloced_chunks;
extern Chunk_List freed_chunks;

int chunk_start_compar(const void *a, const void *b);
int chunk_list_find(const Chunk_List *list, void *ptr);
void chunk_list_remove(Chunk_List *list, size_t index);
void chunk_list_insert(Chunk_List *list, void *ptr, size_t size);
void chunk_list_dump(const Chunk_List *list);

#endif
