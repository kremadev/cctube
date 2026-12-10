#include "player.h"

typedef mpv_handle cctube_player;

cctube_player *mpv;

static mpv_render_context *ctx;

cctube_player *cctube_player_init() {
	mpv = mpv_create();
	mpv_set_option_string(mpv, "ytdl", "yes");
	#ifdef _WIN32
	char *dir = g_win32_get_package_installation_directory_of_module(NULL);
	char *ytdlp = g_build_filename(dir, "ytdlp.exe", NULL);
	char *opt = g_strdup_printf("ytdl_hook-ytdl_path=%s", ytdlp);
	mpv_set_option_string(mpv, "script-opts", opt);
	g_free(opt);
	g_free(ytdlp);
	g_free(dir);
	#elif defined(__linux__)
	#else
	#error "player.c currently only supports the following OSes: Windows 10/11, Linux"
	#endif
	mpv_set_option_string(mpv, "vo", "libmpv");
	mpv_initialize(mpv);
	return mpv;
}

static void *get_proc(void *ctx, const char *name) {
	return (void *)eglGetProcAddress(name);
}

static gboolean redraw(gpointer area) {
	gtk_gl_area_queue_render(GTK_GL_AREA(area));
	return G_SOURCE_REMOVE;
}

static void on_frame(void *area) {
	g_idle_add(redraw, area);
}

static void on_realize(GtkGLArea *area, gpointer data) {
	gtk_gl_area_make_current(area);
	mpv_opengl_init_params gl = { .get_proc_address = get_proc };
	mpv_render_param params[] = {
		{MPV_RENDER_PARAM_API_TYPE, MPV_RENDER_API_TYPE_OPENGL},
		{MPV_RENDER_PARAM_OPENGL_INIT_PARAMS, &gl},
		{0}
	};
	mpv_render_context_create(&ctx, mpv, params);
	mpv_render_context_set_update_callback(ctx, on_frame, area);
	cctube_player_play("8MxnbKl6H-Y", CCTUBE_PLAYER_DEFAULT_RESOLUTION);
}

static gboolean on_render(GtkGLArea *area, GdkGLContext *context, gpointer data) {
	int fbo;
	glGetIntegerv(GL_FRAMEBUFFER_BINDING, &fbo);
	int scale = gtk_widget_get_scale_factor(GTK_WIDGET(area));
	int w = gtk_widget_get_width(GTK_WIDGET(area)) * scale;
	int h = gtk_widget_get_height(GTK_WIDGET(area)) * scale;
	mpv_opengl_fbo f = { .fbo = fbo, .w = w, .h = h };
	int flip = 1;
	mpv_render_param p[] = {
		{MPV_RENDER_PARAM_OPENGL_FBO, &f},
		{MPV_RENDER_PARAM_FLIP_Y, &flip},
		{0}
	};
	mpv_render_context_render(ctx, p);
	return TRUE;
}

void cctube_player_attach(GtkWidget *area) {
	g_signal_connect(area, "realize", G_CALLBACK(on_realize), NULL);
	g_signal_connect(area, "render", G_CALLBACK(on_render), NULL);
}

void cctube_player_play(const char *videoId, const char *resolution) {
	char url[64];
	snprintf(url, sizeof(url), "https://www.youtube.com/watch?v=%s", videoId);
	char fmt[64];
	snprintf(fmt, sizeof(fmt), "bestvideo[height<=%s]+bestaudio", resolution);
	mpv_set_property_string(mpv, "ytdl-format", fmt);
	const char *cmd[] = {"loadfile", url, NULL};
	mpv_command(mpv, cmd);
}

void cctube_player_stop() {
	const char *cmd[] = {"stop", NULL};
	mpv_command(mpv, cmd);
}

void cctube_player_exit() {
	mpv_terminate_destroy(mpv);
}
