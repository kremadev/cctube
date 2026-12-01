#include <stdio.h>
#include <stdlib.h>

#include <curl/curl.h>

/* 
 * WARNING: This project is in development
 * NOTE: This is made by an ABSOULUTE IDIOT so do not expect it to be a masterpiece
 * NOTE: But dont worry it wont be like unstable or anything
 */

int main(void) {
	curl_global_init(CURL_GLOBAL_DEFAULT);
	CURL *curl = curl_easy_init();
	curl_easy_setopt(curl, CURLOPT_URL, "https://www.youtube.com/youtubei/v1/player");
	curl_easy_setopt(curl, CURLOPT_POSTFIELDS, "{\"context\": {\"client\": {\"clientName\": \"WEB\",\"clientVersion\": \"2.20240101\"}},\"videoId\": \"jNQXAC9IVRw\"}");
	struct curl_slist *h = curl_slist_append(NULL, "Content-Type: application/json");
	curl_easy_setopt(curl, CURLOPT_HTTPHEADER, h);
	curl_easy_perform(curl);
	curl_slist_free_all(h);
	curl_global_cleanup();
	return 0;
}
