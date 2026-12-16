cmake_minimum_required(VERSION 3.16)
project(RobotArena CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(robot_arena
	src/main.cpp
	src/ability_factory.cpp
	src/ability_menu.cpp
	src/ability_system.cpp
	src/application.cpp
	src/around_strike.cpp
	src/battle.cpp
	src/burning.cpp
	src/cell.cpp
	src/cell_status_placer.cpp
	src/command.cpp
	src/computer_controller.cpp
	src/computer_turn.cpp
	src/config_file.cpp
	src/controls_file.cpp
	src/default_palette.cpp
	src/far_strike.cpp
	src/field.cpp
	src/file_levels.cpp
	src/file_palette.cpp
	src/healing.cpp
	src/interactive_console.cpp
	src/key_bindings.cpp
	src/key_names.cpp
	src/keyboard_input.cpp
	src/level.cpp
	src/level_generator.cpp
	src/level_reader.cpp
	src/menu_selector.cpp
	src/movement_system.cpp
	src/overload.cpp
	src/player_turn.cpp
	src/position.cpp
	src/random_generator.cpp
	src/robot.cpp
	src/robot_factory.cpp
	src/save_reader.cpp
	src/save_system.cpp
	src/save_writer.cpp
	src/shield.cpp
	src/slowdown.cpp
	src/status_factory.cpp
	src/target_selector.cpp
	src/teleport.cpp
	src/token_reader.cpp
)

if(MSVC)
	target_compile_options(robot_arena PRIVATE /W4)
else()
	target_compile_options(robot_arena PRIVATE -Wall -Wextra -pedantic)
endif()
