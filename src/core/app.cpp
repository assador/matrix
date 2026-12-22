#include "core/app.hpp"
#include <gtk/gtk.h>
#include "config/config.hpp"
#include "ui/window.hpp"
#include "core/game_matrix.hpp"

void AppState::request_quit() {
	g_application_quit(g_application_get_default());
}

void AppState::apply_from_config() {
}

void AppState::clear_active() {
	clear_container_active(game_matrices, active_game_matrix);
	redraw();
}

void AppState::clear_all() {
	game_matrices.clear();
	active_game_matrix = nullptr;
	draft_game_matrix.reset();
	redraw();
}

void AppState::clear_last() {
	clear_container_last(game_matrices, active_game_matrix);
	redraw();
}

int run_application(int argc, char** argv, AppState& state, Config& config) {
	// DEBUG
	GameMatrix game_b(1023, 10);
	game_b.print();
	// END DEBUG
	setenv("GDK_BACKEND", "wayland", 1);
	GtkApplication* app = gtk_application_new(
		"org.assador.Matrix",
		G_APPLICATION_DEFAULT_FLAGS
	);
	g_signal_connect(
		app,
		"activate",
		G_CALLBACK(+[](GtkApplication* app, gpointer user_data) {
			auto* state = static_cast<AppState*>(user_data);
			state->config.load_from_file(resolve_config_path());
			state->apply_from_config();
			setup_main_window(app, *state, state->config);
		}),
		&state
	);
	int status = g_application_run(G_APPLICATION(app), argc, argv);
	g_object_unref(app);
	return status;
}
