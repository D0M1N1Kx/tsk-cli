#include <cstddef>
#include <string>
#include <vector>

#include "Renderer.hpp"


namespace tsk {
	void Renderer::renderer_tasks(const std::vector<Task> &tasks, std::ostream &out) const {
		if (tasks.empty()) {
			out << "No tasks found.\n";
			return;
		}

		const std::vector<size_t> widths{4, 4, 6, 10, 32};
		const std::vector<std::string> headers{"ID", "PRIO", "STATUS", "DUE", "TAGS", "TITLE", "DESCRIPTION"};
	}
}
