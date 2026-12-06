#include "download.h"

void cctube_download_download(const char *videoId, const char *videoOutput, const char *audioOutput, const char *quality) {
	cctube_curl_init();
	char json[256];
	snprintf(json, 256, "{\"context\":"
			    "{\"client\":"
			    "{\"clientName\":"
			    "\"VISIONOS\""
			    ",\"clientVersion\":"
			    " \"1.02\"}},"
			    "\"videoId\":"
			    "\"%s\"}", videoId);
	Buffer response = cctube_curl_request("https://www.youtube.com/youtubei/v1/player", "Content-Type: application/json", json);	
	yyjson_doc *doc = yyjson_read(response.data, response.size, 0);
	yyjson_val *root = yyjson_doc_get_root(doc);
	if (strcmp(yyjson_get_str(yyjson_ptr_get(root, "/playabilityStatus/status")), "OK")) {
		printf("Sorry, this video isnt accessible. We will add yt-dlp fallback later.\n");
		exit(0);
	}
	yyjson_val *formats = yyjson_ptr_get(root, "/streamingData/adaptiveFormats");
	size_t i, max;
	yyjson_val *f;
	char url_string[4096];
	char audio_string[4096];
	size_t video_len;
	size_t audio_len;
	int best_bitrate = 0;
	yyjson_arr_foreach(formats, i, max, f) {
		char *mimeType = yyjson_get_str(yyjson_obj_get(f, "mimeType"));
		if (!strncmp(mimeType, "video/mp4", 9) && !strcmp(yyjson_get_str(yyjson_obj_get(f, "qualityLabel")), quality)) {
			snprintf(url_string, sizeof url_string, "%s", yyjson_get_str(yyjson_obj_get(f, "url")));
			video_len = strtoull(yyjson_get_str(yyjson_obj_get(f, "contentLength")), NULL, 10);
		}
		if (!strncmp(mimeType, "audio/mp4", 9) && !strcmp(yyjson_get_str(yyjson_obj_get(f, "audioQuality")), "AUDIO_QUALITY_MEDIUM")) {
			int br = yyjson_get_int(yyjson_obj_get(f, "bitrate"));
			if (br > best_bitrate) {
				best_bitrate = br;
				snprintf(audio_string, sizeof audio_string, "%s", yyjson_get_str(yyjson_obj_get(f, "url")));
				audio_len = strtoull(yyjson_get_str(yyjson_obj_get(f, "contentLength")), NULL, 10);
			}
		}
	}
	yyjson_doc_free(doc);
	free(response.data);
	char chunk_url[4096];
	int packets = (video_len + 10485759) / 10485760;
	int audio_packets = (audio_len + 10485759) / 10485760;
	FILE *file = fopen(videoOutput, "w");
	for (int i = 0; i < packets; i++) {
		size_t start = (size_t)i * 10485760;
		size_t end = start + 10485759;
		snprintf(chunk_url, sizeof chunk_url, "%s&range=%zu-%zu", url_string, start, end);
		Buffer data = cctube_curl_request(chunk_url, "", NULL);
		fwrite(data.data, 1, data.size, file);
		free(data.data);
	}
	fclose(file);
	file = fopen(audioOutput, "w");
	for (int i = 0; i < audio_packets; i++) {
		size_t start = (size_t)i * 10485760;
		size_t end = start + 10485759;
		snprintf(chunk_url, sizeof chunk_url, "%s&range=%zu-%zu", audio_string, start, end);
		Buffer data = cctube_curl_request(chunk_url, "", NULL);
		fwrite(data.data, 1, data.size, file);
		free(data.data);
	}
}
