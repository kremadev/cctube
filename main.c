/*
 * CCTube - a YouTube client in C
 * Copyright (C) 2026 kremadev
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 3.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <yyjson/yyjson.h>

#include "api.h"

int main(int argc, char **argv) {
	if (argc < 2) return 127;
	Video array[20];
	int size = 20;
	cctube_api_search(argv[1], array, &size);
	for (int i = 0; i < size; i++) {
		printf("--\ntitle: %s\nlink: https://www.youtube.com/watch?v=%s\nchannel: %s\n", array[i].title, array[i].id, array[i].channel);
	}
	return 0;
}
