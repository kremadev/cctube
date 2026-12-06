#ifndef CCTUBE_DOWNLOAD_H
#define CCTUBE_DOWNLOAD_H

#include <curl/curl.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "curl.h"
#include <yyjson/yyjson.h>

void cctube_download_download(const char *videoId, const char *videoOutput, const char *audioOutput, const char *quality);

#endif
