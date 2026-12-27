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
}
