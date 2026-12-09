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

#ifdef RELOG_CONFIG_LOGGING_DYNAMIC

#define log(level, format, ...) CONFIGURE_LOGGING_LOGGER_INVOCATION.log(level, format, ##__VA_ARGS__)

#define flow(format, ...) CONFIGURE_LOGGING_LOGGER_INVOCATION.flow(format, ##__VA_ARGS__)

#define debug(format, ...) CONFIGURE_LOGGING_LOGGER_INVOCATION.debug(format, ##__VA_ARGS__)

#define info(format, ...) CONFIGURE_LOGGING_LOGGER_INVOCATION.info(format, ##__VA_ARGS__)

#define notice(format, ...) CONFIGURE_LOGGING_LOGGER_INVOCATION.notice(format, ##__VA_ARGS__)

#define warning(format, ...) CONFIGURE_LOGGING_LOGGER_INVOCATION.warning(format, ##__VA_ARGS__)

#define error(format, ...) CONFIGURE_LOGGING_LOGGER_INVOCATION.error(format, ##__VA_ARGS__)

#define critical(format, ...) CONFIGURE_LOGGING_LOGGER_INVOCATION.critical(format, ##__VA_ARGS__)

#else // ifdef RELOG_CONFIG_LOGGING_DYNAMIC

#include <rlc/log_levels.h>
#include <service/logging/static_logging.h>

#define log(level, format, ...) RELOG_LOG_BASE(CONFIGURE_LOGGING_DOMAIN, level, format, ##__VA_ARGS__)

#if CONFIGURE_LOGGING_LEVEL <= RELOG_LOG_LEVEL_FLOW
#define flow(format, ...) log("FLW", format, ##__VA_ARGS__)
#else
#define flow(...) [&](auto&&... args) { ((void) args, ...); }(__VA_ARGS__)
#endif

#if CONFIGURE_LOGGING_LEVEL <= RELOG_LOG_LEVEL_DEBUG
#define debug(format, ...) log("DBG", format, ##__VA_ARGS__)
#else
#define debug(...) [&](auto&&... args) { ((void) args, ...); }(__VA_ARGS__)
#endif

#if CONFIGURE_LOGGING_LEVEL <= RELOG_LOG_LEVEL_INFO
#define info(format, ...) log("INF", format, ##__VA_ARGS__)
#else
#define info(...) [&](auto&&... args) { ((void) args, ...); }(__VA_ARGS__)
#endif

#if CONFIGURE_LOGGING_LEVEL <= RELOG_LOG_LEVEL_NOTICE
#define notice(format, ...) log("NOT", format, ##__VA_ARGS__)
#else
#define notice(...) [&](auto&&... args) { ((void) args, ...); }(__VA_ARGS__)
#endif

#if CONFIGURE_LOGGING_LEVEL <= RELOG_LOG_LEVEL_WARNING
#define warning(format, ...) log("WRN", format, ##__VA_ARGS__)
#else
#define warning(...) [&](auto&&... args) { ((void) args, ...); }(__VA_ARGS__)
#endif

#if CONFIGURE_LOGGING_LEVEL <= RELOG_LOG_LEVEL_ERROR
#define error(format, ...) log("ERR", format, ##__VA_ARGS__)
#else
#define error(...) [&](auto&&... args) { ((void) args, ...); }(__VA_ARGS__)
#endif

#if CONFIGURE_LOGGING_LEVEL <= RELOG_LOG_LEVEL_CRITICAL
#define critical(format, ...) log("CRT", format, ##__VA_ARGS__)
#else
#define critical(...) [&](auto&&... args) { ((void) args, ...); }(__VA_ARGS__)
#endif

#endif // ifdef RELOG_CONFIG_LOGGING_DYNAMIC
