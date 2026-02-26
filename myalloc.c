/*------------------------------------------------------------
This is  my attempt to implement a malloc function.
Mostly following K&R book, but the detail of
the implementation may be different.
------------------------------------------------------------*/

#include "myalloc.h"

#include <stdint.h>
#include <stdlib.h>
#include <sys/mman.h>

#define MIN_SIZE 128

Header *freep = NULL; // start of the list

Header base;

static Header *morecore(size_t nunits);

static size_t convert_byte_to_units(size_t nbytes) {
	// nunit is the minimum multiplication of sizeof(Header) to exceed nbytes
	return (nbytes + sizeof(Header) - 1) / sizeof(Header);
}

void *myalloc(size_t nbytes) {
	Header *p, *prev;

	// +1 is for the space to store header
	size_t nunits = convert_byte_to_units(nbytes) + 1;

	if (freep == NULL) { //initial call
		base.size = 0;
		base.next = &base;
		freep = &base;
	}

	p = prev = freep;

	// iterate the free list
	while (1) {
		// found a big enough block
		if (p->size >= nunits) {
			if (p->size == nunits) {
				prev->next = p->next;
			}else {
				p->size = p->size - nunits;
				p = p + p->size;
				p->size = nunits;
			}

			// start next search from prev block
			freep = prev;
			// plus one for header
			return p+1;
		}

		if (p->next == freep) { // checked all available blocks
			// can't find a big enough block
			p = (Header *) morecore(nunits);
			if (p == NULL) return NULL; // failed to allocate
			continue;
		}

		prev = p;
		p = p->next;
	}

	return NULL;
}


static Header *morecore(size_t nunits) {
		// get chunk
		nunits = (nunits > MIN_SIZE) ? nunits : MIN_SIZE;

		Header *p = (Header *) mmap(NULL, nunits * sizeof(Header), PROT_READ|PROT_WRITE, MAP_ANONYMOUS|MAP_PRIVATE, -1, 0);

		if (p == MAP_FAILED) return NULL;

		p->size = nunits;

		// add the new space to the end of the list
		myfree(p+1);

		return p;
}

void myfree(void *ptr) {
	Header *p;
	Header *ptr_header = (Header *)ptr - 1;

	p = freep;

	// find where to insert the freed memory in the free list
	while(1) {
		if (p < ptr_header && ptr_header < p->next) {
			break;
		}

		if (
			p->next <= p // p reached the end of list
	    && (ptr_header < p->next || p < ptr_header) // ptr_header is before/after the start/end of list
		) {
			break;
		}
		p = p->next;
	}

	// handle upper bound
	if (ptr_header + ptr_header->size == p->next) {
		ptr_header->size += p->next->size;
		ptr_header->next = p->next->next;
	} else {
		ptr_header->next = p->next;
	}

	// handle lower bound
	if (p + p->size == ptr_header) {
		p->size += ptr_header->size;
		p->next = ptr_header->next;
	} else {
		p->next = ptr_header;
	}

	freep = p;
}
