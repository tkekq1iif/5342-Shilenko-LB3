#include "interactive_console.h"
#include <unistd.h>

InteractiveConsole::InteractiveConsole() {
	if (!isatty(STDIN_FILENO) || tcgetattr(STDIN_FILENO, &saved_settings_) != 0) {
		return;
	}
	termios settings = saved_settings_;
	settings.c_lflag &= ~(ICANON | ECHO | ISIG);
	settings.c_cc[VMIN] = 1;
	settings.c_cc[VTIME] = 0;
	tcsetattr(STDIN_FILENO, TCSANOW, &settings);
	is_mode_changed_ = true;
}

InteractiveConsole::~InteractiveConsole() {
	if (is_mode_changed_) {
		tcsetattr(STDIN_FILENO, TCSANOW, &saved_settings_);
	}
}

