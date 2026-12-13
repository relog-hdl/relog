#pragma once

#include <pipeline/facility/diagmsg/diagnostic_queue.hpp>

#include <bootstrap/bootstrap.hpp>

#include <service/config/control_object.hpp>
#include <service/logging/log_domain.hpp>
#include <service/logging/loggerf.hpp>
#include <service/source/source_stack.hpp>

#include <rlc/strings.h>

namespace relog::pipeline
{

class Pipeline final
{
	protected:
		Pipeline& m_self;

	public:
		relog::service::config::ControlObject& m_co;
		relog::service::source::SourceStackController& m_ssc;

	public:
		relog::pipeline::DiagnosticQueue m_dq;

	public:
		static relog::service::logging::LogDomainOwner<std::string>&
		getDomainOwner()
		{
			return relog::bootstrap::logging::get_domain_owner();
		}

		static relog::service::logging::LogDomainProxy<std::string>&
		getDomain()
		{
			static relog::service::logging::LogDomainProxy<std::string> domain = getDomainOwner().get(RELOG_PIPELINE_LOGGING_DOMAIN_NAME);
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
		Pipeline(relog::service::config::ControlObject& co, relog::service::source::SourceStackController& ssc);

		void initLogging();

		void checkErrorState();

		int entrypoint();
};

} // namespace relog::pipeline
