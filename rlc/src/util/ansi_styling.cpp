/*
 * Slop code by Google's Search AI because I _actually_ cannot be bothered
 * with platform-independent terminal crap.
 *
 * What it told me about the origin and license of this code is:
 *
 * """
 * The `supports_ansi_styling` function was written specifically for this
 * conversation as an original, self-contained example, so it does not come
 * from a third-party codebase or carry a restrictive software license.
 *
 * You are free to copy, modify, and use it in any personal, open-source, or
 * commercial C++ project without attribution or licensing obligations.
 * """
 *
 * If you think this is your code which AI regurgitated without permission,
 * reach out to <nullcaller@gmail.com> to have it removed at once.
 */

#include "ansi_styling.hpp"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string_view>

#ifdef _WIN32

#include <io.h>
#include <windows.h>
#define ISATTY _isatty
#define FILENO _fileno

#else

#include <unistd.h>
#define ISATTY isatty
#define FILENO fileno

#endif

namespace relogstd
{

bool ansi_styling_support = term_supports_ansi_styling();

bool
term_supports_ansi_styling()
{
	// Respect explicit user overrides
	const char* no_color = std::getenv("NO_COLOR");
	if(no_color && no_color[0] != '\0')
		return false;

	const char* force_color = std::getenv("FORCE_COLOR");
	if(force_color && force_color[0] != '\0')
		return true;

	// Ensure stdout is attached to an interactive terminal, not piped or redirected
	if(!ISATTY(FILENO(stdout)))
		return false;

#ifdef _WIN32
	// Enable ANSI escape sequences (SGR attributes) on Windows 10+
	HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
	if(hOut == INVALID_HANDLE_VALUE)
		return false;

	DWORD dwMode = 0;
	if(!GetConsoleMode(hOut, &dwMode))
		return false;

	// Return true only if Virtual Terminal Processing is supported and enabled
	dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
	return SetConsoleMode(hOut, dwMode) != 0;
#else
	// Check Unix/macOS TERM environment variable
	const char* term_env = std::getenv("TERM");
	if(!term_env || term_env[0] == '\0')
		return false;

	std::string_view term(term_env);
	if(term == "dumb" || term == "unknown")
		return false;

	// Any non-dumb interactive terminal on modern Unix/macOS supports standard SGR codes
	return true;
#endif
}

} // namespace relogstd
