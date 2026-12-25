#include <utility>

#include "JsonStorage.hpp"


namespace tsk {
	JsonStorage::JsonStorage(std::filesystem::path file_path)
		: file_path_(std::move(file_path)) {}

	std::optional<std::vector<Task>> JsonStorage::load() {
		return std::nullopt;
	}

	void JsonStorage::save(const std::vector<Task>& tasks) {
		return;
	}
}
