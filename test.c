#include "myalloc.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>

extern Header *freep;
extern Header base;

/*-----------
Debug & Testing
------------*/

void run_tests(void);

int main(void) {
  run_tests();

  return 0;
}

void print_block(void) {
	if (freep == NULL) {
		printf("Nothing is allcoated yet.\n");
		return;
	}
	Header *p = &base;

	uint8_t count = 0; // avoid infinite loop

	printf("---------------------\n");

	do {
		printf("pointer:%p |", (void *)p);

		for (size_t i = 0; i < p->size; i++) {
			printf("%zd|", i);
		}

		printf("\n");
		p = p->next;

		count ++;
	} while (p != &base && count < 30);

	printf("---------------------\n");
}

// assert the count of free list and the each block size
void assert_free_list(size_t count, size_t *size) {
	Header *p = &base;

	size_t i;
	for (i = 0; i < count; i++, p = p->next) {
		assert(p->size == *(size + i));
	}

	// it circles back to base
	assert(p == &base);
}

size_t size_array[1024];

// Test Scenario 1
// allocate a (will create 128 blocks and allocate 3 of those)
// allocate b (allocate another 3 units)
// free b (free 3 units and combine)
// free a (free 3 units and combine)
void test_1(void) {
	char *a = myalloc(sizeof(char) * 20);

	// allocating minimum units (128) and deduct the memory for a (=3 units)
	size_array[0] = 0;
	size_array[1] = 125;
	assert_free_list(2, size_array);

	char *b = myalloc(sizeof(char) * 20);

	size_array[1] = 122;
	assert_free_list(2, size_array);

	myfree(b);

	size_array[1] = 125;
	assert_free_list(2, size_array);

	myfree(a);

	size_array[1] = 128;
	assert_free_list(2, size_array);
}

// Test Scenario 2
// allocate a (will create 128 blocks and allocate 3 of those)
// allocate b (allocate another 3 units)
// free a (free 3 units and add to the end of the free list)
// free b (free 3 units and combine all blocks)
void test_2(void) {
	char *a = myalloc(sizeof(char) * 20);

	// allocating minimum units (128) and deduct the memory for a (=3 units)
	size_array[0] = 0;
	size_array[1] = 125;
	assert_free_list(2, size_array);

	char *b = myalloc(sizeof(char) * 20);

	size_array[1] = 122;
	assert_free_list(2, size_array);

	myfree(a);

	size_array[2] = 3; // freed memory added to the list
	assert_free_list(3, size_array);

	myfree(b);

	size_array[1] = 128;
	assert_free_list(2, size_array);
}

// Test Scenario 3
// allocate a > 128 units (will big enough block and allocate)
// allocate b > 128 units (allocate another big blocks)
// free a
// free b
// allocate c: a > c > 128 units (reuse the block for a)
// free c
void test_3(void) {
	Header *a = myalloc(sizeof(Header) * 200);

	// free list should be empty as
	// it allocates all of the acquired free memory
	size_array[0] = 0;
	assert_free_list(1, size_array);

	Header *b = myalloc(sizeof(Header) * 300);

	assert_free_list(1, size_array);

	myfree(a);

	size_array[1] = 201; // freed memory added to the list
	assert_free_list(2, size_array);

	myfree(b);

	size_array[2] = 301;
	assert_free_list(3, size_array);

	Header *c = myalloc(sizeof(Header) * 100);

	size_array[1] = 100;
	assert_free_list(3, size_array);

	myfree(c);

	size_array[1] = 201;
	assert_free_list(3, size_array);
}


#define RUN_TEST(test)      \
  test();                   \
  printf(#test" passed!\n"); \
  freep = NULL; // reset free list

void run_tests(void) {
  printf("\n+----Tests started!----+\n\n");

	RUN_TEST(test_1);

	RUN_TEST(test_2);

	RUN_TEST(test_3);

  printf("\n");
  printf("+-------------------+\n");
  printf("| All tests passed! |\n");
  printf("+-------------------+\n");
}
