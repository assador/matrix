#include "ui/ui.hpp"

#include <cairo-svg.h>
#include <librsvg/rsvg.h>

#include <any>
#include <string>

// SEC Game

void draw_game(
	cairo_t* cr,
	const Game* game,
	double x,
	double y,
	double w,
	double h
) {
	if (!game) return;
	cairo_rectangle(cr, x, y, w, h);
	cairo_stroke(cr);
	cairo_arc(cr, w / 2, h / 2, w / 2, 0, 2 * std::numbers::pi);
	cairo_stroke(cr);
	cairo_move_to(cr, w / 2, 0);
	cairo_line_to(cr, w / 2, h);
	cairo_stroke(cr);
	cairo_move_to(cr, 0, h / 2);
	cairo_line_to(cr, w, h / 2);
	cairo_stroke(cr);
}

// SEC GameMatrix

void draw_game_matrix(
	cairo_t* cr,
	const GameMatrix& gm,
	double x,
	double y,
	double w,
	double h
) {
	if (!gm.root.game) return;

	double lw = 10.0;
	set_cairo_color(cr);

	auto draw_segment = [&](
		auto&& self,
		const Segment& segment,
		double sx,
		double sy,
		double sw,
		double sh
	) -> void {
		if (segment.game) {
			cairo_set_line_width(cr, lw);
			draw_game(cr, segment.game, sx, sy, sw, sh);
		}
		if (!segment.matrix) return;

		// HARDCODE for a while
		for (const auto& [index, value] : segment.matrix->data) {
			if (value.type() != typeid(Segment)) continue;

			if (index == std::vector<std::size_t>{0, 0, 0}) {
				lw /= 2;
				cairo_set_line_width(cr, lw);
				self(
					self,
					std::any_cast<const Segment&>(value),
					sx,
					sy,
					sw / 2.0,
					sh / 2.0
				);
			}
		}
		// /HARDCODE
	};

	draw_segment(draw_segment, gm.root, x, y, w, h);
}

// SEC SVG

static cairo_status_t svg_write(
	void* closure,
	const unsigned char* data,
	unsigned int length
) {
	auto* buffer = static_cast<std::string*>(closure);

	buffer->append(
		reinterpret_cast<const char*>(data),
		length
	);

	return CAIRO_STATUS_SUCCESS;
}

void draw_game_matrix_svg(
	cairo_t* cr,
	const GameMatrix& gm,
	double width,
	double height
) {
	if (width <= 0 || height <= 0) return;

	std::string svg_data;

	cairo_surface_t* surface = cairo_svg_surface_create_for_stream(
		svg_write,
		&svg_data,
		width,
		height
	);

	if (cairo_surface_status(surface) != CAIRO_STATUS_SUCCESS) {
		cairo_surface_destroy(surface);
		return;
	}

	cairo_t* svg_cr = cairo_create(surface);

	draw_game_matrix(
		svg_cr,
		gm,
		0,
		0,
		width,
		height
	);

	cairo_destroy(svg_cr);
	cairo_surface_finish(surface);
	cairo_status_t status = cairo_surface_status(surface);
	cairo_surface_destroy(surface);

	if (status != CAIRO_STATUS_SUCCESS) return;

	GError* error = nullptr;

	RsvgHandle* handle = rsvg_handle_new_from_data(
		reinterpret_cast<const guint8*>(svg_data.data()),
		svg_data.size(),
		&error
	);

	if (!handle) {
		if (error) g_error_free(error);
		return;
	}

	RsvgRectangle viewport = {
		.x = 0,
		.y = 0,
		.width = width,
		.height = height
	};

	cairo_save(cr);

	rsvg_handle_render_document(
		handle,
		cr,
		&viewport,
		&error
	);

	cairo_restore(cr);

	if (error) g_error_free(error);

	g_object_unref(handle);
}
