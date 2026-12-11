#pragma once

#include "logger_formatter_terminal.h"

#include <service/logging/log_domain.hpp>
#include <service/logging/log_level.hpp>
#include <service/logging/logger_formatter.hpp>

#include <string>

namespace relog::service::logging
{

class LoggerFormatterTerminalPlain final : public LoggerFormatter<std::string>
{
	public:
		virtual ~LoggerFormatterTerminalPlain() = default;

		std::string format(LogDomainProxy<std::string> domain, LogLevel level, std::string message) override;
};

class LoggerFormatterTerminalRich final : public LoggerFormatter<std::string>
{
	public:
		virtual ~LoggerFormatterTerminalRich() = default;

		std::string format(LogDomainProxy<std::string> domain, LogLevel level, std::string message) override;

	public:
		// clang-format off
		static constexpr const std::string RESET_ALL        = "\x1b[0m";

		static constexpr const std::string ST_BOLD          = "\x1b[1m";
		static constexpr const std::string ST_DIM           = "\x1b[2m";
		static constexpr const std::string ST_ITALIC        = "\x1b[3m";
		static constexpr const std::string ST_UNDERLINE     = "\x1b[4m";
		static constexpr const std::string ST_STRIKETHROUGH = "\x1b[9m";

		static constexpr const std::string FG_BLACK         = "\x1b[30m";
		static constexpr const std::string FG_RED           = "\x1b[31m";
		static constexpr const std::string FG_GREEN         = "\x1b[32m";
		static constexpr const std::string FG_YELLOW        = "\x1b[33m";
		static constexpr const std::string FG_BLUE          = "\x1b[34m";
		static constexpr const std::string FG_MAGENTA       = "\x1b[35m";
		static constexpr const std::string FG_CYAN          = "\x1b[36m";
		static constexpr const std::string FG_WHITE         = "\x1b[37m";

		static constexpr const std::string BG_BLACK         = "\x1b[40m";
		static constexpr const std::string BG_RED           = "\x1b[41m";
		static constexpr const std::string BG_GREEN         = "\x1b[42m";
		static constexpr const std::string BG_YELLOW        = "\x1b[43m";
		static constexpr const std::string BG_BLUE          = "\x1b[44m";
		static constexpr const std::string BG_MAGENTA       = "\x1b[45m";
		static constexpr const std::string BG_CYAN          = "\x1b[46m";
		static constexpr const std::string BG_WHITE         = "\x1b[47m";
		// clang-format on
};

} // namespace relog::service::logging
