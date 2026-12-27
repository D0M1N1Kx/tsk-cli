#pragma once

#include <chrono>
#include <memory>
#include <optional>
#include <vector>

#include "Task.hpp"

#include "../storage/IStorage.hpp"

namespace tsk {

struct AddTaskOptions {
	std::optional<std::string> description{std::nullopt};
	Priority priority = Priority::MEDIUM;
	std::vector<std::string> tags{};
	std::optional<std::chrono::year_month_day> due_date = std::nullopt;
};

struct FilterTasksOptions {
	bool all = false;
	std::optional<Priority> priority = std::nullopt;
	std::vector<std::string> tags{};
	std::optional<std::chrono::year_month_day> due_date = std::nullopt;
	std::optional<std::chrono::system_clock::time_point> created_at = std::nullopt;
};

class TaskManager 
{
public:
	TaskManager(std::unique_ptr<IStorage> storage);

	Task add_task(std::string title, AddTaskOptions options = {});
	std::vector<Task> list(FilterTasksOptions options = {}) const;
private:
	std::unique_ptr<IStorage> storage_;
	std::vector<Task> tasks_;
};

}
