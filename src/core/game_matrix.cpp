#include "core/game_matrix.hpp"
#include <any>
#include <iostream>
#include <memory>
#include <string>

GameMatrix::GameMatrix(
	double size,
	unsigned int deep
) {

	Segment* current = &root;

	for (unsigned int i = 0; i <= deep; ++i) {
		auto game = std::make_unique<Game>();
		Game* game_ptr = game.get();
		games.push_back(std::move(game));

		auto matrix = std::make_unique<Matrix>();
		Matrix* matrix_ptr = matrix.get();
		matrices.push_back(std::move(matrix));

		current->game = game_ptr;
		current->matrix = matrix_ptr;

		if (i < deep) {
			current->matrix->data[std::vector<std::size_t>{0, 0, 0}] = Segment{};
			current = &std::any_cast<Segment&>(
				current->matrix->data[std::vector<std::size_t>{0, 0, 0}]
			);
			size /= 2.0;
		}
	}
}

void GameMatrix::print(unsigned int level) const {
	auto indent = [](unsigned int n) {
		return std::string(static_cast<std::size_t>(n) * 2, ' ');
	};
	auto print_segment = [&](
		auto&& self,
		const Segment& segment,
		unsigned int depth
	) -> void {
		std::cout
			<< indent(depth)
			<< "Segment {\n"
		;
		if (segment.game) {
			std::cout
				<< indent(depth + 1)
				<< "Game { size: "
				<< " }\n"
			;
		} else {
			std::cout
				<< indent(depth + 1)
				<< "Game: nullptr\n"
			;
		}
		if (segment.matrix) {
			std::cout
				<< indent(depth + 1)
				<< "Matrix {\n"
			;
			for (const auto& [index, value] : segment.matrix->data) {
				std::cout << indent(depth + 2) << '[';

				for (std::size_t i = 0; i < index.size(); ++i) {
					if (i > 0)
						std::cout << ", ";
					std::cout << index[i];
				}

				std::cout << "] ";

				if (value.type() == typeid(Segment)) {
					std::cout << '\n';
					self(self, std::any_cast<const Segment&>(value), depth + 3);
				} else {
					std::cout << "Unknown type: " << value.type().name()
							  << '\n';
				}
			}
			std::cout
				<< indent(depth + 1)
				<< "}\n"
			;
		} else {
			std::cout
				<< indent(depth + 1)
				<< "Matrix: nullptr\n"
			;
		}
		std::cout
			<< indent(depth)
			<< "}\n"
		;
	};
	print_segment(print_segment, root, level);
}
