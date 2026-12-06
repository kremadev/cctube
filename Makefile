
 # CCTube - a YouTube client in C
 # Copyright (C) 2026 kremadev
 #
 # This program is free software: you can redistribute it and/or modify
 # it under the terms of the GNU General Public License version 3.

# CCTube Makefile

CC = gcc
WCC = x86_64-w64-mingw32-gcc
CFLAGS = -Wall -Wextra
LIB = -Ilib
LDLIBS = -lcurl
WLIB = -Ilib/wcurl
WLDLIBS = -Llib/wcurl/lib -l:libcurl.dll.a
LATEST = build/latest
LOUT = $(LATEST)/cctube
WOUT = $(LATEST)/cctube.exe
SRCS = $(wildcard *.c) lib/yyjson/yyjson.c
HDRS = $(wildcard *.h)

LOBJS = $(SRCS:%.c=build/linux/%.o)
WOBJS = $(SRCS:%.c=build/windows/%.o)

ifeq ($(OS),Windows_NT)
build: windows
else
build: linux
endif

.PHONY: build linux windows clean

linux: $(LOUT)
windows: $(WOUT)

$(LOUT): $(LOBJS)
	@mkdir -p $(LATEST)
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

$(WOUT): $(WOBJS)
	@mkdir -p $(LATEST)
	$(WCC) $(CFLAGS) -o $@ $^ $(WLDLIBS)
	cp lib/wcurl/lib/libcurl-x64.dll $(LATEST)/

build/linux/%.o: %.c $(HDRS)
	@mkdir -p $(dir $@)
	$(CC) $(LIB) $(CFLAGS) -c -o $@ $<

build/windows/%.o: %.c $(HDRS)
	@mkdir -p $(dir $@)
	$(WCC) $(LIB) $(WLIB) $(CFLAGS) -c -o $@ $<

clean:
	rm -rf build
