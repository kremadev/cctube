# CCTube Makefile
# WARNING: The current build is meant for linux only. Windows will come soon once the GUI is done, since Windows users are scared to touch the terminal.
# NOTE: This is a beta version and is not meant for public use even though its public

CC = gcc
CFLAGS = -Wall -Wextra
OUT = cctube
LDLIBS = -lcurl

build: main.o curl.o cJSON.o
	$(CC) $(CFLAGS) -o $(OUT) $^ $(LDLIBS)

main.o: main.c curl.h
	$(CC) $(CFLAGS) -c -o $@ $<

curl.o: curl.c curl.h
	$(CC) $(CFLAGS) -c -o $@ $<

cJSON.o: cJSON.c cJSON.h
	$(CC) $(CFLAGS) -c -o $@ $<
