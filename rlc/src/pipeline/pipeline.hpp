#pragma once

#include <bootstrap/bootstrap.hpp>

#include <service/logging/log_domain.hxx>
#include <service/logging/loggerf.hpp>
#include <service/source/source_stack.hpp>

// clang-format off
#define RELOG_PIPELINE_OUTPUT_STDOUT_OPT "-"
#define RELOG_PIPELINE_OUTPUT_DEFAULT_FILENAME "a.out"
#define RELOG_PIPELINE_OUTPUT_VERILOG_EXTENSION ".v"
#define RELOG_PIPELINE_OUTPUT_SYNTREE_EXTENSION ".t"

#define RELOG_PIPELINE_OUTPUT_VERILOG_DEFAULT_FILENAME \
	RELOG_PIPELINE_OUTPUT_DEFAULT_FILENAME \
	RELOG_PIPELINE_OUTPUT_VERILOG_EXTENSION

#define RELOG_PIPELINE_OUTPUT_SYNTREE_DEFAULT_FILENAME \
	RELOG_PIPELINE_OUTPUT_DEFAULT_FILENAME \
	RELOG_PIPELINE_OUTPUT_SYNTREE_EXTENSION
// clang-format on

namespace relog::pipeline
{

class Pipeline final
{
	protected:
		Pipeline& m_self;

	public:
		relog::service::source::SourceStackController& m_ssc;

	public:
		static relog::service::logging::LogDomainOwner<std::string>&
		getDomainOwner()
		{
			return relog::bootstrap::logging::get_domain_owner();
		}

		static relog::service::logging::LogDomainProxy<std::string>&
		getDomain()
		{
			static relog::service::logging::LogDomainProxy<std::string> domain = getDomainOwner().get("pipeline");
			return domain;
		}

		static relog::service::logging::Loggerf&
		getLogger()
		{
			static relog::service::logging::Loggerf logger{getDomain(), relog::service::logging::LogLevel::INFO};
			return logger;
		}

	protected:
		relog::service::logging::LogDomainOwner<std::string>& m_domain_owner = getDomainOwner();
		relog::service::logging::LogDomainProxy<std::string>& m_domain = getDomain();
		relog::service::logging::Loggerf& m_l = getLogger();

	public:
		Pipeline(relog::service::source::SourceStackController& ssc);

		void initLogging();

		int entrypoint();
};

} // namespace relog::pipeline
