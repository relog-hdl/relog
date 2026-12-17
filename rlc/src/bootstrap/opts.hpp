#pragma once

#include <bootstrap/bootstrap.hpp>

#include <service/config/control_object.hpp>
#include <service/logging/log_domain.hpp>
#include <service/logging/loggerf.hpp>

#include <util/aliases.hpp>

#include <rlc/config.h>
#include <rlc/strings.h>

#include <getopt.h>

namespace relog::bootstrap::opts
{

extern relog::service::logging::LogDomainProxy<std::string>& domain;
extern relog::service::logging::Loggerf& l;

struct logging
{
		static relog::service::logging::LogDomainProxy<std::string>&
		get_domain()
		{
			static relog::service::logging::LogDomainProxy<std::string> domain_ = relog::bootstrap::logging::get_domain_owner().get(RELOG_BOOTSTRAP_LOGGING_DOMAIN_NAME, RELOG_BOOTSTRAP_OPTS_LOGGING_DOMAIN_NAME);
			return domain_;
		}

		static relog::service::logging::Loggerf&
		get_logger()
		{
			static relog::service::logging::Loggerf logger_{get_domain(), relog::service::logging::LogLevel::INFO};
			return logger_;
		}
};

enum parse_opts_result
{
	OK,
	UNKNOWN_OPTION,
	UNKNOWN_ERROR
};

typedef enum parse_opts_result ParseOptsResult;

extern const_cstring optstring;
extern struct option longopts[];

ParseOptsResult
parse_opts(relog::service::config::ControlObject& co, int argc, char* argv[]);

#if RELOG_CONFIG_LOGGING_DYNAMIC
std::optional<relog::service::logging::LogLevel>
parse_log_level(std::string log_level);
#endif

} // namespace relog::bootstrap::opts
