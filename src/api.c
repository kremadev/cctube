
/*
 * CCTube - a YouTube client in C
 * Copyright (C) 2026 kremadev
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 3.
 */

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
static void next_parse(const char *data, size_t size, Video *related, int *rmax, char *desc, size_t desc_size) {
	yyjson_doc *doc = yyjson_read(data, size, 0);
	yyjson_val *root = yyjson_doc_get_root(doc);
	const char *s;
	size_t i, max;
	yyjson_val *item;
	desc[0] = '\0';
	yyjson_val *primary = yyjson_ptr_get(root, "/contents/twoColumnWatchNextResults/results/results/contents");
	yyjson_arr_foreach(primary, i, max, item) {
		yyjson_val *info = yyjson_obj_get(item, "videoSecondaryInfoRenderer");
		if (!info) continue;
		s = yyjson_get_str(yyjson_ptr_get(info, "/attributedDescription/content"));
		snprintf(desc, desc_size, "%s", s ? s : "");
		break;
	}
	yyjson_val *items = yyjson_ptr_get(root, "/contents/twoColumnWatchNextResults/secondaryResults/secondaryResults/results");
	int limit = *rmax;
	*rmax = 0;
	yyjson_arr_foreach(items, i, max, item) {
		if (*rmax == limit) break;
		yyjson_val *lockup = yyjson_obj_get(item, "lockupViewModel");
		if (!lockup) continue;
		s = yyjson_get_str(yyjson_obj_get(lockup, "contentType"));
		if (!s || strcmp(s, "LOCKUP_CONTENT_TYPE_VIDEO")) continue;
		Video *v = &related[*rmax];
		memset(v, 0, sizeof *v);
		yyjson_val *meta = yyjson_ptr_get(lockup, "/metadata/lockupMetadataViewModel");
		yyjson_val *rows = yyjson_ptr_get(meta, "/metadata/contentMetadataViewModel/metadataRows");
		s = yyjson_get_str(yyjson_obj_get(lockup, "contentId"));
		snprintf(v->id, sizeof v->id, "%s", s ? s : "");
		s = yyjson_get_str(yyjson_ptr_get(meta, "/title/content"));
		snprintf(v->title, sizeof v->title, "%s", s ? s : "");
		s = yyjson_get_str(yyjson_ptr_get(rows, "/0/metadataParts/0/text/content"));
		snprintf(v->channel, sizeof v->channel, "%s", s ? s : "");
		s = yyjson_get_str(yyjson_ptr_get(rows, "/1/metadataParts/0/text/content"));
		snprintf(v->views, sizeof v->views, "%s", s ? s : "");
		s = yyjson_get_str(yyjson_ptr_get(rows, "/1/metadataParts/1/text/content"));
		snprintf(v->published, sizeof v->published, "%s", s ? s : "");
		s = yyjson_get_str(yyjson_ptr_get(lockup, "/contentImage/thumbnailViewModel/overlays/0/thumbnailBottomOverlayViewModel/badges/0/thumbnailBadgeViewModel/text"));
		snprintf(v->length, sizeof v->length, "%s", s ? s : "");
		s = yyjson_get_str(yyjson_ptr_get(meta, "/image/decoratedAvatarViewModel/avatar/avatarViewModel/image/sources/0/url"));
		snprintf(v->pfp, sizeof v->pfp, "%s", s ? s : "");
		snprintf(v->thumb, sizeof v->thumb, "https://i.ytimg.com/vi/%s/mqdefault.jpg", v->id);
		(*rmax)++;
	}
	yyjson_doc_free(doc);
}

void cctube_api_next(const char *videoId, Video *related, int *rmax, char *desc, size_t desc_size) {
	char json[256];
	snprintf(json, sizeof json,
		"{\"context\":{\"client\":{\"clientName\":\"WEB\",\"clientVersion\":\"2.20261203.03.00\"}},\"videoId\":\"%s\"}", videoId);
	cctube_curl_init();
	Buffer response = cctube_curl_request("https://www.youtube.com/youtubei/v1/next", "Content-Type: application/json", json);
	cctube_curl_exit();
	next_parse(response.data, response.size, related, rmax, desc, desc_size);
	free(response.data);
}

void cctube_api_search(const char *query, Video *video_struct_array, int *search_max) {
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
	int maxvideo_struct_array = *search_max;
	*search_max = 0;
	yyjson_arr_foreach(items, i, max, item) {
		yyjson_val *t = yyjson_ptr_get(item, "/videoRenderer/videoId");
		if (*search_max == maxvideo_struct_array) break;
		if (!t) continue;
		yyjson_val *looproot = yyjson_ptr_get(item, "/videoRenderer");
		const char *s;
		s = yyjson_get_str(t);
		snprintf(video_struct_array[*search_max].id, sizeof video_struct_array[*search_max].id, "%s", s ? s : "");
		s = yyjson_get_str(yyjson_ptr_get(looproot, "/title/runs/0/text"));
		snprintf(video_struct_array[*search_max].title, sizeof video_struct_array[*search_max].title, "%s", s ? s : "");
		s = yyjson_get_str(yyjson_ptr_get(looproot, "/ownerText/runs/0/text"));
		snprintf(video_struct_array[*search_max].channel, sizeof video_struct_array[*search_max].channel, "%s", s ? s : "");
		s = yyjson_get_str(yyjson_ptr_get(looproot, "/viewCountText/simpleText"));
		snprintf(video_struct_array[*search_max].views, sizeof video_struct_array[*search_max].views, "%s", s ? s : "");
		s = yyjson_get_str(yyjson_ptr_get(looproot, "/lengthText/simpleText"));
		snprintf(video_struct_array[*search_max].length, sizeof video_struct_array[*search_max].length, "%s", s ? s : "");
		s = yyjson_get_str(yyjson_ptr_get(looproot, "/publishedTimeText/simpleText"));
		snprintf(video_struct_array[*search_max].published, sizeof video_struct_array[*search_max].published, "%s", s ? s : "");
		s = yyjson_get_str(yyjson_ptr_get(looproot, "/detailedMetadataSnippets/0/snippetText/runs/0/text"));
		snprintf(video_struct_array[*search_max].desc, sizeof video_struct_array[*search_max].desc, "%s", s ? s : "");
		snprintf(video_struct_array[*search_max].thumb, sizeof video_struct_array[*search_max].thumb, "https://i.ytimg.com/vi/%s/mqdefault.jpg", video_struct_array[*search_max].id);
		s = yyjson_get_str(yyjson_ptr_get(looproot, "/channelThumbnailSupportedRenderers/channelThumbnailWithLinkRenderer/thumbnail/thumbnails/0/url"));
		snprintf(video_struct_array[*search_max].pfp, sizeof video_struct_array[*search_max].pfp, "%s", s ? s : "");
		(*search_max)++;
	}
	yyjson_doc_free(doc);
	free(response.data);
	cctube_curl_exit();
}
