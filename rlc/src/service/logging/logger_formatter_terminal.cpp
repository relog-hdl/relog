#include "logger_formatter_terminal.hpp"

namespace relog::service::logging
{

std::string
LoggerFormatterTerminalPlain::format(LogDomainProxy<std::string> domain, LogLevel level, std::string message)
{
	std::string level_str;

	switch(level)
	{
		case FLOW:
			level_str = "    flow";
			break;
		case DEBUG:
			level_str = "   debug";
			break;
		case INFO:
			level_str = "    info";
			break;
		case NOTICE:
			level_str = "  notice";
			break;
		case WARNING:
			level_str = " warning";
			break;
		case ERROR:
			level_str = "   error";
			break;
		case CRITICAL:
			level_str = "critical";
			break;
		case ICE:
			level_str = "     ICE";
			break;
		default:
			level_str = "";
	}

	return level_str + ": " + domain.getFullyQualifiedName() + ": " + message + '\n';
}

std::string
LoggerFormatterTerminalRich::format(LogDomainProxy<std::string> domain, LogLevel level, std::string message)
{
	std::string level_str;

	switch(level)
	{
		case FLOW:
			level_str = ST_DIM + "    flow";
			break;
		case DEBUG:
			level_str = ST_DIM + "   debug";
			break;
		case INFO:
			level_str = "    info";
			break;
		case NOTICE:
			level_str = ST_BOLD + "  notice" + RESET_ALL;
			break;
		case WARNING:
			level_str = FG_YELLOW + ST_BOLD + " warning" + RESET_ALL;
			break;
		case ERROR:
			level_str = FG_RED + ST_BOLD + "   error" + RESET_ALL;
			break;
		case CRITICAL:
			level_str = FG_BLACK + BG_WHITE + ST_BOLD + "critical" + RESET_ALL + ST_BOLD;
			break;
		case ICE:
			level_str = "     " + FG_BLACK + BG_WHITE + ST_BOLD + "ICE" + RESET_ALL + ST_BOLD;
			break;
		default:
			level_str = "";
	}

	return level_str + ": " + domain.getFullyQualifiedName() + ": " + message + '\n' + RESET_ALL;
}

} // namespace relog::service::logging
