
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
LLIB = $(shell pkg-config --cflags gtk4 mpv)
LDLIBS = -lcurl $(shell pkg-config --libs gtk4 mpv egl gl)
WGTK = lib/wgtk/ucrt64
WGTK_STAMP = lib/wgtk/.done
WPKG = PKG_CONFIG_LIBDIR=$(WGTK)/lib/pkgconfig:$(WGTK)/share/pkgconfig pkg-config --define-prefix
WLIB = -Ilib/wcurl $(shell $(WPKG) --cflags gtk4 mpv)
WLDLIBS = -Llib/wcurl/lib -l:libcurl.dll.a $(shell $(WPKG) --libs gtk4 mpv)
LATEST = build/latest
LOUT = $(LATEST)/cctube
WOUT = $(LATEST)/cctube.exe
YTDLP = ytdlp/ytdlp.exe
YTDLP_URL = https://github.com/yt-dlp/yt-dlp/releases/latest/download/yt-dlp.exe
SRCS = $(wildcard src/*.c) lib/yyjson/yyjson.c
HDRS = $(wildcard src/*.h)

LOBJS = $(SRCS:%.c=build/linux/%.o)
WOBJS = $(SRCS:%.c=build/windows/%.o)

ifeq ($(OS),Windows_NT)
build: windows
run: wrun
else
build: linux
run: lrun
endif

.PHONY: run build linux windows clean lwrun wrun lrun

linux: $(LOUT)
windows: $(WOUT)

$(LOUT): $(LOBJS)
	@mkdir -p $(LATEST)	
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

$(WOUT): $(WOBJS) | $(YTDLP)
	@mkdir -p $(LATEST)
	$(WCC) $(CFLAGS) -o $@ $^ $(WLDLIBS)
	cp $(WGTK)/bin/*.dll lib/wcurl/lib/libcurl-x64.dll $(LATEST)/
	cp $(YTDLP) $(LATEST)/ytdlp.exe
	cp $(YTDLP) $(LATEST)/ytdlp
	@mkdir -p $(LATEST)/share/glib-2.0 $(LATEST)/share/icons $(LATEST)/lib
	cp -r $(WGTK)/share/glib-2.0/schemas $(LATEST)/share/glib-2.0/
	cp -r $(WGTK)/share/icons/. $(LATEST)/share/icons/
	cp -r $(WGTK)/lib/gdk-pixbuf-2.0 $(LATEST)/lib/

build/linux/%.o: %.c $(HDRS)
	@mkdir -p $(dir $@)
	$(CC) $(LIB) $(LLIB) $(CFLAGS) -c -o $@ $<

# ui.c embeds the stylesheet, ui and logo
build/linux/ui.o build/windows/ui.o: assets/*

# Downloads GTK4 and libmpv for Windows on the first Windows build
$(WGTK_STAMP): tools/get-wgtk.py
	python3 -I $<
	@touch $@

# Downloads yt-dlp for Windows on the first Windows build (Linux uses the system one)
$(YTDLP):
	@mkdir -p $(dir $@)
	curl -L --fail -o $@ $(YTDLP_URL)

build/windows/%.o: %.c $(HDRS) | $(WGTK_STAMP)
	@mkdir -p $(dir $@)
	$(WCC) $(LIB) $(WLIB) $(CFLAGS) -c -o $@ $<

clean:
	rm -rf build

lrun:
	$(MAKE) linux
	build/latest/cctube

wrun:
	$(MAKE) windows
	build/latest/cctube.exe

lwrun:
	$(MAKE) windows
	wine build/latest/cctube.exe
