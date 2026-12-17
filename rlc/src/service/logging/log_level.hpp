#pragma once

#include <rlc/log_levels.h>

namespace relog::service::logging
{

enum log_level
{
	FLOW = RELOG_LOG_LEVEL_FLOW,
	DEBUG = RELOG_LOG_LEVEL_DEBUG,
	INFO = RELOG_LOG_LEVEL_INFO,
	NOTICE = RELOG_LOG_LEVEL_NOTICE,
	WARNING = RELOG_LOG_LEVEL_WARNING,
	ERROR = RELOG_LOG_LEVEL_ERROR,
	CRITICAL = RELOG_LOG_LEVEL_CRITICAL,
	ICE = RELOG_LOG_LEVEL_ICE,
	DISABLED__ = RELOG_LOG_LEVEL_DISABLED__
};

typedef enum log_level LogLevel;

} // namespace relog::service::logging
