#include <cctype>

#include <chrono>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string_view>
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

	std::string to_lower(std::string_view text) {
		std::string out{text};
		for (char& ch : out) {
			ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
		}
		return out;
	}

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

	std::vector<Task> TaskManager::search(const SearchTasksOptions &options) const {
		if (!options.title.has_value() && !options.description.has_value())
			throw std::invalid_argument("There must be a title or description for the search.");

		std::optional<std::string> title_needle;
		if (options.title.has_value() && !options.title->empty())
			title_needle = to_lower(*options.title);

		std::optional<std::string> desc_needle;
		if (options.description.has_value() && !options.description->empty())
			desc_needle = to_lower(*options.description);

		std::vector<Task> tasks{};
		for (const auto& task : tasks_) {
			bool matches = false;

			if (title_needle.has_value()) {
				const std::string lower_title = to_lower(task.title);
				if (lower_title.find(*title_needle) != std::string::npos)
					matches = true;
			}

			if (!matches && desc_needle.has_value() && task.description.has_value()) {
				const std::string lower_desc = to_lower(*task.description);
				if (lower_desc.find(*desc_needle) != std::string::npos)
					matches = true;
			}

			if (matches) {
				tasks.push_back(task);
			}
		}
		

		return tasks;
	}

	void TaskManager::done(uint64_t id) {
		for (size_t i = 0; i < tasks_.size(); i++) {
			if (id != tasks_[i].id) continue;

			tasks_[i].completed = true;
			storage_->save(tasks_);
			return;
		}

		throw std::out_of_range("Task not found.");
	}

	void TaskManager::undo(uint64_t id) {
		for (size_t i = 0; i < tasks_.size(); i++) {
			if (id != tasks_[i].id) continue;

			tasks_[i].completed = false;
			storage_->save(tasks_);
			return;
		}

		throw std::out_of_range("Task not found.");
	}

	Task TaskManager::edit(uint64_t id, EditFields fields) {
		for (size_t i = 0; i < tasks_.size(); i++) {
			if (id != tasks_[i].id) continue;
			
			if (fields.title.has_value()) {
				if (fields.title.value().empty())
					throw std::invalid_argument("Title must be 1 character long.");

				tasks_[i].title = fields.title.value();
			}

			if (fields.description.has_value()) {
				tasks_[i].description = fields.description.value();
			}

			if (fields.priority.has_value())
				tasks_[i].priority = fields.priority.value();

			if (fields.tags.has_value()) {
				tasks_[i].tags = *fields.tags;
			}

			if (fields.due_date.has_value()) {
				tasks_[i].due_date = fields.due_date.value();
			}

			storage_->save(tasks_);

			return tasks_[i];
		}

		throw std::out_of_range("Task not found.");
	}

	void TaskManager::remove(uint64_t id) {
		for (size_t i = 0; i < tasks_.size(); i++) {
			if (id != tasks_[i].id) continue;

			tasks_.erase(tasks_.begin() + i);
			storage_->save(tasks_);
			return;
		}

		throw std::out_of_range("Task not found.");
	}

	size_t TaskManager::clear() {
		size_t erased{0};
		for (size_t i = 0; i < tasks_.size(); i++) {
			if (!tasks_[i].completed) continue;

			tasks_.erase(tasks_.begin() + i);
			erased++;
			i--;
		}

		if (erased > 0) storage_->save(tasks_);

		return erased;
	}
}
