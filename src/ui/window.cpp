#include "ui/window.hpp"
#include "ui/ui.hpp"
#include <gtk/gtk.h>
#include "core/game_matrix.hpp"

static void check_and_process(AppState* state) {
	if (state->draft_game_matrix) {
		if (state->active_game_matrix == state->draft_game_matrix.get()) {
			state->active_game_matrix = nullptr;
		}
		state->draft_game_matrix.reset();
	}
}

static void on_draw(
	GtkDrawingArea* area,
	cairo_t* cr,
	int width,
	int height,
	gpointer user_data
) {
	auto* state = static_cast<AppState*>(user_data);

	cairo_save(cr);
	cairo_set_operator(cr, CAIRO_OPERATOR_SOURCE);
	cairo_set_source_rgb(cr, 0.4, 0.4, 0.4);
	cairo_paint(cr);
	cairo_restore(cr);

	for (const auto& gm : state->game_matrices) {
		draw_game_matrix(cr, *gm, 0, 0, width, height);
	}
	if (state->draft_game_matrix) {
		draw_game_matrix(cr, *state->draft_game_matrix, 0, 0, width, height);
	}
}

void setup_main_window(
	GtkApplication* app,
	AppState& state,
	const Config& config
) {
	GtkWidget* window = gtk_application_window_new(app);

	gtk_window_set_title(GTK_WINDOW(window), "Matrix");
	gtk_window_set_default_size(GTK_WINDOW(window), 1000, 1000);
	gtk_window_set_resizable(GTK_WINDOW(window), TRUE);
	gtk_window_set_decorated(GTK_WINDOW(window), TRUE);

	GtkCssProvider* provider = gtk_css_provider_new();
	gtk_css_provider_load_from_string(
		provider,
		"window, window.background, contents, drawingarea {\n"
		"  background-color: #666666;\n"
		"  background-image: none;\n"
		"  box-shadow: none;\n"
		"}"
	);
	gtk_style_context_add_provider_for_display(
		gdk_display_get_default(),
		GTK_STYLE_PROVIDER(provider),
		GTK_STYLE_PROVIDER_PRIORITY_USER + 100
	);
	g_object_unref(provider);

	GtkWidget* drawing_area = gtk_drawing_area_new();

	state.request_redraw = [drawing_area]() {
		gtk_widget_queue_draw(drawing_area);
	};

	state.draft_game_matrix = std::make_unique<GameMatrix>(1024, 10);
	// DEBUG
	state.draft_game_matrix->print();
	// END DEBUG

	gtk_window_set_child(
		GTK_WINDOW(window),
		drawing_area
	);
	gtk_drawing_area_set_draw_func(
		GTK_DRAWING_AREA(drawing_area),
		on_draw,
		&state,
		nullptr
	);
	gtk_window_present(GTK_WINDOW(window));
}
