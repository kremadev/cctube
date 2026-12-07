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

typedef struct {
	char *query;
	Video results[20];
	int found;
} Search;

static void search_free(gpointer p) {
	Search *s = p;
	for (int i = 0; i < s->found; i++) {
		free(s->results[i].thumb_data.data);
		free(s->results[i].pfp_data.data);
	}
	g_free(s->query);
	g_free(s);
}

static void search_thread(GTask *task, gpointer source, gpointer data, GCancellable *cancel) {
	(void)source;
	(void)cancel;
	Search *s = data;
	s->found = 20;
	cctube_api_search(s->query, s->results, &s->found);
	cctube_curl_init();
	for (int i = 0; i < s->found; i++) {
		s->results[i].thumb_data = cctube_curl_request(s->results[i].thumb, "", NULL);
		s->results[i].pfp_data = cctube_curl_request(s->results[i].pfp, "", NULL);
	}
	cctube_curl_exit();
	g_task_return_boolean(task, TRUE);
}

static void search_done(GObject *source, GAsyncResult *res, gpointer entry) {
	GtkFlowBox *grid = GTK_FLOW_BOX(source);
	Search *s = g_task_get_task_data(G_TASK(res));
	gtk_flow_box_remove_all(grid);
	for (int i = 0; i < s->found; i++) {
		GtkWidget *label = gtk_label_new(s->results[i].title);
		gtk_label_set_wrap(GTK_LABEL(label), TRUE);
		gtk_label_set_xalign(GTK_LABEL(label), 0);
		gtk_widget_add_css_class(label, "title");
		gtk_flow_box_append(grid, label);
	}
	gtk_widget_set_sensitive(GTK_WIDGET(entry), TRUE);
}

static void on_search(GtkSearchEntry *entry, gpointer grid) {
	Search *s = g_new0(Search, 1);
	s->query = g_strdup(gtk_editable_get_text(GTK_EDITABLE(entry)));
	gtk_widget_set_sensitive(GTK_WIDGET(entry), FALSE);
	GTask *task = g_task_new(grid, NULL, search_done, entry);
	g_task_set_task_data(task, s, search_free);
	g_task_run_in_thread(task, search_thread);
	g_object_unref(task);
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
