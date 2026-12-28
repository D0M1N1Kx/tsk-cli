#include <exception>
#include <iostream>
#include <stdexcept>

#include "cli/CliParser.hpp"

#include "core/TaskManager.hpp"

#include "storage/JsonStorage.hpp"

int main(int argc, char* argv[]) {
	try {
		tsk::ParsedCommand cmd = tsk::CliParser::parse(argc, argv);
		auto storage = std::make_unique<tsk::JsonStorage>("tasks.json");
		tsk::TaskManager manager{std::move(storage)};

		if (cmd.type == tsk::CommandType::Add) {
			manager.add(cmd.title, cmd.add_fields);
		} else if (cmd.type == tsk::CommandType::Edit) {
			manager.edit(cmd.id, cmd.edit_fields);
		} else if (cmd.type == tsk::CommandType::Clear) {
			manager.clear();
		} else if (cmd.type == tsk::CommandType::Remove) {
			manager.remove(cmd.id);
		} else if (cmd.type == tsk::CommandType::Done) {
			manager.done(cmd.id);
		} else if (cmd.type == tsk::CommandType::Undo) {
			manager.undo(cmd.id);
		} else if (cmd.type == tsk::CommandType::Search) {
			manager.search(cmd.search_options);
		} else if (cmd.type == tsk::CommandType::List) {
			manager.list(cmd.filter_options);
		} else if (cmd.type == tsk::CommandType::Help) {
			std::cout << "HELP" << '\n';
		} else {
			throw std::invalid_argument("Invalid command");
		}
	} catch (const std::exception& ex) {
		std::cerr << ex.what() << '\n';
		return 1;
	}

	return 0;
}
