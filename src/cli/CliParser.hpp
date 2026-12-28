#pragma once

#include <cstdint>

#include <string>

#include "../core/TaskManager.hpp"

namespace tsk {

enum class CommandType {
	Add,
	List,
	Search,
	Done,
	Undo,
	Edit,
	Remove,
	Clear,
	Help
};

struct ParsedCommand {
	CommandType type{CommandType::Help};
	std::uint64_t id{0};
	std::string title;
	bool clear_done;
	TaskFields add_fields;
	EditFields edit_fields;
	FilterTasksOptions filter_options;
	SearchTasksOptions search_options;
};

struct CliParser {
	static ParsedCommand parse(int argc, char* argv[]);
};

}
