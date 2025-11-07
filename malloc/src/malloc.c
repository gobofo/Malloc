#include <err.h>
#include <pthread.h>
#include <stddef.h>
#include <string.h>

#include "bucket.h"
#define TAILLE_MIN 64

struct global
{
    struct bucket *bucket;
    pthread_mutex_t lock;
};

struct global global = {
    .bucket = NULL,
    .lock = PTHREAD_MUTEX_INITIALIZER,
};

void *page_begin(void *ptr, size_t page_size)
{
    char *ptr2 = ptr;
    return ptr2 - ((size_t)ptr & (page_size - 1));
}

static size_t get_upper_two_power(size_t n)
{
    if (n < TAILLE_MIN)
        return TAILLE_MIN;

    size_t p = TAILLE_MIN;
    while (p < n)
        p <<= 1;
    return p;
}

__attribute__((visibility("default"))) void *malloc(size_t size)
{
    if (size == 0)
        return NULL;

    pthread_mutex_lock(&global.lock);

    size = get_upper_two_power(size);

    struct bucket *right_bucket = get_bucket_of_size_n(global.bucket, size);
    if (!right_bucket || right_bucket->flags == 0)
    {
        right_bucket = add_bucket(global.bucket, size);
        if (!right_bucket)
        {
            pthread_mutex_unlock(&global.lock);
            return NULL;
        }
        global.bucket = right_bucket;
    }

    size_t n = get_free_block(right_bucket);

    set_block_free(right_bucket, n, 0);

    void *return_value = get_n_block(right_bucket, n);

    pthread_mutex_unlock(&global.lock);

    return return_value;
}

__attribute__((visibility("default"))) void free(void *ptr)
{
    if (ptr == NULL)
        return;

    pthread_mutex_lock(&global.lock);

    struct bucket *begin = page_begin(ptr, 4096);
    if (!is_a_bucket(global.bucket, begin))
    {
        //		warnx("you are trying to free a non allocated pointer");

        pthread_mutex_unlock(&global.lock);
        return;
    }
    size_t n = get_block_number(begin, ptr);
    if (is_nblock_free(begin, n))
    {
        pthread_mutex_unlock(&global.lock);
        return;
    }
    set_block_free(begin, n, 1);
    if (is_bucket_free(begin))
        global.bucket = remove_bucket(global.bucket, begin);

    pthread_mutex_unlock(&global.lock);
}

static bool need_to_move(void *ptr, size_t size)
{
    struct bucket *begin = page_begin(ptr, 4096);

    return get_upper_two_power(size) != begin->size_block;
}

__attribute__((visibility("default"))) void *realloc(void *ptr, size_t size)
{
    if (!ptr)
    {
        return malloc(size);
    }
    if (size == 0)
    {
        free(ptr);
        return NULL;
    }
    if (!need_to_move(ptr, size))
    {
        return ptr;
    }

    struct bucket *begin = page_begin(ptr, 4096);
    void *p = malloc(size);
    if (!p)
        return NULL;
    if (size > begin->size_block)
        memcpy(p, ptr, begin->size_block);
    else
        memcpy(p, ptr, size);
    free(ptr);

    return p;
}

__attribute__((visibility("default"))) void *calloc(size_t nmemb, size_t size)
{
    size_t res;
    if (__builtin_mul_overflow(nmemb, size, &res))
    {
        return NULL;
    }
    void *p = malloc(res);
    if (p == NULL)
        return NULL;
    memset(p, 0, res);

    return p;
}
