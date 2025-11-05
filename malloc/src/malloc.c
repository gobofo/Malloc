#include <stddef.h>
#include "bucket.h"
#define TAILLE_MIN 64


struct bucket* bucket = NULL;


static size_t get_upper_two_power(size_t n){

	if(n<TAILLE_MIN)
		return TAILLE_MIN;

	size_t decal = 0;
	while(n>0){
		n=n>>1;
		decal++;
	}
	return 1<<decal;

}

__attribute__((visibility("default"))) void *malloc(size_t size)
{
	size = get_upper_two_power(size);

	struct bucket* right_bucket = get_bucket_of_size_n(bucket, size);
	if(!right_bucket){
		right_bucket = add_bucket(bucket, size);
		bucket = right_bucket;
	}

	size_t n = get_free_block(right_bucket);

	set_block_free(right_bucket, n, 0);

	return get_n_block(right_bucket, n);
}

__attribute__((visibility("default"))) void free(void *ptr)
{if(ptr){}}

__attribute__((visibility("default"))) void *realloc(void *ptr, size_t size)
{
	if(ptr||size){}
	return NULL;
}

__attribute__((visibility("default"))) void *calloc(size_t nmemb, size_t size)
{
	if(nmemb||size){}
	return NULL;
}
