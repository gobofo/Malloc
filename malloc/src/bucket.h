#ifndef BUCKET_H
#define BUCKET_H

#include <stdbool.h>
#include <stddef.h>

struct bucket{

	size_t size_bucket;
	size_t size_block;
	long long flags;
	struct bucket* next_bucket;
	size_t data_number;
};

struct bucket* add_bucket(struct bucket* next_bucket, size_t size_block);

bool is_nblock_free(struct bucket* bucket, size_t n);

void set_block_free(struct bucket* bucket, size_t n, bool b);

void* get_n_block(struct bucket* bucket, size_t n);

size_t get_free_block(struct bucket* bucket);

struct bucket* get_bucket_of_size_n(struct bucket* bucket, size_t size_block);


#endif /* ! BUCKET_H */
