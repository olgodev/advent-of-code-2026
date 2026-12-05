CFLAGS = -Wall -Wextra -std=c23 -g -fsanitize=address

build/main: main.c TextFile.c tools.c TextFile.h tools.h
	gcc $(CFLAGS) main.c TextFile.c tools.c -o build/main

run: build/main
	./build/main
