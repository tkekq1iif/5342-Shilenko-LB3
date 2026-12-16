#include <iostream>
#include <string>

#include "application.h"
#include "console_renderer.h"
#include "controls_file.h"
#include "file_palette.h"
#include "interactive_console.h"
#include "keyboard_input.h"

int main() {
	InteractiveConsole console;
	std::string notice;
	KeyBindings bindings = ControlsFile("config/controls.txt").Load(notice);
	KeyboardInput input(std::cin, bindings);
	ConsoleRenderer<FilePalette> renderer(std::cout, bindings, FilePalette("config/palette.txt", notice));
	Application application(input, renderer, notice, "config/levels.txt", "save.txt");
	application.Run();
	return 0;
}
