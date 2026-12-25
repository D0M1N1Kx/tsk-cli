#include <cstdint>
#include <nlohmann/json.hpp>

#include <chrono>
#include <cstddef>
#include <filesystem>
#include <format>
#include <fstream>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>

#include "JsonStorage.hpp"


using json = nlohmann::json;

namespace tsk {
	JsonStorage::JsonStorage(std::filesystem::path file_path)
		: file_path_(std::move(file_path)) {}

	const char* to_string(Priority p) {
		switch (p) {
			case tsk::Priority::LOW: return "low";
			case tsk::Priority::MEDIUM: return "medium";
			case tsk::Priority::HIGH: return "high";
		}
	}

	std::string format_timestamp(std::chrono::system_clock::time_point tp) {
		const auto secs = std::chrono::floor<std::chrono::seconds>(tp);
		return std::format("{:%Y-%m-%dT%H:%M:%SZ}", secs);
	}

	std::optional<std::chrono::system_clock::time_point> parse_timestamp(const std::string& s) {
		std::istringstream iss{s};
		std::chrono::system_clock::time_point tp{};

		iss >> std::chrono::parse("%Y-%m-%dT%H:%M:%SZ", tp);
		if (iss.fail()) {
			return std::nullopt;
		}

		return tp;
	}

	std::optional<std::vector<Task>> JsonStorage::load() {
		return std::nullopt;
	}

	void JsonStorage::save(const std::vector<Task>& tasks) {
		std::error_code ec;
		const auto parent = file_path_.parent_path();

		if (!parent.empty() && !std::filesystem::exists(parent)) {
			if (!std::filesystem::create_directories(parent, ec)) {
				throw std::runtime_error(
						"Failed to create directory (" + parent.string() + "): " + ec.message()
				);
			}
		}

		std::ofstream outf{file_path_};
		if (!outf)
			throw std::runtime_error("Failed to open file to write: " + file_path_.string());

		uint64_t nextId = 0;
		for (size_t i = 0; i < tasks.size(); i++) {
			if (tasks[i].id > nextId)
				nextId = tasks[i].id;
		}

		json root = json::object();
		root["nextId"] = nextId + 1;
		root["items"] = json::array();

		for (size_t i = 0; i < tasks.size(); i++) {
			json item = json::object();

			item["id"] = tasks[i].id;
			item["title"] = tasks[i].title;

			if (tasks[i].description.has_value()) {
				item["description"] = tasks[i].description.value();
			} else {
				item["description"] = nullptr;
			}

			item["completed"] = tasks[i].completed;
			item["priority"] = to_string(tasks[i].priority);
			item["tags"] = tasks[i].tags;

			if (tasks[i].due_date.has_value()) {
				const auto due = tasks[i].due_date.value();
				const int year = static_cast<int>(due.year());
				const unsigned month = static_cast<unsigned>(due.month());
				const unsigned day = static_cast<unsigned>(due.day());

				item["dueDate"] = std::format("{:04d}-{:02d}-{:02d}", year, month, day);
			} else {
				item["dueDate"] = nullptr;
			}

			item["createdAt"] = format_timestamp(tasks[i].created_at);

			root["items"].push_back(item);
		}

		outf << root.dump(2) << '\n';
		outf.flush();

		if (!outf.good())
			throw std::runtime_error("An error occurred while writing JSON: " + file_path_.string());
	}
}
