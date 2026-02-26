#include "myalloc.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>


char *to_upper_allocated_str(char *in) {
	size_t len = strlen(in);

	// allocate memory for the result string
	char *out = myalloc(sizeof(char) * (len + 1));

	if (out == NULL) {
		printf("myalloc failed to allocate memory\n");
		exit(1);
	}

	for (size_t i = 0; i < len; i++) {
		out[i] = toupper((unsigned char)in[i]);
	}

	out[len] = '\0';

	return out;
}

// small demo code using myalloc
int main(void) {
	char *up = to_upper_allocated_str("string😄!");

	printf("Uppered: %s\n", up);

	assert(strcmp("STRING😄!", up) == 0);

	myfree(up);
}
