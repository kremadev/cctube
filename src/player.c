#include "player.h"

static mpv_handle *mpv;

void cctube_player_init() {
	mpv = mpv_create();
	mpv_set_option_string(mpv, "ytdl", "yes");
	#ifdef _WIN32
	char *dir = g_win32_get_package_installation_directory_of_module(NULL);
	char *ytdlp = g_build_filename(dir, "ytdlp", NULL);
	char *opt = g_strdup_printf("ytdl_hook-ytdl_path=%s", ytdlp);
	mpv_set_option_string(mpv, "script-opts", opt);
	g_free(opt);
	g_free(ytdlp);
	g_free(dir);
	#elif defined(__linux__)
	#else
	#error "player.c currently only supports the following OSes: Windows 10/11, Linux"
	#endif
	mpv_initialize(mpv);
}

void cctube_player_play(const char *videoId, const char *resolution) {
	char url[64];
	snprintf(url, sizeof(url), "https://www.youtube.com/watch?v=%s", videoId);
	char fmt[64];
	snprintf(fmt, sizeof(fmt), "bestvideo[height<=%s]+bestaudio", resolution);
	mpv_set_property_string(mpv, "ytdl-format", fmt);
	const char *cmd[] = {"loadfile", url, NULL};
	mpv_command(mpv, cmd);
}

void cctube_player_exit() {
	mpv_terminate_destroy(mpv);
}
