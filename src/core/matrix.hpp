#pragma once

#include <any>
#include <cstddef>
#include <functional>
#include <unordered_map>
#include <vector>

struct VectorHash {
	std::size_t operator()(const std::vector<std::size_t>& v) const {
		std::size_t seed = 0;
		for (const auto& value : v) {
			seed ^=
				std::hash<std::size_t>{}(value)
				+ static_cast<std::size_t>(0x9e3779b9)
				+ (seed << 6)
				+ (seed >> 2)
			;
		}
		return seed;
	}
};

class Matrix {
public:
	std::unordered_map<
		std::vector<std::size_t>,
		std::any,
		VectorHash
	> data;
};
