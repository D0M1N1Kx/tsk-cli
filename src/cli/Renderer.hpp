#pragma once

#include <ostream>
#include <vector>

#include "../core/Task.hpp"

namespace tsk {

class Renderer {
public:
	void renderer_tasks(const std::vector<Task>& tasks, std::ostream& out) const;
	void render_task_detail(const Task& task, std::ostream& out) const;
};

}
