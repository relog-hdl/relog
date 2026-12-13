#pragma once

// clang-format off
#define RELOG_LOG_BASE(domain, level, format, ...) \
	do { \
		fprintf(stderr, "%s: %s: " format "\n", \
			level, domain, ##__VA_ARGS__); \
	} while(0)
// clang-format on

// clang-format off
#define RELOG_LOG_BASE_ANSI(domain, level, format, ...) \
	do { \
		fprintf(stderr, "%s: %s: " format "\n\x1b[0m", \
			level, domain, ##__VA_ARGS__); \
	} while(0)
// clang-format on
