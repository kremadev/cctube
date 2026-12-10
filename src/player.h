#ifndef CCTUBE_PLAYER_H
#define CCTUBE_PLAYER_H

#include <gtk/gtk.h>
#include <mpv/client.h>
#include <mpv/render_gl.h>
#include <EGL/egl.h>
#include <GL/gl.h>

#define CCTUBE_PLAYER_DEFAULT_RESOLUTION "1080"

mpv_handle *cctube_player_init();
void cctube_player_attach(GtkWidget *area);
void cctube_player_play(const char *videoId, const char *resolution);
void cctube_player_exit();
void cctube_player_stop();

#endif

