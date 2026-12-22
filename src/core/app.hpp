#pragma once

#include <functional>
#include <memory>
#include <vector>
#include "config/config.hpp"
#include "core/game_matrix.hpp"

struct AppState {
	Config& config;

	std::vector<std::unique_ptr<GameMatrix>> game_matrices;
	std::unique_ptr<GameMatrix> draft_game_matrix;
	GameMatrix* active_game_matrix = nullptr;

	explicit AppState(Config& cfg) : config(cfg) {}

	std::function<void()> request_redraw;
	void redraw() const {
		if (request_redraw) request_redraw();
	}

	void request_quit();
	void apply_from_config();
	void clear_active();
	void clear_all();
	void clear_last();

private:

	template <typename Container, typename T>
	void clear_container_active(Container& items, T*& active) {
		if (!active || items.empty()) return;
		for (auto it = items.begin(); it != items.end(); ++it) {
			if (it->get() == active) {
				active = nullptr;
				items.erase(it);
				return;
			}
		}
	}

	template <typename Container, typename T>
	void clear_container_last(Container& items, T*& active) {
		if (items.empty()) return;
		if (active == items.back().get()) {
			active = nullptr;
		}
		items.pop_back();
	}
};

int run_application(int argc, char** argv, AppState& state, Config& config);
