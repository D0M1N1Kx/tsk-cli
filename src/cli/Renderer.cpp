#include <cstddef>
#include <ostream>
#include <string>
#include <vector>

#include "Renderer.hpp"


namespace tsk {
namespace {
	std::string join_tags(const std::vector<std::string>& tags) {
		if (tags.empty()) {
			return "-";
		}
		std::string out;
		for (size_t i = 0; i < tags.size(); i++) {
			if (i > 0) out += ", ";
			out += tags[i];
		}
		return out;
	}
	std::string truncate_ascii(std::string_view text, size_t max_len) {
		if (text.size() <= max_len) {
			return std::string{text};
		}
		if (max_len <= 1) {
			return std::string{text.substr(0, max_len)};
		}
		return std::string{text.substr(0, max_len -1)} + "~";
	}

	std::string pad_right(std::string_view text, size_t width) {
		std::string out{text};
		if (out.size() < width) {
			out.append(width - out.size(), ' ');
		}
		return out;
	}

	void print_border(std::ostream& out, const std::vector<size_t>& widths, char left, char mid, char right, char fill) {
		out << left;
		for (size_t i = 0; i < widths.size(); i++) {
			out << std::string(widths[i] + 2, fill);
			out << (i + 1 < widths.size() ? mid : right);
		}
		out << '\n';
	}

	void print_row(std::ostream& out, const std::vector<std::string>& cells, const std::vector<size_t>& widths) {
		out << '|';
		for (size_t i = 0; i < widths.size(); i++) {
			const std::string clipped = truncate_ascii(cells[i], widths[i]);
			out << ' ' << pad_right(clipped, widths[i]) << " |";
		}
		out << '\n';
	}
}
	void Renderer::render_tasks(const std::vector<Task> &tasks, std::ostream &out) const {
		if (tasks.empty()) {
			out << "No tasks found.\n";
			return;
		}

		const std::vector<size_t> widths{4, 6, 6, 10, 14, 24, 28};
		const std::vector<std::string> headers{
			"ID", "PRIO", "STATUS", "DUE", "TAGS", "TITLE", "DESCRIPTION"
		};

		print_border(out, widths, '+', '+', '+', '-');
		print_row(out, headers, widths);
		print_border(out, widths, '+', '+', '+', '-');

		for (const auto& task : tasks) {
			std::string prio = "med";
			if (task.priority == Priority::LOW) prio = "low";
			else if (task.priority == Priority::HIGH) prio = "high";

			std::string status = task.completed ? "done" : "open";

			std::string due = "-";
			if (task.due_date.has_value()) {
				const auto d = *task.due_date;
				due = std::format("{:04d}-{:02d}-{:02d}",
						static_cast<int>(d.year()),
						static_cast<unsigned>(d.month()),
						static_cast<unsigned>(d.day()));
			}

			const std::string tags = join_tags(task.tags);
			const std::string desc = task.description.has_value() ? *task.description : "-";

			const std::vector<std::string> row{
				std::to_string(task.id),
				prio,
				status,
				due,
				tags,
				task.title,
				desc
			};
			print_row(out, row, widths);
		}

		print_border(out, widths, '+', '+', '+', '-');
	}
	void Renderer::render_task_detail(const Task& task, std::ostream& out) const {
		out << "#" << task.id << " " << task.title
	    		<< (task.completed ? " [done]" : " [open]") << '\n';
		if (task.description.has_value()) {
			out << "  Desc: " << *task.description << '\n';
		}
		if (!task.tags.empty()) {
			out << "  Tags: ";
			for (size_t i = 0; i < task.tags.size(); ++i) {
				if (i > 0) out << ", ";
				out << task.tags[i];
			}
			out << '\n';
		}
	}
}
