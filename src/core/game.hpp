#pragma once

#include "config/config.hpp"

class Game {
public:
	Config* config = nullptr;

	explicit Game(Config* cfg = nullptr);
};
