#include <stdio.h>
#include "allocator.h"
#include "heap.h"

int main(void)
{
    // char *root = linear_allocate(26);
    // for (int i = 0; i < 26; i++) {
    //     root[i] = i + 'A';
    // }

    for (int i = 0; i < 10; i++) {
        void *p = linear_allocate(i);
        if (i % 2 == 0) linear_free(p);
    }

    chunk_list_dump(&alloced_chunks);
    chunk_list_dump(&freed_chunks);

    return 0;
}
