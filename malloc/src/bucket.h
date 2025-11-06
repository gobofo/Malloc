#ifndef BUCKET_H
#define BUCKET_H

#include <stdbool.h>
#include <stddef.h>

struct bucket
{
    size_t size_bucket;
    size_t size_block;
    long long flags;
    struct bucket *next_bucket;
    size_t data_number;
};

struct bucket *add_bucket(struct bucket *next_bucket, size_t size_block);

bool is_nblock_free(struct bucket *bucket, size_t n);

void set_block_free(struct bucket *bucket, size_t n, bool b);

void *get_n_block(struct bucket *bucket, size_t n);

size_t get_free_block(struct bucket *bucket);

struct bucket *get_bucket_of_size_n(struct bucket *bucket, size_t size_block);

bool is_a_bucket(struct bucket *bucket, void *p);

size_t get_block_number(struct bucket *bucket, char *ptr);

bool is_bucket_free(struct bucket *bucket);

struct bucket *remove_bucket(struct bucket *bucket,
                             struct bucket *bucket_to_remove);

#endif /* ! BUCKET_H */
