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

void cctube_ui_activate(GtkApplication *app, gpointer data) {
	(void)data;
	GtkWidget *win = gtk_application_window_new(app);
	gtk_window_set_title(GTK_WINDOW(win), "CCTube");
	gtk_window_set_default_size(GTK_WINDOW(win), 1280, 720);
	GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);

	GtkWidget *topbar = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 16);
	gtk_widget_add_css_class(topbar, "topbar");
	gtk_box_append(GTK_BOX(box), gtk_button_new_with_label("Home"));

	GtkWidget *logo = gtk_label_new(NULL);
	gtk_label_set_markup(GTK_LABEL(logo), "▶ CC<span foreground='#ff0033'>Tube</span>");
	gtk_widget_add_css_class(logo, "logo");

	GtkWidget *search = gtk_search_entry_new();
	gtk_widget_set_valign(search, GTK_ALIGN_CENTER);
	gtk_widget_set_hexpand(search, TRUE);

	gtk_box_append(GTK_BOX(topbar), logo);
	gtk_box_append(GTK_BOX(topbar), search);
	gtk_box_append(GTK_BOX(box), topbar);

	gtk_window_set_child(GTK_WINDOW(win), box);
	GtkCssProvider *css = gtk_css_provider_new();
	gtk_css_provider_load_from_string(css, embedded_css);
	gtk_style_context_add_provider_for_display(gdk_display_get_default(),
	GTK_STYLE_PROVIDER(css), GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
	gtk_window_present(GTK_WINDOW(win));
}
