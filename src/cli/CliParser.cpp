#include <stdexcept>
#include <string_view>

#include "CliParser.hpp"


namespace tsk {
	ParsedCommand CliParser::parse(int argc, char **argv) {
		ParsedCommand cmd{};
		if (argc <= 1) {
			return cmd;
		}

		const std::string_view subcmd = argv[1];
		if (subcmd == "add") {
			cmd.type = CommandType::Add;
		} else if (subcmd == "list") {
			cmd.type = CommandType::List;
		} else if (subcmd == "search") {
			cmd.type = CommandType::Search;
		} else if (subcmd == "done") {
			cmd.type = CommandType::Done;
		} else if (subcmd == "undo") {
			cmd.type = CommandType::Undo;
		} else if (subcmd == "edit") {
			cmd.type = CommandType::Edit;
		} else if (subcmd == "rm") {
			cmd.type = CommandType::Remove;
		} else if (subcmd == "clear") {
			cmd.type = CommandType::Clear;
		} else {
			throw std::invalid_argument("Unknown command: " + std::string{subcmd});
		}

		for (int i = 2; i < argc; i++) {
			const std::string_view arg = argv[i];
		}
		return cmd;
	}
}
