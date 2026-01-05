all: hexdump

hexdump: main.c
	gcc -o hexdump main.c

clean:
	rm hexdump
