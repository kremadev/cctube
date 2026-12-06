/*
 * CCTube - a YouTube client in C
 * Copyright (C) 2026 kremadev
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 3.
 */

#include <gtk/gtk.h>

// TODO: add css

static void activate(GtkApplication *app, gpointer data)
{
	(void)data;
	GtkWidget *win = gtk_application_window_new(app);
	gtk_window_set_title(GTK_WINDOW(win), "CCTube");
	gtk_window_set_default_size(GTK_WINDOW(win), 1280, 720);

	GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
	GtkWidget *search = gtk_search_entry_new();
	gtk_box_append(GTK_BOX(box), search);
	gtk_window_set_child(GTK_WINDOW(win), box);

	gtk_window_present(GTK_WINDOW(win));
}

int main(int argc, char **argv)
{
	GtkApplication *app = gtk_application_new("de.kremadev.cctube", G_APPLICATION_DEFAULT_FLAGS);
	g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
	int status = g_application_run(G_APPLICATION(app), argc, argv);
	g_object_unref(app);
	return status;
}
