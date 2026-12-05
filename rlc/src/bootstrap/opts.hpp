#pragma once

#include <bootstrap/bootstrap.hpp>

#include <service/logging/log_domain.hxx>
#include <service/logging/loggerf.hpp>

#include <util/aliases.hpp>

#include <getopt.h>
#include <vector>

#define RELOG_OPTS_PREPROCESS_NAME "preprocess"
#define RELOG_OPTS_OUTPUT_NAME "output"
#define RELOG_OPTS_OUTPUT_DEFAULT_OPT ""
#define RELOG_OPTS_FLAG_NAME "flag"

namespace relog::bootstrap::opts
{

extern relog::service::logging::LogDomainProxy<std::string>& domain;
extern relog::service::logging::Loggerf& l;

extern bool preprocess;
extern bool dump_tree_raw;

extern std::string output;

struct logging
{
		static relog::service::logging::LogDomainProxy<std::string>&
		get_domain()
		{
			static relog::service::logging::LogDomainProxy<std::string> domain_ = relog::bootstrap::logging::get_domain_owner().get("bootstrap", "opts");
			return domain_;
		}

		static relog::service::logging::Loggerf&
		get_logger()
		{
			static relog::service::logging::Loggerf _logger{get_domain(), relog::service::logging::LogLevel::INFO};
			return _logger;
		}
};

enum parse_opts_result
{
	OK,
	ARGUMENT_ERROR,
	UNKNOWN_ERROR
};

typedef enum parse_opts_result ParseOptsResult;

extern const_cstring optstring;
extern struct option longopts[];

ParseOptsResult
parse_opts(std::vector<char*>& nonoptargs, int argc, char* argv[]);

} // namespace relog::bootstrap::opts
