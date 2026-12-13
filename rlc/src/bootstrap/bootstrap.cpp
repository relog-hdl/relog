#include "bootstrap.hpp"

#include <bootstrap/opts.hpp>

#include <pipeline/pipeline.hpp>

#include <service/config/control_object.hpp>
#include <service/logging/log_domain.hpp>
#include <service/logging/logger.hpp>
#include <service/logging/logger_backend_terminal.hpp>
#include <service/logging/logger_formatter_terminal.hpp>
#include <service/logging/loggerf.hpp>
#include <service/source/source_stack.hpp>

#include <lib/domain/domain.hpp>

#include <util/ansi_styling.hpp>

#include <rlc/config.h>
#include <rlc/exit_codes.h>
#include <rlc/version.h>

#include <librelog/version.h>

#include <memory>

#include "bootstrap.cl.h"

namespace relog::bootstrap
{

using relog::service::logging::LogDomainOwner;
using relog::service::logging::LogDomainProxy;
using relog::service::logging::Loggerf;
using relog::service::logging::LogLevel;

LogDomainOwner<std::string>& domain_owner = logging::get_domain_owner();
LogDomainProxy<std::string>& domain = logging::get_domain();
Loggerf& l = logging::get_logger();

void
init_logging()
{
	using relog::service::logging::LoggerBackendTerminal;
	using relog::service::logging::LoggerFormatter;
	using relog::service::logging::LoggerFormatterTerminalPlain;
	using relog::service::logging::LoggerFormatterTerminalRich;

	using relogstd::ansi_styling_support;

	auto backend = std::make_shared<LoggerBackendTerminal>(stderr);
	if(ansi_styling_support)
		domain.changePipeline(backend, std::make_shared<LoggerFormatterTerminalRich>());
	else
		domain.changePipeline(backend, std::make_shared<LoggerFormatterTerminalPlain>());

	if(domain.getThreshold() == LogLevel::DISABLED__)
		domain.setThreshold(static_cast<LogLevel>(RELOG_CONFIG_BOOTSTRAP_LOG_LEVEL), false);

	if(opts::domain.getThreshold() == LogLevel::DISABLED__)
		opts::domain.setThreshold(static_cast<LogLevel>(RELOG_CONFIG_BOOTSTRAP_OPTS_LOG_LEVEL), false);
}

} // namespace relog::bootstrap

using relog::bootstrap::l;

int
main(int argc, char* argv[])
{
	try
	{
		/* read opts and prepare control oject for pipeline */

		using relog::service::config::ControlObject;

		ControlObject co;

		using relog::bootstrap::init_logging;

		init_logging();

		using relog::bootstrap::opts::parse_opts;
		using relog::bootstrap::opts::ParseOptsResult;

		switch(parse_opts(co, argc, argv))
		{
			case ParseOptsResult::ARGUMENT_ERROR:
				return RELOG_EXIT_ERR_BOOTSTRAP_ARG;
			case ParseOptsResult::UNKNOWN_ERROR:
				return RELOG_EXIT_ERR_BOOTSTRAP_UNK;
			default:
				flow("Parsed options.");
				break;
		}

		debug("%s", RELOG_PROJECT_SUMMARY);
		debug("%s", LIBRELOG_PROJECT_SUMMARY);

		co.prepare();

		/* prepare pipeline objects & relinquish control */

		using relog::service::source::SourceStackController;

		SourceStackController ssc{co.source_filenames};

		using relog::pipeline::Pipeline;

		Pipeline pl{co, ssc};
		pl.initLogging();
		int exit_code = pl.entrypoint();

		return exit_code;
	}
	catch(std::runtime_error& source_stack_error)
	{
		critical("%s", source_stack_error.what());
		return RELOG_EXIT_ERR_BOOTSTRAP_UNK;
	}
}
