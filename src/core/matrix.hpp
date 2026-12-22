#pragma once

#include <any>
#include <unordered_map>
#include <cstddef>

class Matrix {
public:
	std::unordered_map<std::size_t, std::any> data;
};
