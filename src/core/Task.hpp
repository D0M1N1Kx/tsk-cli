#pragma once

#include <cstdint>

#include <chrono>
#include <optional>
#include <string>
#include <vector>

namespace tsk {

enum class Priority { LOW, MEDIUM, HIGH };

struct Task {
	std::uint64_t id{0};
	std::string title;
	std::optional<std::string> description;
	bool completed{false};
	Priority priority{Priority::MEDIUM};
	std::vector<std::string> tags;
	std::optional<std::chrono::year_month_day> due_date;
	std::chrono::system_clock::time_point created_at;
};

}
