# CCTube Makefile
# WARNING: The current build is meant for linux only. Windows will come soon once the GUI is done, since Windows users are scared to touch the terminal.
# NOTE: This is a beta version and is not meant for public use even though its public

CC = gcc
CFLAGS = -Wall -Wextra
OUT = cctube
LDLIBS = -lcurl

build: main.o
	$(CC) $(CFLAGS) $(LDLIBS) -o $(OUT) $^

main.o: main.c
	$(CC) $(CFLAGS) -c -o $@ $^
	
