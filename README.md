# Malloc

A custom implementation of `malloc`, `free`, `realloc`, and `calloc` in C, built as a shared library (`libmalloc.so`) that can be preloaded to replace the system allocator.

## How it works

Memory is managed through **buckets** — page-aligned blocks (4096 bytes) obtained via `mmap`. Each bucket stores fixed-size blocks whose size is always a power of two (minimum 64 bytes). A bitmask (`flags`) tracks which blocks are free or in use.

- `malloc(size)` rounds `size` up to the next power of two, finds or creates a matching bucket, and returns a free block.
- `free(ptr)` locates the bucket from the pointer's page address and marks the block as free. If the bucket becomes fully free, it is unmapped.
- `realloc(ptr, size)` resizes in-place if the block size is unchanged, otherwise allocates a new block and copies the data.
- `calloc(nmemb, size)` allocates zeroed memory with overflow protection.

Thread safety is ensured with a global `pthread_mutex`.

## Build

```sh
cd malloc
make          # builds libmalloc.so
make debug    # builds with -g
make check    # runs the test suite
make clean
```

## Usage

```sh
LD_PRELOAD=./malloc/libmalloc.so <any_program>
```

## Project structure

```
malloc/
├── src/
│   ├── malloc.c     # malloc, free, realloc, calloc
│   ├── bucket.c     # bucket management (mmap, flags, block access)
│   └── bucket.h
├── tests/
│   └── tests.c      # Criterion test suite
└── Makefile
page_begin/          # helper to compute page-aligned base address
```
