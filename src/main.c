/*
 * CCTube - a YouTube client in C
 * Copyright (C) 2026 kremadev
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 3.
 */

#include "ui.h"
#include "player.h"

int main(int argc, char **argv)
{
	cctube_player_init();
	cctube_player_play("8MxnbKl6H-Y", CCTUBE_PLAYER_DEFAULT_RESOLUTION);
	getchar();
	cctube_player_exit();
	return 0;
	GtkApplication *app = gtk_application_new("de.kremadev.cctube", G_APPLICATION_DEFAULT_FLAGS);
	g_signal_connect(app, "activate", G_CALLBACK(cctube_ui_activate), NULL);
	int status = g_application_run(G_APPLICATION(app), argc, argv);
	g_object_unref(app);
	return status;
}
