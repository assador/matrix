#pragma once

#include <memory>
#include <string>
#include <vector>
#include <unordered_set>
#include "core/matrix.hpp"
#include "core/game.hpp"

struct Segment {
	Game* game = nullptr;
	Matrix* matrix = nullptr;
	std::unordered_set<std::string> relation_ids;
};

class GameMatrix {
  public:
	Segment root;
	std::vector<std::unique_ptr<Matrix>> matrices;
	std::vector<std::unique_ptr<Game>> games;

	GameMatrix(double size, unsigned int deep);

	void print(unsigned int level = 0) const;
};
