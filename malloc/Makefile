CC = gcc
CPPFLAGS = -D_DEFAULT_SOURCE
CFLAGS = -std=c99 -pedantic -Werror -Wall -Wextra -Wvla -fvisibility=hidden -fPIC
LDFLAGS = -shared -Wl,--no-undefined

SRCS = src/malloc.c src/bucket.c
OBJS = ${SRCS:.c=.o}

library: $(OBJS)
	$(CC) $(LDFLAGS) -o libmalloc.so $(OBJS)

debug: CFLAGS += -g
debug: $(OBJS)
	$(CC) $(LDFLAGS) -o libmalloc.so $(OBJS)

clean:
	$(RM) $(OBJS) libmalloc.so
