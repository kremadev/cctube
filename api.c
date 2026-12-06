#include "api.h"

void cctube_api_download(const char *videoId, const char *videoOutput, const char *audioOutput, const char *quality) {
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
		if (!strncmp(mimeType, "audio/mp4", 9)) {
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
	FILE *file = fopen(videoOutput, "wb");
	for (int i = 0; i < packets; i++) {
		size_t start = (size_t)i * 10485760;
		size_t end = start + 10485759;
		snprintf(chunk_url, sizeof chunk_url, "%s&range=%zu-%zu", url_string, start, end);
		Buffer data = cctube_curl_request(chunk_url, "", NULL);
		fwrite(data.data, 1, data.size, file);
		free(data.data);
	}
	fclose(file);
	file = fopen(audioOutput, "wb");
	for (int i = 0; i < audio_packets; i++) {
		size_t start = (size_t)i * 10485760;
		size_t end = start + 10485759;
		snprintf(chunk_url, sizeof chunk_url, "%s&range=%zu-%zu", audio_string, start, end);
		Buffer data = cctube_curl_request(chunk_url, "", NULL);
		fwrite(data.data, 1, data.size, file);
		free(data.data);
	}
}

void cctube_api_search(const char *query, Video *array, int *amax) {
	cctube_curl_init();
	yyjson_mut_doc *req = yyjson_mut_doc_new(NULL);
	yyjson_mut_val *r = yyjson_mut_obj(req);
	yyjson_mut_doc_set_root(req, r);
	yyjson_mut_val *ctx = yyjson_mut_obj_add_obj(req, r, "context");
	yyjson_mut_val *client = yyjson_mut_obj_add_obj(req, ctx, "client");
	yyjson_mut_obj_add_str(req, client, "clientName", "WEB");
	yyjson_mut_obj_add_str(req, client, "clientVersion", "2.20261203.03.00");
	yyjson_mut_obj_add_str(req, r, "query", query);
	char *json = yyjson_mut_write(req, 0, NULL);
	Buffer response = cctube_curl_request("https://www.youtube.com/youtubei/v1/search", "Content-Type: application/json", json);
	free(json);
	yyjson_mut_doc_free(req);
	yyjson_doc *doc = yyjson_read(response.data, response.size, 0);
	yyjson_val *root = yyjson_doc_get_root(doc);
	yyjson_val *items = yyjson_ptr_get(root, "/contents/twoColumnSearchResultsRenderer/primaryContents/sectionListRenderer/contents/0/itemSectionRenderer/contents");
	size_t i, max;
	yyjson_val *item;
	int maxarray = *amax;
	*amax = 0;
	yyjson_arr_foreach(items, i, max, item) {
		yyjson_val *t = yyjson_ptr_get(item, "/videoRenderer/videoId");
		if (*amax == maxarray) break;
		if (!t) continue;
		yyjson_val *looproot = yyjson_ptr_get(item, "/videoRenderer");
		const char *s;
		s = yyjson_get_str(t);
		snprintf(array[*amax].id, sizeof array[*amax].id, "%s", s ? s : "");
		s = yyjson_get_str(yyjson_ptr_get(looproot, "/title/runs/0/text"));
		snprintf(array[*amax].title, sizeof array[*amax].title, "%s", s ? s : "");
		s = yyjson_get_str(yyjson_ptr_get(looproot, "/ownerText/runs/0/text"));
		snprintf(array[*amax].channel, sizeof array[*amax].channel, "%s", s ? s : "");
		s = yyjson_get_str(yyjson_ptr_get(looproot, "/viewCountText/simpleText"));
		snprintf(array[*amax].views, sizeof array[*amax].views, "%s", s ? s : "");
		s = yyjson_get_str(yyjson_ptr_get(looproot, "/lengthText/simpleText"));
		snprintf(array[*amax].length, sizeof array[*amax].length, "%s", s ? s : "");
		s = yyjson_get_str(yyjson_ptr_get(looproot, "/publishedTimeText/simpleText"));
		snprintf(array[*amax].published, sizeof array[*amax].published, "%s", s ? s : "");
		s = yyjson_get_str(yyjson_ptr_get(looproot, "/detailedMetadataSnippets/0/snippetText/runs/0/text"));
		snprintf(array[*amax].desc, sizeof array[*amax].desc, "%s", s ? s : "");
		s = yyjson_get_str(yyjson_ptr_get(looproot, "/thumbnail/thumbnails/1/url"));
		snprintf(array[*amax].thumb, sizeof array[*amax].thumb, "%s", s ? s : "");
		s = yyjson_get_str(yyjson_ptr_get(looproot, "/channelThumbnailSupportedRenderers/channelThumbnailWithLinkRenderer/thumbnail/thumbnails/0/url"));
		snprintf(array[*amax].pfp, sizeof array[*amax].pfp, "%s", s ? s : "");
		(*amax)++;
	}
	yyjson_doc_free(doc);
	free(response.data);
	cctube_curl_exit();
}
