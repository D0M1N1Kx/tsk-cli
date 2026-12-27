#include <chrono>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

#include "TaskManager.hpp"


namespace tsk {
	TaskManager::TaskManager(std::unique_ptr<IStorage> storage)
		: storage_(std::move(storage)) {
			if (!storage_)
				throw std::invalid_argument("Storage must not be null.");

			if (auto loaded = storage_->load(); loaded.has_value())
				tasks_ = std::move(*loaded);
		};

	Task TaskManager::add(std::string title, TaskFields fields) {
		if (title.length() <= 0)
			throw std::invalid_argument("Title must be at least 1 character long.");

		if (fields.description.has_value() && fields.description.value().length() == 0)
			throw std::invalid_argument("Description must be at least 1 character long.");

		Task t{
			.id = storage_->nextId(),
			.title = std::move(title),
			.description = std::move(fields.description),
			.priority = fields.priority,
			.tags = std::move(fields.tags),
			.due_date = fields.due_date,
			.created_at = std::chrono::system_clock::now()
		};

		tasks_.push_back(t);
		storage_->save(tasks_);

		return t;
	}

	std::vector<Task> TaskManager::list(FilterTasksOptions options) const {
		std::vector<Task> tasks{};

		for (size_t i = 0; i < tasks_.size(); i++) {
			if (!options.all && tasks_[i].completed)
				continue;

			if (options.priority.has_value() && tasks_[i].priority != *options.priority)
				continue;

			if (options.due_date.has_value() && tasks_[i].due_date != options.due_date)
				continue;

			if (options.created_at.has_value() && tasks_[i].created_at != *options.created_at)
				continue;

			if (!options.tags.empty()) {
				bool missing_tag = false;

				for (size_t j = 0; j < options.tags.size(); j++) {
					bool found = false;
					for (size_t k = 0; k < tasks_[i].tags.size(); k++) {
						if (tasks_[i].tags[k] == options.tags[j]) {
							found = true;
							break;
						}
					}

					if (!found) {
						missing_tag = true;
						break;
					}
				}

				if (missing_tag) continue;
			}

			tasks.push_back(tasks_[i]);
		}

		return tasks;
	}
}
