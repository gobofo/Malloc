#ifndef BUCKET_H
#define BUCKET_H

#include <stdbool.h>
#include <stddef.h>

struct bucket{

	size_t size_bucket;
	size_t size_block;
	double long flags;
	struct bucket* next_bucket;
	size_t data_number;
};

struct bucket* add_bucket(size_t bucket* next_bucket, size_t size_block);

bool is_nblock_free(struct bucket* bucket, size_t n);

void set_block_free(struct bucket* bucket, size_t n, bool b);

void* get_n_block(struct bucket* bucket, size_t n);

size_t get_free_block(struct bucket* bucket);

struct bucket* get_bucket_of_size_n(size_t bucket* bucket, size_t n);


#endif /* ! BUCKET_H */
