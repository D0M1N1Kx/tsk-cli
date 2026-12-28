cmake_minimum_required(VERSION 3.20)
project(tsk_cli VERSION 0.1.0 LANGUAGES CXX)

include(FetchContent)
FetchContent_Declare(
	json
	URL https://github.com/nlohmann/json/archive/refs/tags/v3.12.0.tar.gz
	DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(json)

add_executable(tsk 
	src/main.cpp
	src/storage/JsonStorage.cpp
	src/core/TaskManager.cpp
	src/cli/CliParser.cpp
	src/cli/Renderer.cpp
)

target_compile_features(tsk PRIVATE cxx_std_20)
set_target_properties(tsk PROPERTIES
	CXX_EXTENSIONS OFF
)

if(MSVC)
	target_compile_options(tsk PRIVATE /W4 /permissive-)
else()
	target_compile_options(tsk PRIVATE -Wall -Wextra -Wpedantic)
endif()

target_link_libraries(tsk PRIVATE nlohmann_json::nlohmann_json)

include(GNUInstallDirs)
install(TARGETS tsk RUNTIME DESTINATION ${CMAKE_BINDIR})
