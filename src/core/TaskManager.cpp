#include <chrono>
#include <memory>
#include <stdexcept>
#include <utility>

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
}
