#include <criterion/criterion.h>
#include <criterion/new/assert.h>
#include <criterion/redirect.h>
#include <stdio.h>
#include <stdlib.h>

/*
Test(malloc, print_simple)
{
    cr_redirect_stdout();

    char *arg = "ceci est un string\n";
    char *expected = "ceci est un string\n";

    tinyprintf(arg);
    fflush(NULL);

    cr_assert_stdout_eq_str(expected);
}
*/

Test(malloc, simple_test)
{
	void* p = malloc(5);

	cr_assert(p!=NULL);
}
Test(malloc, acces_value)
{
	char* p = malloc(5);
	*p = 65;

	cr_assert(p[0]==65);
}

Test(malloc, double_malloc)
{
	void* p1 = malloc(1);
	void* p2 = malloc(1);

	cr_assert(p1!=p2);
}

Test(malloc, 1000_little_malloc)
{
	for(size_t i = 0; i<1000; i++){
	
		void* p = malloc(1);
		cr_assert(p!=NULL);
	}
}
Test(malloc, big_malloc)
{
	void* p = malloc(4096);

	cr_assert(p!=NULL);
}
Test(malloc, big_acces_value)
{
	char* p = malloc(4096);
	*p = 65;
	cr_assert(p[0] == 65);
}
Test(malloc, big_access_last_value)
{
	char* p = malloc(4096);
	*(p+4095) = 65;
	cr_assert(p[4095] == 65);
}
Test(malloc, 100_big_malloc)
{

	for(size_t i = 0; i<100; i++){
	 
		void* p = malloc(4096);
		cr_assert(p!=NULL);
	}
}
Test(malloc, really_big_malloc)
{
	void* p = malloc(100000);

	cr_assert(p!=NULL);
}
