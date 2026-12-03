#ifndef CCTUBE_CURL_H
#define CCTUBE_CURL_H

#include <curl/curl.h>

void cctube_curl_init();
void cctube_curl_request(const char *url, const char *header, const char *body);
void cctube_curl_exit();

#endif
