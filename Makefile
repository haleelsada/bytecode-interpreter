CC=gcc
FLAGS=-D_POSIX_C_SOURCE=200809L -std=c11 -Wall -g -Iinclude

all:
	$(CC) $(FLAGS) src/*.c -o mini-shell
	$(CC) $(FLAGS) test/test1.c -o test1
	$(CC) $(FLAGS) test/test2.c -o test2

clean:
	rm -f ./mini-shell ./program.ast ./test1 ./test2 ./out1.txt
