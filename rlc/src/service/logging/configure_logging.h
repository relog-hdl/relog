// Intentionally does not contain #pragma once.
// Can and should be included multiple times.

#include <rlc/config.h>

/* prevent clangd & intellisense from erroring out */
#if defined(_CLANGD) || defined(__INTELLISENSE__)

#ifndef CONFIGURE_LOGGING_DOMAIN
#define CONFIGURE_LOGGING_DOMAIN "???"
#endif

#ifndef CONFIGURE_LOGGING_LEVEL
#define CONFIGURE_LOGGING_LEVEL 255
#endif

#ifndef CONFIGURE_LOGGING_LOGGER_INVOCATION
#define CONFIGURE_LOGGING_LOGGER_INVOCATION l
#endif

#endif // if defined(_CLANGD) || defined(__INTELLISENSE__)

#ifndef CONFIGURE_LOGGING_DOMAIN
#error Logging domain required.
#endif

#ifndef CONFIGURE_LOGGING_LEVEL
#error Logging level required.
#endif

#ifndef CONFIGURE_LOGGING_LOGGER_INVOCATION
#error Logger invocation required.
#endif

#include "configure_logging.undo.h"

#if RELOG_CONFIG_LOGGING_DYNAMIC

#define log(level, format, ...) CONFIGURE_LOGGING_LOGGER_INVOCATION.log(level, format, ##__VA_ARGS__)

#define flow(format, ...) CONFIGURE_LOGGING_LOGGER_INVOCATION.flow(format, ##__VA_ARGS__)

#define debug(format, ...) CONFIGURE_LOGGING_LOGGER_INVOCATION.debug(format, ##__VA_ARGS__)

#define info(format, ...) CONFIGURE_LOGGING_LOGGER_INVOCATION.info(format, ##__VA_ARGS__)

#define notice(format, ...) CONFIGURE_LOGGING_LOGGER_INVOCATION.notice(format, ##__VA_ARGS__)

#define warning(format, ...) CONFIGURE_LOGGING_LOGGER_INVOCATION.warning(format, ##__VA_ARGS__)

#define error(format, ...) CONFIGURE_LOGGING_LOGGER_INVOCATION.error(format, ##__VA_ARGS__)

#define critical(format, ...) CONFIGURE_LOGGING_LOGGER_INVOCATION.critical(format, ##__VA_ARGS__)

#else // ifdef RELOG_CONFIG_LOGGING_DYNAMIC

#include <service/logging/static_logging.h>

#include <util/ansi_styling.hpp>

#include <rlc/log_levels.h>

#define LOG_INTERNAL(level, format, ...) RELOG_LOG_BASE(CONFIGURE_LOGGING_DOMAIN, level, format, ##__VA_ARGS__)

#define LOG_INTERNAL_ANSI(level, format, ...) RELOG_LOG_BASE_ANSI(CONFIGURE_LOGGING_DOMAIN, level, format, ##__VA_ARGS__)

// clang-format off
#if CONFIGURE_LOGGING_LEVEL <= RELOG_LOG_LEVEL_FLOW
#define flow(format, ...) \
do { \
	if(relogstd::ansi_styling_support) \
		LOG_INTERNAL_ANSI("\x1b[2m    flow", format, ##__VA_ARGS__); \
	else \
		LOG_INTERNAL("    flow", format, ##__VA_ARGS__); \
} while(0)
#else
#define flow(...) [&](auto&&... args) { ((void) args, ...); }(__VA_ARGS__)
#endif

#if CONFIGURE_LOGGING_LEVEL <= RELOG_LOG_LEVEL_DEBUG
#define debug(format, ...) \
do { \
	if(relogstd::ansi_styling_support) \
		LOG_INTERNAL_ANSI("\x1b[2m   debug", format, ##__VA_ARGS__); \
	else \
		LOG_INTERNAL("   debug", format, ##__VA_ARGS__); \
} while(0)
#else
#define debug(...) [&](auto&&... args) { ((void) args, ...); }(__VA_ARGS__)
#endif

#if CONFIGURE_LOGGING_LEVEL <= RELOG_LOG_LEVEL_INFO
#define info(format, ...) \
do { \
	if(relogstd::ansi_styling_support) \
		LOG_INTERNAL_ANSI("    info", format, ##__VA_ARGS__); \
	else \
		LOG_INTERNAL("    info", format, ##__VA_ARGS__); \
} while(0)
#else
#define info(...) [&](auto&&... args) { ((void) args, ...); }(__VA_ARGS__)
#endif

#if CONFIGURE_LOGGING_LEVEL <= RELOG_LOG_LEVEL_NOTICE
#define notice(format, ...) \
do { \
	if(relogstd::ansi_styling_support) \
		LOG_INTERNAL_ANSI("\x1b[1m  notice\x1b[0m", format, ##__VA_ARGS__); \
	else \
		LOG_INTERNAL("  notice", format, ##__VA_ARGS__); \
} while(0)
#else
#define notice(...) [&](auto&&... args) { ((void) args, ...); }(__VA_ARGS__)
#endif

#if CONFIGURE_LOGGING_LEVEL <= RELOG_LOG_LEVEL_WARNING
#define warning(format, ...) \
do { \
	if(relogstd::ansi_styling_support) \
		LOG_INTERNAL_ANSI("\x1b[33m\x1b[1m warning\x1b[0m", format, ##__VA_ARGS__); \
	else \
		LOG_INTERNAL(" warning", format, ##__VA_ARGS__); \
} while(0)
#else
#define warning(...) [&](auto&&... args) { ((void) args, ...); }(__VA_ARGS__)
#endif

#if CONFIGURE_LOGGING_LEVEL <= RELOG_LOG_LEVEL_ERROR
#define error(format, ...) \
do { \
	if(relogstd::ansi_styling_support) \
		LOG_INTERNAL_ANSI("\x1b[31m\x1b[1m   error\x1b[0m", format, ##__VA_ARGS__); \
	else \
		LOG_INTERNAL("   error", format, ##__VA_ARGS__); \
} while(0)
#else
#define error(...) [&](auto&&... args) { ((void) args, ...); }(__VA_ARGS__)
#endif

#if CONFIGURE_LOGGING_LEVEL <= RELOG_LOG_LEVEL_CRITICAL
#define critical(format, ...) \
do { \
	if(relogstd::ansi_styling_support) \
		LOG_INTERNAL_ANSI("\x1b[30m\x1b[47m\x1b[1mcritical\x1b[0m\x1b[1m", format, ##__VA_ARGS__); \
	else \
		LOG_INTERNAL("critical", format, ##__VA_ARGS__); \
} while(0)
#else
#define critical(...) [&](auto&&... args) { ((void) args, ...); }(__VA_ARGS__)
#endif
// clang-format on

#endif // ifdef RELOG_CONFIG_LOGGING_DYNAMIC
