#include <cstddef>
#include <ostream>
#include <string>
#include <vector>

#include "Renderer.hpp"


namespace tsk {
namespace {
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
	void Renderer::renderer_tasks(const std::vector<Task> &tasks, std::ostream &out) const {
		if (tasks.empty()) {
			out << "No tasks found.\n";
			return;
		}

		const std::vector<size_t> widths{4, 4, 6, 10, 32};
		const std::vector<std::string> headers{"ID", "PRIO", "STATUS", "DUE", "TAGS", "TITLE", "DESCRIPTION"};
	}
}
