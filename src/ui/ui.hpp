#pragma once

#include <cairo.h>
#include "core/game_matrix.hpp"

void draw_game_matrix(
	cairo_t* cr,
	const GameMatrix& gm
);

inline double coord_to_pixel(double coord) {
	return coord + 0.5;
}

inline void set_cairo_color(cairo_t* cr) {
	cairo_set_source_rgba(cr, 0, 0, 0, 1);
}
