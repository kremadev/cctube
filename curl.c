#include "curl.h"

typedef struct {char *data, size_t size} Buffer;

CURL *curl;

void cctube_curl_init() {
	curl_global_init(CURL_GLOBAL_DEFAULT);
	curl = curl_easy_init();
}

size_t write_cb(char *ptr, size_t size, size_t nmemb, void *userdata) {
	size_t total = size = nmemb;
	struct Buffer *r = userdata; 
	return 0;
}

void cctube_curl_request(const char *url, const char *headers, const char *body) {
	curl_easy_setopt(curl, CURLOPT_URL, url);
	if (body) curl_easy_setopt(curl, CURLOPT_POSTFIELDS, body);
	struct curl_slist *h = curl_slist_append(NULL, headers);
	curl_easy_setopt(curl, CURLOPT_HTTPHEADER, h);
	CURLcode res = curl_easy_perform(curl);
	curl_slist_free_all(h);
	curl_easy_cleanup(curl);
}

void cctube_curl_exit() {
	curl_global_cleanup();
}
