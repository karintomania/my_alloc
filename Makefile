.PHONY: test run uninstall

CFLAGS=-Wall -Wpedantic -Wextra --std=c11

myalloc:
	clang main.c myalloc.c -o myalloc $(CFLAGS)

run: myalloc
	./myalloc;

run-debug:
	rm -f ./debug
	clang main.c myalloc.c -o debug $(CFLAGS) -g
	lldb ./debug

test:
	rm -f ./test
	clang test.c myalloc.c -o test $(CFLAGS)
	./test

debug-test:
	rm -f ./test
	clang test.c myalloc.c -o test $(CFLAGS) -g
	lldb ./test

uninstall:
	rm -f ./myalloc ./test
