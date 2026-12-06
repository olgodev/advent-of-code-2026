CFLAGS = -Wall -Wextra -std=c23 -g -fsanitize=address

build/main: main.c ../common/TextFile.c ../common/TextFile.h
	gcc $(CFLAGS) main.c ../common/TextFile.c -o build/main

run: build/main
	./build/main
