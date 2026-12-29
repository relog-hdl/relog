#pragma once

#include "diagnostic_queue.h"

#include "diagnostic_record.hpp"

#include <bootstrap/bootstrap.hpp>

#include <deque>
#include <memory>

namespace relog::pipeline
{

class DiagnosticQueue final
{
	public:
		static relog::service::logging::LogDomainProxy<std::string>&
		getDomain()
		{
			static relog::service::logging::LogDomainProxy<std::string> domain = relog::bootstrap::logging::get_domain_owner().get(RELOG_PIPELINE_LOGGING_DOMAIN_NAME, RELOG_PIPELINE_DIAGMSG_LOGGING_DOMAIN_NAME);
			return domain;
		}

		static relog::service::logging::Loggerf&
		getLogger()
		{
			static relog::service::logging::Loggerf logger{getDomain(), relog::service::logging::LogLevel::INFO};
			return logger;
		}

	protected:
		relog::service::logging::LogDomainProxy<std::string>& m_domain = getDomain();
		relog::service::logging::Loggerf& m_l = getLogger();

	protected:
		std::deque<std::unique_ptr<DiagnosticRecord>> m_queue;

	public:
		template<typename... Args>
		void emplace(Args&&... args);

		void push(std::unique_ptr<DiagnosticRecord> record);

		void checkErrorState();

		bool isErrorState();

	protected:
		void echo_push(std::unique_ptr<DiagnosticRecord>& record);
};

} // namespace relog::pipeline

#include "diagnostic_queue.hxx"
