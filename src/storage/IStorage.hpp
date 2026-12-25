#pragma once

#include <optional>
#include <vector>

#include "../core/Task.hpp"

namespace tsk {

struct IStorage {
	virtual ~IStorage() = default;

	virtual std::optional<std::vector<Task>> load() = 0;
	virtual void save(const std::vector<Task>& tasks) = 0;
};

}
