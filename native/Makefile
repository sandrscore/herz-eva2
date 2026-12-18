# Run from the repository root with make -f native/Makefile test
.PHONY: test
test:
	mkdir -p build/native
	$(CC) -std=gnu11 -O2 -Wall -Wextra -Werror -DM2CTX -Iinclude \
		src/cpmoney.c native/tests/cpmoney.c -o build/native/cpmoney
	build/native/cpmoney
