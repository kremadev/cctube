#include <stdio.h>
#include <stdlib.h>

#include "curl.h"

/* 
 * WARNING: This project is in development
 * NOTE: This is made by an ABSOULUTE IDIOT so do not expect it to be a masterpiece
 * NOTE: But dont worry it wont be like unstable or anything
 */

int main(void) {
	cctube_curl_init();
	cctube_curl_request("https://www.youtube.com/youtubei/v1/player", "Content-Type: application/json", "{"
														"\"context\": {"
															"\"client\": {"
																"\"clientName\": \"WEB\","
																"\"clientVersion\":  \"2.20240101\""
															"}"
														"},"
														"\"videoId\": \"dQw4w9WgXcQ\""
													  "}");
	cctube_curl_exit();
	return 0;
}
