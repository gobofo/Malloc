include "page_begin.h"

    void *
    page_begin(void *ptr, size_t page_size)
{
    char *ptr2 = ptr;
    return ptr2 - ((size_t)ptr & (page_size - 1));
}
