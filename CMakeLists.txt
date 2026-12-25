cmake_minimum_required(VERSION 3.20)
project(tsk_cli VERSION 0.1.0 LANGUAGES CXX)

add_executable(tsk src/main.cpp)

target_compile_features(tsk PRIVATE cxx_std_20)
set_target_properties(tsk PROPERTIES
	CXX_EXTENSIONS OFF
)

if(MSVC)
	target_compile_options(tsk PRIVATE /W4 /permissive-)
else()
	target_compile_options(tsk PRIVATE -Wall -Wextra -Wpedantic)
endif()

include(GNUInstallDirs)
install(TARGETS tsk RUNTIME DESTINATION ${CMAKE_BINDIR})
