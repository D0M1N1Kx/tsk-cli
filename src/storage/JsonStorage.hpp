#pragma once

#include <filesystem>
#include <optional>
#include <vector>

#include "IStorage.hpp"

namespace tsk {

struct JsonStorage : IStorage {
	JsonStorage(std::filesystem::path file_path);

	std::optional<std::vector<Task>> load() override;
	void save(const std::vector<Task>& tasks) override;
private:
	std::filesystem::path file_path_;
};

}
