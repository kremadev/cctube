#ifndef CCTUBE_PLAYER_H
#define CCTUBE_PLAYER_H

#include <gtk/gtk.h>

#define CCTUBE_PLAYER_DEFAULT_RESOLUTION "1080p"

void cctube_player_init();
void cctube_player_play(const char *videoId, const char *resolution);
void cctube_player_exit();

#endif

