/*
 * CCTube - a YouTube client in C
 * Copyright (C) 2026 kremadev
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 3.
 */

#include "ui.h"
#include "api.h"
#include "player.h"

int main(int argc, char **argv) {
	GtkApplication *app = gtk_application_new("de.kremadev.cctube", G_APPLICATION_DEFAULT_FLAGS);
	g_signal_connect(app, "activate", G_CALLBACK(cctube_ui_activate), NULL);
	int status = g_application_run(G_APPLICATION(app), argc, argv);
	g_object_unref(app);
	cctube_player_exit();
	return status;
}
