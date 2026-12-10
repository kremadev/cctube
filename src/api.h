
/*
 * CCTube - a YouTube client in C
 * Copyright (C) 2026 kremadev
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 3.
 */

#ifndef CCTUBE_API_H
#define CCTUBE_API_H

#include <curl/curl.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "curl.h"
#include <yyjson/yyjson.h>

typedef struct {
	char id[12];
	char title[256];
	char channel[128];
	char views[64];
	char length[16];
	char published[64];
	char desc[512];
	char thumb[512];
	char pfp[512];
	Buffer thumb_data;
	Buffer pfp_data;
} Video;

void cctube_api_download(const char *videoId, const char *videoOutput, const char *audioOutput, const char *quality);
void cctube_api_next(const char *videoId, Video *related, int *rmax, char *desc, size_t desc_size);
void cctube_api_search(const char *query, Video *array, int *amax);

#endif
