#include <criterion/criterion.h>
#include <criterion/new/assert.h>
#include <criterion/redirect.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// malloc
Test(malloc, simple_test)
{
    void *p = malloc(5);
    cr_assert(p != NULL);
    free(p);
}

Test(malloc, acces_value)
{
    char *p = malloc(5);
    *p = 65;
    cr_assert(p[0] == 65);
    free(p);
}

Test(malloc, double_malloc)
{
    void *p1 = malloc(1);
    void *p2 = malloc(1);
    cr_assert(p1 != NULL);
    cr_assert(p2 != NULL);
    cr_assert(p1 != p2);
    free(p1);
    free(p2);
}

Test(malloc, 1000_little_malloc)
{
    for (size_t i = 0; i < 1000; i++)
    {
        void *p = malloc(1);
        cr_assert(p != NULL);
        free(p);
    }
}

Test(malloc, big_malloc)
{
    void *p = malloc(4096);
    cr_assert(p != NULL);
    free(p);
}

Test(malloc, big_acces_value)
{
    char *p = malloc(4096);
    cr_assert(p != NULL);
    *p = 65;
    cr_assert(p[0] == 65);
    free(p);
}

Test(malloc, big_access_last_value)
{
    char *p = malloc(4096);
    cr_assert(p != NULL);
    *(p + 4095) = 65;
    cr_assert(p[4095] == 65);
    free(p);
}

Test(malloc, 100_big_malloc)
{
    for (size_t i = 0; i < 100; i++)
    {
        void *p = malloc(4096);
        cr_assert(p != NULL);
        free(p);
    }
}

Test(malloc, really_big_malloc)
{
    void *p = malloc(100000);
    cr_assert(p != NULL);
    free(p);
}

Test(malloc, alternating_malloc_free_stress)
{
    for (size_t i = 1; i <= 5000; ++i)
    {
        size_t sz = (i % 128) + 1;
        char *p = malloc(sz);
        cr_assert(p != NULL);
        p[0] = i;
        char itest = i;
        cr_assert(p[0] == itest);
        free(p);
    }
}

Test(malloc, many_distinct_blocks_non_equal)
{
    void *ptrs[128];
    for (size_t i = 0; i < 128; ++i)
    {
        ptrs[i] = malloc(32);
        cr_assert(ptrs[i] != NULL);
        for (size_t j = 0; j < i; ++j)
            cr_assert(ptrs[i] != ptrs[j]);
    }
    for (size_t i = 0; i < 128; ++i)
        free(ptrs[i]);
}

Test(malloc, write_full_small_block)
{
    size_t n = 64;
    unsigned char *p = malloc(n);
    cr_assert(p != NULL);
    for (size_t i = 0; i < n; ++i)
        p[i] = i;
    for (size_t i = 0; i < n; ++i)
        cr_assert(p[i] == i);
    free(p);
}

// free
Test(free, free_null_is_noop)
{
    free(NULL);
    cr_assert(1);
}

Test(free, free_after_malloc)
{
    void *p = malloc(256);
    cr_assert(p != NULL);
    free(p);
    cr_assert(1);
}

Test(free, free_many_in_reverse_order)
{
    void *ptrs[256];
    for (size_t i = 0; i < 256; ++i)
    {
        ptrs[i] = malloc(16);
        cr_assert(ptrs[i] != NULL);
    }
    for (size_t i = 256; i-- > 0;)
        free(ptrs[i]);
    cr_assert(1);
}

// calloc
Test(calloc, simple_zero_init)
{
    size_t n = 100;
    unsigned char *p = calloc(n, sizeof(unsigned char));
    cr_assert(p != NULL);
    for (size_t i = 0; i < n; ++i)
        cr_assert(p[i] == 0);
    free(p);
}

Test(calloc, big_zero_init_last_byte)
{
    size_t n = 4096;
    unsigned char *p = calloc(n, 1);
    cr_assert(p != NULL);
    cr_assert(p[0] == 0);
    cr_assert(p[n - 1] == 0);
    free(p);
}

Test(calloc, write_after_zero_init)
{
    size_t n = 128;
    unsigned char *p = calloc(n, 1);
    cr_assert(p != NULL);
    for (size_t i = 0; i < n; ++i)
        cr_assert(p[i] == 0);
    p[0] = 42;
    p[n - 1] = 99;
    cr_assert(p[0] == 42);
    cr_assert(p[n - 1] == 99);
    free(p);
}

Test(calloc, many_small_callocs)
{
    for (size_t i = 0; i < 1000; ++i)
    {
        unsigned char *p = calloc(4, 1);
        cr_assert(p != NULL);
        for (size_t j = 0; j < 4; ++j)
            cr_assert(p[j] == 0);
        free(p);
    }
}

// realloc
Test(realloc, realloc_null_behaves_like_malloc)
{
    size_t n = 64;
    unsigned char *p = realloc(NULL, n);
    cr_assert(p != NULL);
    p[0] = 1;
    p[n - 1] = 2;
    cr_assert(p[0] == 1);
    cr_assert(p[n - 1] == 2);
    free(p);
}

Test(realloc, grow_preserves_content)
{
    size_t n1 = 64, n2 = 256;
    unsigned char *p = malloc(n1);
    cr_assert(p != NULL);
    for (size_t i = 0; i < n1; ++i)
        p[i] = i + 1;
    unsigned char *q = realloc(p, n2);
    cr_assert(q != NULL);
    for (size_t i = 0; i < n1; ++i)
        cr_assert(q[i] == i + 1);
    q[n2 - 1] = 123;
    cr_assert(q[n2 - 1] == 123);
    free(q);
}

Test(realloc, shrink_preserves_prefix)
{
    size_t n1 = 256, n2 = 64;
    unsigned char *p = malloc(n1);
    cr_assert(p != NULL);
    for (size_t i = 0; i < n1; ++i)
        p[i] = i;
    unsigned char *q = realloc(p, n2);
    cr_assert(q != NULL);
    for (size_t i = 0; i < n2; ++i)
        cr_assert(q[i] == i);
    free(q);
}

Test(realloc, grow_and_write_last_byte)
{
    size_t n1 = 32, n2 = 4096;
    unsigned char *p = malloc(n1);
    cr_assert(p != NULL);
    p[0] = 7;
    unsigned char *q = realloc(p, n2);
    cr_assert(q != NULL);
    cr_assert(q[0] == 7);
    q[n2 - 1] = 77;
    cr_assert(q[n2 - 1] == 77);
    free(q);
}

Test(realloc, preserve_middle_region_when_growing)
{
    size_t n1 = 200, n2 = 400;
    unsigned char *p = malloc(n1);
    cr_assert(p != NULL);
    for (size_t i = 0; i < n1; ++i)
        p[i] = i;
    unsigned char *q = realloc(p, n2);
    cr_assert(q != NULL);
    for (size_t i = 50; i < 150; ++i)
        cr_assert(q[i] == i);
    free(q);
}

Test(realloc, new_pointer)
{
    void *p1 = malloc(1);
    void *p2 = realloc(p1, 3);

    cr_assert(p1 == p2);

    free(p2);
}
Test(realloc, new_pointer2)
{
    void *p1 = malloc(64);
    void *p2 = realloc(p1, 65);

    cr_assert(p1 != p2);

    free(p2);
}

Test(realloc, new_pointer3)
{
    void *p1 = malloc(65);
    void *p2 = realloc(p1, 64);

    cr_assert(p1 != p2);

    free(p2);
}

Test(realloc, new_pointer4)
{
    void *p1 = malloc(66);
    void *p2 = realloc(p1, 65);

    cr_assert(p1 == p2);

    free(p2);
}

// memory
Test(memory, inter_malloc_free_realloc)
{
    void *a = malloc(64);
    void *b = malloc(128);
    void *c = malloc(32);
    cr_assert(a != NULL);
    cr_assert(b != NULL);
    cr_assert(c != NULL);
    free(b);
    a = realloc(a, 256);
    cr_assert(a != NULL);
    void *d = malloc(64);
    cr_assert(d != NULL);
    free(c);
    free(d);
    free(a);
}

Test(memory, allocate_array_of_struct_like_pattern)
{
    size_t count = 50;
    size_t elem_sz = 16;
    unsigned char *base = malloc(count * elem_sz);
    cr_assert(base != NULL);
    for (size_t i = 0; i < count; ++i)
    {
        unsigned char *e = base + i * elem_sz;
        e[0] = i;
        e[elem_sz - 1] = i + 1;
    }
    for (size_t i = 0; i < count; ++i)
    {
        unsigned char *e = base + i * elem_sz;
        cr_assert(e[0] == i);
        cr_assert(e[elem_sz - 1] == i + 1);
    }
    free(base);
}
