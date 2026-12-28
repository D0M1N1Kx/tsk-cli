#include <stdexcept>
#include <string>
#include <string_view>

#include "CliParser.hpp"


namespace tsk {
namespace {
	void parse_add_flags(int argc, char** argv, int start_index, TaskFields& out) {

	}

	void parse_edit_flags(int argc, char** argv, int start_index, EditFields& out) {

	}

	void parse_filter_flags(int argc, char** argv, int start_index, FilterTasksOptions& out) {

	}

	void parse_search_flags(int argc, char** argv, int start_index, SearchTasksOptions& out) {

	}
}

	ParsedCommand CliParser::parse(int argc, char **argv) {
		ParsedCommand cmd{};
		if (argc <= 1) {
			return cmd;
		}

		const std::string_view subcmd = argv[1];
		if (subcmd == "add") {
			cmd.type = CommandType::Add;
			if (argc < 3) {
				throw std::invalid_argument("Expected: add <title> [options]");
			}
			cmd.title = argv[2];
			parse_add_flags(argc, argv, 3, cmd.add_fields);
			return cmd;
		} else if (subcmd == "list") {
			cmd.type = CommandType::List;
			if (argc < 3) {
				throw std::invalid_argument("Expected: list [options]");
			}
			parse_filter_flags(argc, argv, 2, cmd.filter_options);
			return cmd;
		} else if (subcmd == "search") {
			cmd.type = CommandType::Search;
			if (argc < 3) {
				throw std::invalid_argument("Expected: search [options]");
			}
			parse_search_flags(argc, argv, 2, cmd.search_options);
			return cmd;
		} else if (subcmd == "done") {
			cmd.type = CommandType::Done;
			if (argc < 3) {
				throw std::invalid_argument("Expected: done <id>");
			}
			cmd.id = std::stoull(argv[2]);
			if (cmd.id <= 0) {
				throw std::invalid_argument("Invalid id");
			}
			return cmd;
		} else if (subcmd == "undo") {
			cmd.type = CommandType::Undo;
			if (argc < 3) {
				throw std::invalid_argument("Expected: undo <id>");
			}
			cmd.id = std::stoull(argv[2]);
			if (cmd.id <= 0) {
				throw std::invalid_argument("Invalid id");
			}
			return cmd;
		} else if (subcmd == "edit") {
			cmd.type = CommandType::Edit;
			if (argc < 3) {
				throw std::invalid_argument("Expected: edit <id> [options]");
			}
			cmd.id = std::stoull(argv[2]);
			if (cmd.id <= 0) {
				throw std::invalid_argument("Invalid id");
			}
			parse_edit_flags(argc, argv, 3, cmd.edit_fields);
			return cmd;
		} else if (subcmd == "rm") {
			cmd.type = CommandType::Remove;
			if (argc < 3) {
				throw std::invalid_argument("Expected: remove <id>");
				cmd.id = std::stoull(argv[2]);
				if (cmd.id <= 0) {
					throw std::invalid_argument("Invalid id");
				}
				return cmd;
			}
		} else if (subcmd == "clear") {
			cmd.type = CommandType::Clear;
		} else {
			throw std::invalid_argument("Unknown command: " + std::string{subcmd});
		}

		return cmd;
	}
}
