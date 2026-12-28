# tsk (`tsk_cli`)

A small command-line todo/task manager written in **C++20**. I built this project myself as a hands-on way to practice modern C++ basics—covering smart pointers, `std::optional`, `std::chrono` dates/parsing, `std::format`, `std::filesystem`, interfaces, and CMake.

Tasks are stored locally in a `tasks.json` file and rendered as a clean ASCII table in the terminal.

## Features

- **Manage tasks:** add, edit, complete (`done`), reopen (`undo`), remove (`remove` / `rm`), and clear all completed tasks (`clear`)
- **Metadata:** optional description, priority (`low`, `medium`, `high`), due date (`YYYY-MM-DD`), and multiple tags
- **Filter tasks:** list tasks by completion status (`--all`), priority, due date, creation timestamp, or tags
- **Search:** case-insensitive substring search across task titles and descriptions
- **JSON persistence:** automatic loading and saving to `tasks.json` via [`nlohmann/json`](https://github.com/nlohmann/json)

## Modern C++ Concepts Practiced

- **C++20 standard features:** `std::chrono::year_month_day`, `std::chrono::parse`, `std::format`, designated initializers, and `std::string_view::starts_with`
- **Value & string safety:** `std::optional` for nullable fields, `std::string_view` to avoid unnecessary copies, and `enum class` for strong typing (`Priority`, `CommandType`)
- **Ownership & abstraction:** `std::unique_ptr<IStorage>` for dependency injection, separating core logic (`TaskManager`) from persistence (`JsonStorage`)
- **Filesystem & error handling:** `std::filesystem::path` for file operations and standard exceptions (`std::invalid_argument`, `std::out_of_range`, `std::runtime_error`)
- **Build & warnings:** CMake 3.20+ with `FetchContent` and strict warning flags (`-Wall -Wextra -Wpedantic` / `/W4 /permissive-`)

## Requirements

- **CMake** 3.20 or newer
- A **C++20**-compatible compiler (GCC, Clang, or MSVC) with `std::format` and `std::chrono::parse` support
- Internet access on first configure (CMake fetches `nlohmann/json` v3.12.0 automatically via `FetchContent`)

## Building

```bash
cmake -S . -B build
cmake --build build
```

The compiled executable will be at `build/tsk`.

Optionally, install it:

```bash
cmake --install build
```

## Usage

```text
tsk add <title> [--desc <text>] [--prio low|medium|high] [--due YYYY-MM-DD] [--tag <t>...]
tsk list [--all] [--prio low|medium|high] [--due YYYY-MM-DD] [--created <ISO-UTC>] [--tag <t>...]
tsk search [--title <q>] [--desc <q>]
tsk edit <id> [--title <text>] [--desc <text>] [--prio low|medium|high] [--due YYYY-MM-DD] [--tag <t>...]
tsk done <id>
tsk undo <id>
tsk remove <id>   (alias: rm)
tsk clear
tsk help
```

> **Flag notes:**
> - `--desc` also accepts `--description`, and `--prio` also accepts `--priority`.
> - `--tag` accepts one or more space-separated tags up to the next `--` flag.
> - `tsk list` currently expects at least one option (for example, `--all` or `--prio high`).
> - `tsk clear` deletes all tasks marked as completed.

### Examples

```bash
# Add a new task
./build/tsk add "Study C++20 chrono" --desc "Try year_month_day and parse" --prio high --due 2026-12-31 --tag cpp study

# List all tasks (including completed ones)
./build/tsk list --all

# Filter open tasks by priority and tag
./build/tsk list --prio high --tag cpp

# Search by title or description (case-insensitive)
./build/tsk search --title chrono

# Edit an existing task
./build/tsk edit 1 --prio medium --due 2027-01-05

# Mark a task as done, reopen it, or remove it
./build/tsk done 1
./build/tsk undo 1
./build/tsk rm 1

# Remove all completed tasks
./build/tsk clear
```

## Project Structure

```text
tsk_cli/
├── CMakeLists.txt
└── src/
    ├── main.cpp                 # Entry point, command dispatch, help text
    ├── cli/
    │   ├── CliParser.{hpp,cpp}  # Argument & flag parsing
    │   └── Renderer.{hpp,cpp}   # ASCII table and task detail output (generated with Gemini)
    ├── core/
    │   ├── Task.hpp             # Task struct and Priority enum class
    │   └── TaskManager.{hpp,cpp}# Task CRUD, filtering, and search logic
    └── storage/
        ├── IStorage.hpp         # Abstract storage interface
        └── JsonStorage.{hpp,cpp}# JSON file persistence (nlohmann/json)
```

## Data Storage

By default, tasks are read from and saved to `tasks.json` in the current working directory. Each file stores a `nextId` counter and an `items` array:

```json
{
  "nextId": 2,
  "items": [
    {
      "id": 1,
      "title": "Study C++20 chrono",
      "description": "Try year_month_day and parse",
      "completed": false,
      "priority": "high",
      "tags": ["cpp", "study"],
      "dueDate": "2026-12-31",
      "createdAt": "2026-12-28T18:37:33Z"
    }
  ]
}
```

## Credits

- [`nlohmann/json`](https://github.com/nlohmann/json) for JSON parsing and serialization.
- `src/cli/Renderer.hpp` and `src/cli/Renderer.cpp` were generated with Gemini to handle ASCII table rendering.
