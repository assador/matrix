#pragma once

#include <string>

std::string resolve_config_path();

class Config {
public:
	std::string zaebis = "zaebis";

	bool load_from_file(const std::string& filepath);
};
