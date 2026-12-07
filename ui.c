/*
 * CCTube - a YouTube client in C
 * Copyright (C) 2026 kremadev
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 3.
 */

#include "ui.h"
#include "api.h"

static char embedded_css[] = {
	#embed "assets/main.css"
	,0,
};

static char embedded_ui[] = {
	#embed "assets/main.ui"
	,0,
};

static Video results[20];
static int found;

static void on_search(GtkSearchEntry *entry, gpointer data) {
	GtkFlowBox *grid = GTK_FLOW_BOX(data);
	const char *text = gtk_editable_get_text(GTK_EDITABLE(entry));

	found = 20;
	cctube_api_search(text, results, &found);

	gtk_flow_box_remove_all(grid);
	for (int i = 0; i < found; i++) {
		GtkWidget *label = gtk_label_new(results[i].title);
		gtk_label_set_wrap(GTK_LABEL(label), TRUE);
		gtk_label_set_xalign(GTK_LABEL(label), 0);
		gtk_widget_add_css_class(label, "title");
		gtk_flow_box_append(grid, label);
	}
}

void cctube_ui_activate(GtkApplication *app, gpointer data) {
	(void)data;
	GtkWidget *win = gtk_application_window_new(app);
	gtk_window_set_title(GTK_WINDOW(win), "CCTube");
	gtk_window_set_default_size(GTK_WINDOW(win), 1280, 720);
	GtkBuilder *builder = gtk_builder_new_from_string(embedded_ui, -1);
	GtkWidget *root = GTK_WIDGET(gtk_builder_get_object(builder, "root"));
	gtk_window_set_child(GTK_WINDOW(win), root);
	GtkWidget *grid = GTK_WIDGET(gtk_builder_get_object(builder, "grid"));
	GtkWidget *search = GTK_WIDGET(gtk_builder_get_object(builder, "search"));
	g_signal_connect(search, "activate", G_CALLBACK(on_search), grid);
	GtkCssProvider *css = gtk_css_provider_new();
	gtk_css_provider_load_from_string(css, embedded_css);
	gtk_style_context_add_provider_for_display(gdk_display_get_default(),
	GTK_STYLE_PROVIDER(css), GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
	gtk_window_present(GTK_WINDOW(win));
}
