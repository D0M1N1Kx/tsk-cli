#pragma once

#include <memory>
#include <vector>

#include "Task.hpp"

#include "../storage/IStorage.hpp"

namespace tsk {

class TaskManager 
{
public:
	TaskManager(std::unique_ptr<IStorage> storage);
private:
	std::unique_ptr<IStorage> storage_;
	std::vector<Task> tasks_;
};

}
