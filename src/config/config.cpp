#include "config/config.hpp"
#include <filesystem>
#include <iostream>
#include <string>
#include <gtk/gtk.h>
#include <yaml-cpp/yaml.h>

namespace fs = std::filesystem;

fs::path get_executable_dir() {
	char result[PATH_MAX];
	ssize_t count = readlink("/proc/self/exe", result, PATH_MAX);
	if (count != -1) return fs::path(std::string(result, count)).parent_path();
	return fs::current_path();
}

std::string resolve_config_path() {
	if (const char* home = std::getenv("HOME")) {
		fs::path xdg_path = fs::path(home) / ".config" / "matrix" / "matrix.yaml";
		if (fs::exists(xdg_path)) return xdg_path.string();
		fs::path home_path = fs::path(home) / ".matrix.yaml";
		if (fs::exists(home_path)) return home_path.string();
	}
	if (fs::exists("/etc/matrix/matrix.yaml")) {
		return "/etc/matrix/matrix.yaml";
	}
	fs::path exe_dir_config = get_executable_dir() / "matrix.yaml";
	if (fs::exists(exe_dir_config)) return exe_dir_config.string();
	return "matrix.yaml";
}

bool Config::load_from_file(const std::string& filepath) {
	try {
		YAML::Node doc = YAML::LoadFile(filepath);

		if (doc["zaebis"]) {
			zaebis = doc["zaebis"].as<std::string>();
		}

		return true;
	} catch (const std::exception& e) {
		std::cerr << "Failed to load config " << filepath << ": " << e.what() << "\n";
		std::cerr << "We use built-in defaults.\n";
		return false;
	}
}
