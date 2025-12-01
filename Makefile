# Makefile
all: mancala2

mancala2: mancala2.c mancala.h
	gcc -g -O0 -o mancala2 mancala2.c

clean:
	rm -f mancala2
