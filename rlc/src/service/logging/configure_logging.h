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

#include <service/logging/log_level.hpp>

#define flow(format, ...) CONFIGURE_LOGGING_LOGGER_INVOCATION.flow(format, ##__VA_ARGS__)

#define debug(format, ...) CONFIGURE_LOGGING_LOGGER_INVOCATION.debug(format, ##__VA_ARGS__)

#define info(format, ...) CONFIGURE_LOGGING_LOGGER_INVOCATION.info(format, ##__VA_ARGS__)

#define notice(format, ...) CONFIGURE_LOGGING_LOGGER_INVOCATION.notice(format, ##__VA_ARGS__)

#define warning(format, ...) CONFIGURE_LOGGING_LOGGER_INVOCATION.warning(format, ##__VA_ARGS__)

#define error(format, ...) CONFIGURE_LOGGING_LOGGER_INVOCATION.error(format, ##__VA_ARGS__)

#define critical(format, ...) CONFIGURE_LOGGING_LOGGER_INVOCATION.critical(format, ##__VA_ARGS__)

#define ice(format, ...) CONFIGURE_LOGGING_LOGGER_INVOCATION.ice(format, ##__VA_ARGS__)

#define flow_domain(domain, format, ...) CONFIGURE_LOGGING_LOGGER_INVOCATION.log(domain, relog::service::logging::LogLevel::FLOW, format, ##__VA_ARGS__)

#define debug_domain(domain, format, ...) CONFIGURE_LOGGING_LOGGER_INVOCATION.log(domain, relog::service::logging::LogLevel::DEBUG, format, ##__VA_ARGS__)

#define info_domain(domain, format, ...) CONFIGURE_LOGGING_LOGGER_INVOCATION.log(domain, relog::service::logging::LogLevel::INFO, format, ##__VA_ARGS__)

#define notice_domain(domain, format, ...) CONFIGURE_LOGGING_LOGGER_INVOCATION.log(domain, relog::service::logging::LogLevel::NOTICE, format, ##__VA_ARGS__)

#define warning_domain(domain, format, ...) CONFIGURE_LOGGING_LOGGER_INVOCATION.log(domain, relog::service::logging::LogLevel::WARNING, format, ##__VA_ARGS__)

#define error_domain(domain, format, ...) CONFIGURE_LOGGING_LOGGER_INVOCATION.log(domain, relog::service::logging::LogLevel::ERROR, format, ##__VA_ARGS__)

#define critical_domain(domain, format, ...) CONFIGURE_LOGGING_LOGGER_INVOCATION.log(domain, relog::service::logging::LogLevel::CRITICAL, format, ##__VA_ARGS__)

#define ice_domain(domain, format, ...) CONFIGURE_LOGGING_LOGGER_INVOCATION.log(domain, relog::service::logging::LogLevel::ICE, format, ##__VA_ARGS__)

#else // ifdef RELOG_CONFIG_LOGGING_DYNAMIC

#include <service/logging/static_logging.h>

#include <util/ansi_styling.hpp>

#include <rlc/log_levels.h>

#define LOG_INTERNAL(domain, level, format, ...) RELOG_LOG_BASE(domain, level, format, ##__VA_ARGS__)

#define LOG_INTERNAL_ANSI(domain, level, format, ...) RELOG_LOG_BASE_ANSI(domain, level, format, ##__VA_ARGS__)

#define flow(format, ...) flow_domain(CONFIGURE_LOGGING_DOMAIN, format, ##__VA_ARGS__)

#define debug(format, ...) debug_domain(CONFIGURE_LOGGING_DOMAIN, format, ##__VA_ARGS__)

#define info(format, ...) info_domain(CONFIGURE_LOGGING_DOMAIN, format, ##__VA_ARGS__)

#define notice(format, ...) notice_domain(CONFIGURE_LOGGING_DOMAIN, format, ##__VA_ARGS__)

#define warning(format, ...) warning_domain(CONFIGURE_LOGGING_DOMAIN, format, ##__VA_ARGS__)

#define error(format, ...) error_domain(CONFIGURE_LOGGING_DOMAIN, format, ##__VA_ARGS__)

#define critical(format, ...) critical_domain(CONFIGURE_LOGGING_DOMAIN, format, ##__VA_ARGS__)

#define ice(format, ...) ice_domain(CONFIGURE_LOGGING_DOMAIN, format, ##__VA_ARGS__)

// clang-format off
#if CONFIGURE_LOGGING_LEVEL <= RELOG_LOG_LEVEL_FLOW
#define flow_domain(domain, format, ...) \
do { \
	if(relogstd::ansi_styling_support) \
		LOG_INTERNAL_ANSI(domain, "\x1b[2m    flow", format, ##__VA_ARGS__); \
	else \
		LOG_INTERNAL(domain, "    flow", format, ##__VA_ARGS__); \
} while(0)
#else
#define flow_domain(...) [&](auto&&... args) { ((void) args, ...); }(__VA_ARGS__)
#endif

#if CONFIGURE_LOGGING_LEVEL <= RELOG_LOG_LEVEL_DEBUG
#define debug_domain(domain, format, ...) \
do { \
	if(relogstd::ansi_styling_support) \
		LOG_INTERNAL_ANSI(domain, "\x1b[2m   debug", format, ##__VA_ARGS__); \
	else \
		LOG_INTERNAL(domain, "   debug", format, ##__VA_ARGS__); \
} while(0)
#else
#define debug_domain(...) [&](auto&&... args) { ((void) args, ...); }(__VA_ARGS__)
#endif

#if CONFIGURE_LOGGING_LEVEL <= RELOG_LOG_LEVEL_INFO
#define info_domain(domain, format, ...) \
do { \
	if(relogstd::ansi_styling_support) \
		LOG_INTERNAL_ANSI(domain, "    info", format, ##__VA_ARGS__); \
	else \
		LOG_INTERNAL(domain, "    info", format, ##__VA_ARGS__); \
} while(0)
#else
#define info_domain(...) [&](auto&&... args) { ((void) args, ...); }(__VA_ARGS__)
#endif

#if CONFIGURE_LOGGING_LEVEL <= RELOG_LOG_LEVEL_NOTICE
#define notice_domain(domain, format, ...) \
do { \
	if(relogstd::ansi_styling_support) \
		LOG_INTERNAL_ANSI(domain, "\x1b[1m  notice\x1b[0m", format, ##__VA_ARGS__); \
	else \
		LOG_INTERNAL(domain, "  notice", format, ##__VA_ARGS__); \
} while(0)
#else
#define notice_domain(...) [&](auto&&... args) { ((void) args, ...); }(__VA_ARGS__)
#endif

#if CONFIGURE_LOGGING_LEVEL <= RELOG_LOG_LEVEL_WARNING
#define warning_domain(domain, format, ...) \
do { \
	if(relogstd::ansi_styling_support) \
		LOG_INTERNAL_ANSI(domain, "\x1b[33m\x1b[1m warning\x1b[0m", format, ##__VA_ARGS__); \
	else \
		LOG_INTERNAL(domain, " warning", format, ##__VA_ARGS__); \
} while(0)
#else
#define warning_domain(...) [&](auto&&... args) { ((void) args, ...); }(__VA_ARGS__)
#endif

#if CONFIGURE_LOGGING_LEVEL <= RELOG_LOG_LEVEL_ERROR
#define error_domain(domain, format, ...) \
do { \
	if(relogstd::ansi_styling_support) \
		LOG_INTERNAL_ANSI(domain, "\x1b[31m\x1b[1m   error\x1b[0m", format, ##__VA_ARGS__); \
	else \
		LOG_INTERNAL(domain, "   error", format, ##__VA_ARGS__); \
} while(0)
#else
#define error_domain(...) [&](auto&&... args) { ((void) args, ...); }(__VA_ARGS__)
#endif

#if CONFIGURE_LOGGING_LEVEL <= RELOG_LOG_LEVEL_CRITICAL
#define critical_domain(domain, format, ...) \
do { \
	if(relogstd::ansi_styling_support) \
		LOG_INTERNAL_ANSI(domain, "\x1b[30m\x1b[47m\x1b[1mcritical\x1b[0m\x1b[1m", format, ##__VA_ARGS__); \
	else \
		LOG_INTERNAL(domain, "critical", format, ##__VA_ARGS__); \
} while(0)
#else
#define critical_domain(...) [&](auto&&... args) { ((void) args, ...); }(__VA_ARGS__)
#endif

#if CONFIGURE_LOGGING_LEVEL <= RELOG_LOG_LEVEL_ICE
#define ice_domain(domain, format, ...) \
do { \
	if(relogstd::ansi_styling_support) \
		LOG_INTERNAL_ANSI(domain, "     \x1b[30m\x1b[47m\x1b[1mICE\x1b[0m\x1b[1m", format, ##__VA_ARGS__); \
	else \
		LOG_INTERNAL(domain, "     ICE", format, ##__VA_ARGS__); \
} while(0)
#else
#define ice_domain(...) [&](auto&&... args) { ((void) args, ...); }(__VA_ARGS__)
#endif
// clang-format on

#endif // ifdef RELOG_CONFIG_LOGGING_DYNAMIC
