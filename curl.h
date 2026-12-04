#ifndef CCTUBE_CURL_H
#define CCTUBE_CURL_H

#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

typedef struct {
	char *data;
	size_t size;
} Buffer;

void cctube_curl_init();
Buffer cctube_curl_request(const char *url, const char *header, const char *body);
void cctube_curl_exit();

#endif
