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

#include "curl.h"
#include <yyjson/yyjson.h>

int main(void) {
	cctube_curl_init();
	char *json = "{\"context\": {\"client\": {\"clientName\": \"VISIONOS\",\"clientVersion\":  \"1.02\"}},\"videoId\": \"dQw4w9WgXcQ\"}";
	Buffer response = cctube_curl_request("https://www.youtube.com/youtubei/v1/player", "Content-Type: application/json", json);	
	yyjson_doc *doc = yyjson_read(response.data, response.size, 0);
	yyjson_val *root = yyjson_doc_get_root(doc);
	if (strcmp(yyjson_get_str(yyjson_ptr_get(root, "/playabilityStatus/status")), "OK")) {
		printf("Sorry, this video isnt accessible. We will add yt-dlp fallback later.\n");
		return 0;
	}
	yyjson_val *formats = yyjson_ptr_get(root, "/streamingData/adaptiveFormats");
	size_t i, max;
	yyjson_val *f;
	char url_string[4096];
	size_t video_len;
	fprintf(stderr, "\033[31mTitle\033[0m: %s\n", yyjson_get_str(yyjson_ptr_get(root, "/videoDetails/title")));
	yyjson_arr_foreach(formats, i, max, f) {
		char *mimeType = yyjson_get_str(yyjson_obj_get(f, "mimeType"));
		if (!strncmp(mimeType, "video/mp4", 9)) {
			fprintf(stderr, "\033[34mQuality\033[0m: %s\n", yyjson_get_str(yyjson_obj_get(f, "qualityLabel")));
			snprintf(url_string, sizeof url_string, "%s", yyjson_get_str(yyjson_obj_get(f, "url")));
			video_len = strtoull(yyjson_get_str(yyjson_obj_get(f, "contentLength")), NULL, 10);
			break;
		}
	}
	yyjson_doc_free(doc);
	free(response.data);
	char chunk_url[4096];
	int packets = (video_len + 10485759) / 10485760;
	for (int i = 0; i < packets; i++) {
		size_t start = (size_t)i * 10485760;
		size_t end = start + 10485759;
		snprintf(chunk_url, sizeof chunk_url, "%s&range=%zu-%zu", url_string, start, end);
		Buffer data = cctube_curl_request(chunk_url, "", NULL);
		fwrite(data.data, 1, data.size, stdout);
		free(data.data);
	}
	cctube_curl_exit();
	return 0;
}
