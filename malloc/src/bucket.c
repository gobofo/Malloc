#include "bucket.h"

#include <err.h>
#include <sys/mman.h>

static void *my_get_page(size_t lenght)
{
    if (lenght % 4096 != 0)
    {
        warnx("my_get_page: lenght have to be a multiple of 4096, got %ld",
              lenght);
        return NULL;
    }
    void *addr = mmap(NULL, lenght, PROT_READ | PROT_WRITE,
                      MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (addr == MAP_FAILED)
    {
        warnx("my_get_page: mmap failed");
        return NULL;
    }
    return addr;
}

struct bucket *add_bucket(struct bucket *next_bucket, size_t size_block)
{
    size_t taille = 4096;

    while (taille < size_block + sizeof(struct bucket))
        taille *= 2;

    struct bucket *bucket = my_get_page(taille);

    if (!bucket)
        return NULL;

    bucket->size_bucket = taille;
    bucket->size_block = size_block;
    bucket->next_bucket = next_bucket;
    bucket->data_number = (taille - sizeof(struct bucket)) / bucket->size_block;
    bucket->flags = 1;
    for (size_t i = 1; i < bucket->data_number; i++)
    {
        bucket->flags = (bucket->flags << 1) + 1;
    }
    return bucket;
}

bool is_nblock_free(struct bucket *bucket, size_t n)
{
    return (bucket->flags >> n) % 2;
}

void set_block_free(struct bucket *bucket, size_t n, bool b)
{
    if (b)
        bucket->flags |= 1 << n;
    else
        bucket->flags &= ~(1 << n);
}

void *get_n_block(struct bucket *bucket, size_t n)
{
    if (n >= bucket->data_number)
    {
        warnx("get_n_block: n out of range, only %ld block, n = %ld",
              bucket->data_number, n);
        return NULL;
    }

    char *first_block =
        (char *)bucket + sizeof(struct bucket) + sizeof(struct bucket) % 16;
    return first_block + n * bucket->size_block;
}

size_t get_free_block(struct bucket *bucket)
{
    size_t n = 0;
    while (!is_nblock_free(bucket, n))
    {
        n++;
        if (n == bucket->data_number)
            return n;
    }
    return n;
}

struct bucket *get_bucket_of_size_n(struct bucket *bucket, size_t size_block)
{
    if (!bucket)
        return NULL;
    if (bucket->size_block == size_block)
        return bucket;
    return get_bucket_of_size_n(bucket->next_bucket, size_block);
}

bool is_a_bucket(struct bucket *bucket, void *p)
{
    if (!bucket)
        return false;
    if (bucket == p)
        return true;
    return is_a_bucket(bucket->next_bucket, p);
}

size_t get_block_number(struct bucket *bucket, char *ptr)
{
    char *first_block = (char *)bucket + sizeof(struct bucket) + 16
        - sizeof(struct bucket) % 16;
    return (ptr - first_block) / bucket->size_block;
}

bool is_bucket_free(struct bucket *bucket)
{
    long long all_free = 1;
    for (size_t i = 1; i < bucket->data_number; i++)
    {
        all_free = (all_free << 1) + 1;
    }

    return all_free == bucket->flags;
}

struct bucket *remove_bucket(struct bucket *bucket,
                             struct bucket *bucket_to_remove)
{
    if (!bucket)
        return NULL;

    if (bucket == bucket_to_remove)
    {
        struct bucket *next = bucket->next_bucket;
        munmap(bucket, bucket->size_bucket);
        return next;
    }

    bucket->next_bucket = remove_bucket(bucket->next_bucket, bucket_to_remove);
    return bucket;
}
