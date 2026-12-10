/*
 * CCTube - a YouTube client in C
 * Copyright (C) 2026 kremadev
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 3.
 */

#include "curl.h"

CURL *curl;

void cctube_curl_init() {
	curl_global_init(CURL_GLOBAL_DEFAULT);
	curl = curl_easy_init();
}

size_t write_cb(char *ptr, size_t size, size_t nmemb, void *userdata) {
	size_t total = size * nmemb;
	Buffer *r = userdata; 
	char *p = realloc(r->data, r->size + total + 1);
	if (!p) return 0;
	r->data = p;
	memcpy(r->data+r->size, ptr, total);
	r->size += total;
	r->data[r->size] = '\0';
	return total;
}

Buffer cctube_curl_request(const char *url, const char *headers, const char *body) {
	curl_easy_setopt(curl, CURLOPT_URL, url);
	if (body) curl_easy_setopt(curl, CURLOPT_POSTFIELDS, body);
	else curl_easy_setopt(curl, CURLOPT_HTTPGET, 1L);	
	struct curl_slist *h = curl_slist_append(NULL, headers);
	curl_easy_setopt(curl, CURLOPT_HTTPHEADER, h);
	Buffer buf = {NULL, 0};
	curl_easy_setopt(curl, CURLOPT_USERAGENT, "Mozilla/5.0 (Macintosh; Intel Mac OS X 15_7_3) AppleWebKit/605.1.15 (KHTML, like Gecko) Version/26.0 Safari/605.1.15");	
	curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_cb);
	curl_easy_setopt(curl, CURLOPT_WRITEDATA, &buf);
	CURLcode res = curl_easy_perform(curl);
	curl_slist_free_all(h);
	return buf;
}

void cctube_curl_exit() {
	curl_easy_cleanup(curl);
	curl_global_cleanup();
}
