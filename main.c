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
	char *response = cctube_curl_request("https://www.youtube.com/youtubei/v1/player", "Content-Type: application/json", "{\"context\": {\"client\": {\"clientName\": \"VISIONOS\",\"clientVersion\":  \"1.02\"}},\"videoId\": \"dQw4w9WgXcQ\"}");
	cJSON *root = cJSON_Parse(response);
	free(response);
	cJSON *sd = cJSON_GetObjectItem(root, "streamingData");
	cJSON *formats = cJSON_GetObjectItem(sd, "adaptiveFormats");
	cJSON *f;
	cJSON_ArrayForEach(f, formats) {
		cJSON *itag = cJSON_GetObjectItem(f, "itag");
		cJSON *url = cJSON_GetObjectItem(f, "url");
		printf("%d %s\n", itag->valueint, url->valuestring);
	}		
	cJSON_Delete(root);
	cctube_curl_exit();
	return 0;
}
