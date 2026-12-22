#pragma once

#include <memory>
#include <vector>
#include "core/matrix.hpp"
#include "core/game.hpp"

struct Segment {
	Game* game = nullptr;
	Matrix* matrix = nullptr;
};

class GameMatrix {
  public:
	Segment root;
	std::vector<std::unique_ptr<Matrix>> matrices;
	std::vector<std::unique_ptr<Game>> games;

	GameMatrix(double size, unsigned int deep);

	void print(unsigned int level = 0) const;
};
