#include "player.h"

static mpv_handle *mpv;

void cctube_player_init() {
	mpv = mpv_create();
	mpv_set_option_string(mpv, "ytdl", "yes");
	#ifdef _WIN32
	
	#elif defined(__linux__)
	#else
	#error "player.c currently only supports the following OSes: Windows 10/11, Linux"
	#endif
}

void cctube_player_play(const char *videoId, const char *resolution);

void cctube_player_exit();
