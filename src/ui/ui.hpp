#pragma once

#include <cairo.h>
#include "core/game_matrix.hpp"

inline void set_cairo_color(cairo_t* cr) {
	cairo_set_source_rgba(cr, 0, 0, 0, 1);
}

void draw_game(
	cairo_t* cr,
	const Game* game,
	double x,
	double y,
	double w,
	double h
);

void draw_game_matrix(
	cairo_t* cr,
	const GameMatrix& gm,
	double x,
	double y,
	double w,
	double h
);

void draw_game_matrix_svg(
	cairo_t* cr,
	const GameMatrix& gm,
	double width,
	double height
);
