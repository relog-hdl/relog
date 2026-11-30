#pragma once

#include "logger_backend.h"

#include <string>

namespace relog::service::logging
{

struct ILoggerBackend
{
		virtual ~ILoggerBackend() = default;

		virtual void log(std::string plain_message) = 0;
};

} // namespace relog::service::logging
