#include <chrono>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>

#include "CliParser.hpp"


namespace tsk {
namespace {
	std::string_view require_value(int argc, char** argv, int& i, std::string_view flag) {
		if (i + 1 >= argc) {
			throw std::invalid_argument("Missing value for flag: " + std::string{flag});
		}
		i++;
		return argv[i];
	}

	Priority parse_priority(std::string_view s) {
		if (s == "low") {
			return Priority::LOW;
		} else if (s == "medium") {
			return Priority::MEDIUM;
		} else if (s == "high") {
			return Priority::HIGH;
		}
		throw std::invalid_argument("Invalid priority: " + std::string{s});
	}

	std::optional<std::chrono::system_clock::time_point> parse_timestamp(std::string_view s) {
		std::istringstream iss{std::string{s}};
		std::chrono::system_clock::time_point tp{};

		iss >> std::chrono::parse("%Y-%m-%dT%H:%M:%SZ", tp);
		if (iss.fail()) {
			return std::nullopt;
		}

		return tp;
	}

	std::optional<std::chrono::year_month_day> parse_due_date(std::string_view s) {
		std::istringstream iss{std::string{s}};
		std::chrono::year_month_day ymd{};

		iss >> std::chrono::parse("%Y-%m-%d", ymd);
		if (iss.fail() || !ymd.ok()) {
			return std::nullopt;
		}

		return ymd;
	}

	void parse_add_flags(int argc, char** argv, int start_index, TaskFields& out) {
		for (int i = start_index; i < argc; i++) {
			const std::string_view arg = argv[i];

			if (arg == "--desc" || arg == "--description") {
				out.description = std::string{require_value(argc, argv, i, arg)};
			} else if (arg == "--tag") {
				out.tags.push_back(std::string{require_value(argc, argv, i, arg)});

				while (i + 1 < argc && !std::string_view{argv[i + 1]}.starts_with("--")) {
					i++;
					out.tags.push_back(std::string{argv[i]});
				}
			} else if (arg == "--due") {
				const auto raw_due = require_value(argc, argv, i, arg);
				const auto parsed_due = parse_due_date(raw_due);
				if (!parsed_due.has_value()) {
					throw std::invalid_argument("Invalid due date (expected YYYY-MM-DD)");
				}
				out.due_date = parsed_due;
			} else if (arg == "--prio" || arg == "--priority") {
				out.priority = parse_priority(require_value(argc, argv, i, arg));
			} else {
				throw std::invalid_argument("Unknown option: " + std::string{arg});
			}
		}
	}

	void parse_edit_flags(int argc, char** argv, int start_index, EditFields& out) {
		for (int i = start_index; i < argc; i++) {
			const std::string_view arg = argv[i];

			if (arg == "--title") {
				out.title = std::string{require_value(argc, argv, i, arg)};
			} else if (arg == "--desc" || arg == "--description") {
				out.description = std::string{require_value(argc, argv, i, arg)};
			} else if (arg == "--prio" || arg == "--priority") {
				out.priority = parse_priority(require_value(argc, argv, i, arg));
			} else if (arg == "--due") {
				const auto raw_due = require_value(argc, argv, i, arg);
				const auto parsed_due = parse_due_date(raw_due);
				if (!parsed_due.has_value()) {
					throw std::invalid_argument("Invalid due date (expected YYYY-MM-DD)");
				}
				out.due_date = parsed_due;
			} else if (arg == "--tag") {
				if (!out.tags.has_value()) {
					out.tags.emplace();
				}
				out.tags->push_back(std::string{require_value(argc, argv, i, arg)});
				
				while(i + 1 < argc && !std::string_view{argv[i + 1]}.starts_with("--")) {
					i++;
					out.tags->push_back(std::string{argv[i]});
				}
			} else {
				throw std::invalid_argument("Unknown option: " + std::string{arg});
			}
		}
	}

	void parse_filter_flags(int argc, char** argv, int start_index, FilterTasksOptions& out) {
		for (int i = start_index; i < argc; i++) {
			const std::string_view arg = argv[i];

			if (arg == "--all") {
				out.all = true;
			} else if (arg == "--tag") {
				out.tags.push_back(std::string{require_value(argc, argv, i, arg)});

				while (i + 1 < argc && !std::string_view{argv[i + 1]}.starts_with("--")) {
					i++;
					out.tags.push_back(std::string{argv[i]});
				}
			} else if (arg == "--due") {
				out.due_date = parse_due_date(require_value(argc, argv, i, arg));
			} else if (arg == "--created") {
				out.created_at = parse_timestamp(require_value(argc, argv, i, arg));
			} else if (arg == "--prio" || arg == "--priority") {
				out.priority = parse_priority(require_value(argc, argv, i, arg));
			} else {
				throw std::invalid_argument("Unknown option: " + std::string{arg});
			}
		}
	}

	void parse_search_flags(int argc, char** argv, int start_index, SearchTasksOptions& out) {
		for (int i = start_index; i < argc; i++) {
			const std::string_view arg{argv[i]};

			if (arg == "--title") {
				out.title = std::string{require_value(argc, argv, i, arg)};
			} else if (arg == "--desc" || arg == "--description") {
				out.description = std::string{require_value(argc, argv, i, arg)};
			} else {
				throw std::invalid_argument("Unknown option: " + std::string{arg});
			}
		}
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
		} else if (subcmd == "rm" || subcmd == "remove") {
			cmd.type = CommandType::Remove;
			if (argc < 3) {
				throw std::invalid_argument("Expected: remove <id>");	
			}
			cmd.id = std::stoull(argv[2]);
			if (cmd.id <= 0) {
				throw std::invalid_argument("Invalid id");
			}
			return cmd;
		} else if (subcmd == "clear") {
			cmd.type = CommandType::Clear;
			return cmd;
		} else if (subcmd == "help") {
			cmd.type = CommandType::Help;
			return cmd;
		} else {
			throw std::invalid_argument("Unknown command: " + std::string{subcmd});
		}

		return cmd;
	}
}
