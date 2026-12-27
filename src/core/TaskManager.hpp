#pragma once

#include <cstdint>

#include <chrono>
#include <cstddef>
#include <memory>
#include <optional>
#include <string_view>
#include <vector>

#include "Task.hpp"

#include "../storage/IStorage.hpp"

namespace tsk {

struct TaskFields {
	std::optional<std::string> description{std::nullopt};
	Priority priority = Priority::MEDIUM;
	std::vector<std::string> tags{};
	std::optional<std::chrono::year_month_day> due_date{std::nullopt};
};

struct FilterTasksOptions {
	bool all = false;
	std::optional<Priority> priority{std::nullopt};
	std::vector<std::string> tags{};
	std::optional<std::chrono::year_month_day> due_date{std::nullopt};
	std::optional<std::chrono::system_clock::time_point> created_at{std::nullopt};
};

struct SearchTasksOptions {
	std::optional<std::string_view> title{std::nullopt};
	std::optional<std::string_view> description{std::nullopt};
};

struct EditFields {
	std::optional<std::string> title{std::nullopt};
	std::optional<std::string> description{std::nullopt};
	std::optional<Priority> priority = Priority::MEDIUM;
	std::optional<std::vector<std::string>> tags{};
	std::optional<std::chrono::year_month_day> due_date{std::nullopt};
};

class TaskManager
{
public:
	TaskManager(std::unique_ptr<IStorage> storage);

	Task add(std::string title, TaskFields fields = {});
	std::vector<Task> list(FilterTasksOptions options = {}) const;
	std::vector<Task> search(const SearchTasksOptions& options) const;
	void done(uint64_t id);
	void undo(uint64_t id);
	Task edit(uint64_t id, EditFields fields = {});
	void remove(uint64_t id);
	std::size_t clear();
private:
	std::unique_ptr<IStorage> storage_;
	std::vector<Task> tasks_;
};

}
