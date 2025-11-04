#include "bucket.h"
#include <err.h>


static void *my_get_page(size_t lenght)
{
	if(lenght%4096!=0){
		warnx("my_get_page: lenght have to be a multiple of 4096, got %ld", 
				lenght);
		return NULL;
	}
	void *addr = mmap(NULL, 4096, PROT_READ | PROT_WRITE,
			MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
	if (addr == MAP_FAILED){
		warnx("my_get_page: mmap failed");
		return NULL;
	}
	return addr;
}

struct bucket* add_bucket(size_t bucket* next_bucket, size_t size_block){
	
	struct bucket* bucket = my_get_page(4096);

	if(!bucket)
		return NULL;

	bucket->size_bucket = 4096;
	bucket->size_block = size_block;
	bucket->flags = ~0;
	bucket->next_bucket = next_bucket;
	bucket->data_number = (4096 - sizeof(struct bucket))/block_data;
	
	return bucket;
}

bool is_nblock_free(struct bucket* bucket, size_t n){

	return (bucket->flags>>n)%2;

}

void set_block_free(struct bucket* bucket, size_t n, bool b){

	if(b)
		bucket->flags |= 1<<n;
	else
		bucket->flags &= ~(1<<n);
}

void* get_n_block(struct bucket* bucket, size_t n){

	if(n>bucket->data_number){
		warnx("get_n_block: n out of range, only %ld block, n = %ld", 
				bucket->data_number, n);
		return NULL;
	}

	char* first_block = bucket + sizeof(struct bucket);
	return first_block + n * bucket->size_block;
}

size_t get_free_block(struct bucket* bucket);

struct bucket* get_bucket_of_size_n(size_t bucket* bucket, size_t n);
