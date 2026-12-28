#include <exception>
#include <iostream>

#include "cli/CliParser.hpp"

int main(int argc, char* argv[]) {
	try {
		tsk::ParsedCommand cmd = tsk::CliParser::parse(argc, argv);
	} catch (const std::exception& ex) {
		std::cerr << ex.what() << '\n';
		return 1;
	}

	return 0;
}
