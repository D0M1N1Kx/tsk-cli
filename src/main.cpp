#include <exception>
#include <iostream>
#include <stdexcept>

#include "cli/CliParser.hpp"
#include "cli/Renderer.hpp"

#include "core/TaskManager.hpp"

#include "storage/JsonStorage.hpp"

void print_help(std::ostream& out) {
	out << R"(tsk - CLI task manager

Usage:
  tsk add <title> [--desc <text>] [--prio low|medium|high] [--due YYYY-MM-DD] [--tag <t>...]
  tsk list [--all] [--prio low|medium|high] [--due YYYY-MM-DD] [--tag <t>...]
  tsk search [--title <q>] [--desc <q>]
  tsk edit <id> [--title <text>] [--desc <text>] [--prio low|medium|high] [--due YYYY-MM-DD] [--tag <t>...]
  tsk done <id>
  tsk undo <id>
  tsk remove <id>
  tsk clear
  tsk help
)";
}

int main(int argc, char* argv[]) {
	try {
		tsk::ParsedCommand cmd = tsk::CliParser::parse(argc, argv);
		auto storage = std::make_unique<tsk::JsonStorage>("tasks.json");
		tsk::TaskManager manager{std::move(storage)};
		tsk::Renderer renderer{};

		if (cmd.type == tsk::CommandType::Add) {
			const auto task = manager.add(cmd.title, cmd.add_fields);
			renderer.render_task_detail(task, std::cout);
		} else if (cmd.type == tsk::CommandType::Edit) {
			const auto task = manager.edit(cmd.id, cmd.edit_fields);
			renderer.render_task_detail(task, std::cout);
		} else if (cmd.type == tsk::CommandType::Clear) {
			const auto cleared = manager.clear();
			std::cout << "Cleared: " << cleared << ".\n";
		} else if (cmd.type == tsk::CommandType::Remove) {
			manager.remove(cmd.id);
			std::cout << "Removed #" << cmd.id << ".\n";
		} else if (cmd.type == tsk::CommandType::Done) {
			manager.done(cmd.id);
			std::cout << "Marked #" << cmd.id << " as done.\n";
		} else if (cmd.type == tsk::CommandType::Undo) {
			manager.undo(cmd.id);
			std::cout << "Marked #" << cmd.id << " as undone.\n";
		} else if (cmd.type == tsk::CommandType::Search) {
			const auto tasks = manager.search(cmd.search_options);
			renderer.render_tasks(tasks, std::cout);
		} else if (cmd.type == tsk::CommandType::List) {
			const auto tasks = manager.list(cmd.filter_options);
			renderer.render_tasks(tasks, std::cout);
		} else if (cmd.type == tsk::CommandType::Help) {
			print_help(std::cout);
		} else {
			throw std::invalid_argument("Invalid command");
		}
	} catch (const std::exception& ex) {
		std::cerr << ex.what() << '\n';
		return 1;
	}

	return 0;
}
