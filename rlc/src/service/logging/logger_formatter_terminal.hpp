#pragma once

#include "logger_formatter_terminal.h"

#include <service/logging/log_domain.hxx>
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

} // namespace relog::service::logging
