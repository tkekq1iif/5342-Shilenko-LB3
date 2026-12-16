#ifndef INTERACTIVE_CONSOLE_H_
#define INTERACTIVE_CONSOLE_H_

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <termios.h>
#endif

class InteractiveConsole {
public:
	InteractiveConsole();
	~InteractiveConsole();

	InteractiveConsole(const InteractiveConsole&) = delete;
	InteractiveConsole& operator=(const InteractiveConsole&) = delete;

private:
	bool is_mode_changed_ = false;
#ifdef _WIN32
	DWORD saved_input_mode_ = 0;
	DWORD saved_output_mode_ = 0;
#else
	termios saved_settings_{};
#endif
};

#endif  
