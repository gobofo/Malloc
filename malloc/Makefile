CC = gcc
CPPFLAGS = -D_DEFAULT_SOURCE
CFLAGS = -std=c99 -pedantic -Werror -Wall -Wextra -Wvla -fvisibility=hidden -fPIC
LDFLAGS = -shared -Wl,--no-undefined
LDLIBS= -lcriterion

SRCS = src/malloc.c src/bucket.c
OBJS = ${SRCS:.c=.o}

library: $(OBJS)
	$(CC) $(LDFLAGS) -o libmalloc.so $(OBJS)

debug: CFLAGS += -g
debug: $(OBJS)
	$(CC) $(LDFLAGS) -o libmalloc.so $(OBJS)

check: testsuite
	LD_PRELOAD=./libmalloc.so ./testsuite

testsuite: tests/tests.o
	$(CC) -o $@ $^ $(LDLIBS)

clean:
	$(RM) $(OBJS) libmalloc.so testsuite tests/tests.o
