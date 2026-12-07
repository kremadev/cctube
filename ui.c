/*
 * CCTube - a YouTube client in C
 * Copyright (C) 2026 kremadev
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 3.
 */

#include "ui.h"

static char embedded_css[] = {
	#embed "assets/main.css"
	,0,
};

static char embedded_ui[] = {
	#embed "assets/main.ui"
	,0,
};

static void on_click(GtkButton *button, gpointer data) {
	(void)data;
	printf("hi\n");
}

void cctube_ui_activate(GtkApplication *app, gpointer data) {
	(void)data;
	GtkWidget *win = gtk_application_window_new(app);
	gtk_window_set_title(GTK_WINDOW(win), "CCTube");
	gtk_window_set_default_size(GTK_WINDOW(win), 1280, 720);
	GtkBuilder *builder = gtk_builder_new_from_string(embedded_ui, -1);
	GtkWidget *root = GTK_WIDGET(gtk_builder_get_object(builder, "root"));
	gtk_window_set_child(GTK_WINDOW(win), root);
	GtkWidget *btn = GTK_WIDGET(gtk_builder_get_object(builder, "home"));
	g_signal_connect(btn, "clicked", G_CALLBACK(on_click), NULL);
	GtkCssProvider *css = gtk_css_provider_new();
	gtk_css_provider_load_from_string(css, embedded_css);
	gtk_style_context_add_provider_for_display(gdk_display_get_default(),
	GTK_STYLE_PROVIDER(css), GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
	gtk_window_present(GTK_WINDOW(win));
}
