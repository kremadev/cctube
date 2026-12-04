#include <stdio.h>
#include <stdlib.h>

#include "curl.h"
#include "cJSON.h"

/* 
 * WARNING: This project is in development
 * NOTE: This is made by an ABSOULUTE IDIOT so do not expect it to be a masterpiece
 * NOTE: But dont worry it wont be like unstable or anything
 */

int main(void) {
	cctube_curl_init();
	Buffer response = cctube_curl_request("https://www.youtube.com/youtubei/v1/player", "Content-Type: application/json", "{\"context\": {\"client\": {\"clientName\": \"VISIONOS\",\"clientVersion\":  \"1.02\"}},\"videoId\": \"dQw4w9WgXcQ\"}");
	cJSON *root = cJSON_Parse(response.data);
	free(response.data);
	cJSON *sd = cJSON_GetObjectItem(root, "streamingData");
	cJSON *formats = cJSON_GetObjectItem(sd, "adaptiveFormats");
	cJSON *f;
	char *url_string;
	size_t video_len;
	cJSON_ArrayForEach(f, formats) {
		cJSON *itag = cJSON_GetObjectItem(f, "itag");
		cJSON *url = cJSON_GetObjectItem(f, "url");
		if (itag->valueint == 137) {
			printf("found 137\n");
			video_len = strtoull(cJSON_GetObjectItem(f, "contentLength")->valuestring, NULL, 10);
			url_string = strdup(url->valuestring);
		}
	}
	cJSON_Delete(root);
	char chunk_url[4096];
	int packets = (video_len + 10485759) / 10485760;
	for (int i = 0; i < packets; i++) {
		size_t start = (size_t)i * 10485760;
		size_t end = start + 10485759;
		snprintf(chunk_url, sizeof chunk_url, "%s&range=%zu-%zu", url_string, start, end);
		Buffer data = cctube_curl_request(chunk_url, "", NULL);
		fwrite(data.data, 1, data.size, stderr);
		free(data.data);
	}
	cctube_curl_exit();
	return 0;
}
