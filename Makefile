 #
 # CCTube - a YouTube client in C
 # Copyright (C) 2026 kremadev
 #
 # This program is free software: you can redistribute it and/or modify
 # it under the terms of the GNU General Public License version 3.
 #

# CCTube Makefile
# WARNING: The current build is meant for linux only. Windows will come soon once the GUI is done, since Windows users are scared to touch the terminal.
# NOTE: This is a beta version and is not meant for public use even though its public

CC = gcc
WCC = x86_64-w64-mingw32-gcc
CFLAGS = -Wall -Wextra
OUT = cctube
WOUT = wcctube
LDLIBS = -lcurl
LIB = -Ilib

build: main.o curl.o lib/yyjson/yyjson.o
	$(CC) $(CFLAGS) -o $(OUT) $^ $(LDLIBS)

main.o: main.c curl.h
	$(CC) $(LIB) $(CFLAGS) -c -o $@ $<

curl.o: curl.c curl.h
	$(CC) $(LIB) $(CFLAGS) -c -o $@ $<

.PHONY: clean

clean:
	rm -f *.o cctube
