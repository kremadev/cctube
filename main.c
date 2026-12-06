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

#include "download.h"

int main(void) {
	cctube_download_download("dQw4w9WgXcQ", "vid.mp4", "vid.m4a", "1080p");
	return 0;
}
