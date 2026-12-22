#include "cli/cli.hpp"

#include <iostream>
#include <string_view>

namespace {

void print_help() {
	std::cout
		<< "Usage: matrix [OPTIONS]\n"
		<< "\n"
		<< "Options:\n"
		<< "  -h, --help          Show this help\n"
	;
}

} // namespace

int run_cli(int argc, char** argv) {
	CliOptions options;

	// Parse arguments
	for (int i = 1; i < argc; ++i) {
		const std::string_view arg = argv[i];

		if (arg == "-h" || arg == "--help") {
			print_help();
			return 0;
		}
	}

	return 0;
}
