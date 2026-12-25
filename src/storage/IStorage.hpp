#pragma once

#include <optional>
#include <vector>

#include "../core/Task.hpp"

namespace tsk {

struct IStorage {
	virtual ~IStorage() = default;

	virtual std::optional<std::vector<tsk::Task>> load();
	virtual void save();
};

}
