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

static GtkWidget *pages; 
static mpv_handle *mpv;
static char current_video_id[12];
static char embedded_css[] = {
	#embed "../assets/main.css"
	,0,
};
static char embedded_ui[] = {
	#embed "../assets/main.ui"
	,0,
};
static unsigned char embedded_logo[] = {
	#embed "../assets/logo.svg"
};
#define LOGO_W 180
#define LOGO_H 42
static GdkPixbuf *logo_pixbuf;

static void draw_logo(GtkDrawingArea *area, cairo_t *cr, int w, int h, gpointer data) {
	(void)area; (void)data;
	cairo_scale(cr, (double)w / gdk_pixbuf_get_width(logo_pixbuf), (double)h / gdk_pixbuf_get_height(logo_pixbuf));
	gdk_cairo_set_source_pixbuf(cr, logo_pixbuf, 0, 0);
	cairo_paint(cr);
}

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

static void on_right_click(GtkGestureClick *gesture, int n, double x, double y, gpointer id) {
	char url[64];
	snprintf(url, sizeof(url), "https://www.youtube.com/watch?v=%s", (char *)id);
	GtkWidget *card = gtk_event_controller_get_widget(GTK_EVENT_CONTROLLER(gesture));
	gdk_clipboard_set_text(gtk_widget_get_clipboard(card), url);
}

static void on_left_click(GtkGestureClick *gesture, int n, double x, double y, gpointer id) {
	snprintf(current_video_id, sizeof current_video_id, "%s", (char *)id);
	gtk_stack_set_visible_child_name(GTK_STACK(pages), "player");
	cctube_player_play(current_video_id, CCTUBE_PLAYER_DEFAULT_RESOLUTION);
}

static void search_done(GObject *source, GAsyncResult *res, gpointer entry) {
	GtkFlowBox *grid = GTK_FLOW_BOX(source);
	Search *s = g_task_get_task_data(G_TASK(res));
	gtk_flow_box_remove_all(grid);
	GBytes *thumb_bytes[s->found];
	GBytes *pfp_bytes[s->found];
	GdkTexture *thumb_tex[s->found];
	GdkTexture *pfp_tex[s->found];
	GtkWidget *thumb_pic[s->found];  
	GtkWidget *pfp_pic[s->found];  
	for (int i = 0; i < s->found; i++) {
		if (!s->results[i].thumb_data.data || !s->results[i].pfp_data.data) {
			thumb_pic[i] = NULL;
			continue;
		}
		thumb_bytes[i] = g_bytes_new(s->results[i].thumb_data.data, s->results[i].thumb_data.size);
		pfp_bytes[i] = g_bytes_new(s->results[i].pfp_data.data, s->results[i].pfp_data.size);
		pfp_tex[i] = gdk_texture_new_from_bytes(pfp_bytes[i], NULL);
		GError *err = NULL;
		thumb_tex[i] = gdk_texture_new_from_bytes(thumb_bytes[i], &err);
		if (err) g_printerr("thumb %d: %s (%zu bytes)\n", i, err->message, s->results[i].thumb_data.size);
		pfp_pic[i] = gtk_image_new_from_paintable(GDK_PAINTABLE(pfp_tex[i]));
		gtk_image_set_pixel_size(GTK_IMAGE(pfp_pic[i]), 24);
		thumb_pic[i] = gtk_picture_new_for_paintable(GDK_PAINTABLE(thumb_tex[i]));
		gtk_widget_set_size_request(thumb_pic[i], 320, 180);
		gtk_picture_set_content_fit(GTK_PICTURE(thumb_pic[i]), GTK_CONTENT_FIT_COVER);
		gtk_widget_add_css_class(thumb_pic[i], "thumb");
		gtk_widget_add_css_class(pfp_pic[i], "avatar");
		gtk_widget_set_overflow(thumb_pic[i], GTK_OVERFLOW_HIDDEN);
		gtk_widget_set_overflow(pfp_pic[i], GTK_OVERFLOW_HIDDEN);
		gtk_widget_set_halign(thumb_pic[i], GTK_ALIGN_START);
		gtk_widget_set_valign(thumb_pic[i], GTK_ALIGN_START);
	}
	gtk_flow_box_set_max_children_per_line(grid, 1);
	for (int i = 0; i < s->found; i++) {
		if (thumb_pic[i]) {
			GtkGesture *rc = gtk_gesture_click_new();
			gtk_gesture_single_set_button(GTK_GESTURE_SINGLE(rc), GDK_BUTTON_SECONDARY);
			gtk_widget_set_valign(pfp_pic[i], GTK_ALIGN_START);
			gtk_widget_set_halign(pfp_pic[i], GTK_ALIGN_START);
			GtkWidget *label = gtk_label_new(s->results[i].title);
			GtkWidget *thumb_card = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
			gtk_widget_add_controller(thumb_card, GTK_EVENT_CONTROLLER(rc));
			g_signal_connect_data(rc, "pressed", G_CALLBACK(on_right_click), g_strdup(s->results[i].id), (GClosureNotify)g_free, 0);
			GtkGesture *lc = gtk_gesture_click_new();
			gtk_gesture_single_set_button(GTK_GESTURE_SINGLE(lc), GDK_BUTTON_PRIMARY);
			gtk_widget_add_controller(thumb_card, GTK_EVENT_CONTROLLER(lc));
			g_signal_connect_data(lc, "pressed", G_CALLBACK(on_left_click), g_strdup(s->results[i].id), (GClosureNotify)g_free, 0);
			GtkWidget *info = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
			gtk_widget_set_hexpand(info, TRUE);
			char views_and_published[40];
			snprintf(views_and_published, sizeof views_and_published, "%s \xC2\xB7 %s", s->results[i].views, s->results[i].published);
			GtkWidget *views_published = gtk_label_new(views_and_published);
			GtkWidget *pfp = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
			GtkWidget *channel = gtk_label_new(s->results[i].channel);
			GtkWidget *short_description = gtk_label_new(s->results[i].desc);
			GtkWidget *overlay = gtk_overlay_new();
			gtk_overlay_set_child(GTK_OVERLAY(overlay), thumb_pic[i]);
			GtkWidget *len = gtk_label_new(s->results[i].length);
			gtk_widget_set_halign(len, GTK_ALIGN_END);
			gtk_widget_set_valign(len, GTK_ALIGN_END);
			gtk_widget_add_css_class(len, "duration");
			gtk_overlay_add_overlay(GTK_OVERLAY(overlay), len);
			gtk_box_append(GTK_BOX(thumb_card), overlay);
			gtk_box_append(GTK_BOX(pfp), pfp_pic[i]);
			gtk_label_set_wrap(GTK_LABEL(label), TRUE);
			gtk_box_append(GTK_BOX(info), label);
			gtk_box_append(GTK_BOX(info), views_published);
			gtk_box_append(GTK_BOX(info), pfp);
			gtk_box_append(GTK_BOX(info), short_description);
			gtk_box_append(GTK_BOX(pfp), channel);
			gtk_box_append(GTK_BOX(thumb_card), info);
			gtk_label_set_wrap(GTK_LABEL(short_description), TRUE);
			gtk_label_set_lines(GTK_LABEL(short_description), 2);
			gtk_label_set_ellipsize(GTK_LABEL(short_description), PANGO_ELLIPSIZE_END);
			gtk_flow_box_append(grid, thumb_card);
			gtk_label_set_xalign(GTK_LABEL(label), 0);
			gtk_label_set_xalign(GTK_LABEL(views_published), 0);
			gtk_label_set_xalign(GTK_LABEL(short_description), 0);
			gtk_widget_add_css_class(label, "title");
			gtk_widget_add_css_class(channel, "meta");
			gtk_widget_add_css_class(views_published, "meta");
			gtk_widget_add_css_class(short_description, "meta");
		}
	}
	gtk_widget_set_sensitive(GTK_WIDGET(entry), TRUE);
}

static void on_search(GtkSearchEntry *entry, gpointer grid) {
	gtk_stack_set_visible_child_name(GTK_STACK(pages), "search");
	cctube_player_stop();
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
	mpv = cctube_player_init();
	GtkWidget *win = gtk_application_window_new(app);
	gtk_window_set_title(GTK_WINDOW(win), "CCTube");
	gtk_window_set_default_size(GTK_WINDOW(win), 1280, 720);
	GtkBuilder *builder = gtk_builder_new_from_string(embedded_ui, -1);
	pages = GTK_WIDGET(gtk_builder_get_object(builder, "pages"));
	GtkWidget *root = GTK_WIDGET(gtk_builder_get_object(builder, "root"));
	GtkWidget *logo = GTK_WIDGET(gtk_builder_get_object(builder, "logo"));
	/* rasterize at 4x so it stays sharp under display scaling */
	GInputStream *logo_in = g_memory_input_stream_new_from_data(embedded_logo, sizeof embedded_logo, NULL);
	GError *logo_err = NULL;
	logo_pixbuf = gdk_pixbuf_new_from_stream_at_scale(logo_in, LOGO_W * 4, LOGO_H * 4, TRUE, NULL, &logo_err);
	if (logo_pixbuf)
		gtk_drawing_area_set_draw_func(GTK_DRAWING_AREA(logo), draw_logo, NULL, NULL);
	else {
		g_warning("logo: %s", logo_err->message);
		g_clear_error(&logo_err);
	}
	g_object_unref(logo_in);
	gtk_window_set_child(GTK_WINDOW(win), root);
	GtkWidget *grid = GTK_WIDGET(gtk_builder_get_object(builder, "grid"));
	GtkWidget *search = GTK_WIDGET(gtk_builder_get_object(builder, "search"));
	g_signal_connect(search, "activate", G_CALLBACK(on_search), grid);
	GtkWidget *video = gtk_gl_area_new();
	gtk_widget_set_size_request(video, 640, 360);
	cctube_player_attach(video);
	GtkWidget *side = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
	gtk_widget_add_css_class(video, "player-video");
	gtk_widget_set_overflow(video, GTK_OVERFLOW_HIDDEN);
	GtkWidget *player_page = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 16);
	gtk_widget_set_hexpand(video, TRUE);
	gtk_widget_set_size_request(side, 400, -1);
	gtk_box_append(GTK_BOX(side), gtk_label_new("recommendations"));
	GtkWidget *left = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
	gtk_widget_set_vexpand(video, TRUE);
	gtk_box_append(GTK_BOX(left), video);
	gtk_box_append(GTK_BOX(player_page), left);
	gtk_box_append(GTK_BOX(player_page), side);
	gtk_stack_add_named(GTK_STACK(pages), player_page, "player");
	GtkCssProvider *css = gtk_css_provider_new();
	gtk_css_provider_load_from_string(css, embedded_css);
	gtk_style_context_add_provider_for_display(gdk_display_get_default(),
	GTK_STYLE_PROVIDER(css), GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
	gtk_window_present(GTK_WINDOW(win));
}
