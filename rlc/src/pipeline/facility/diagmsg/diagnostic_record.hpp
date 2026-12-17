#pragma once

#include "diagnostic_record.h"

#include <bootstrap/bootstrap.hpp>

#include <service/logging/log_domain.hpp>
#include <service/logging/log_level.hpp>
#include <service/logging/loggerf.hpp>

#include <librelog/location_reference.hpp>

#include <rlc/strings.h>

#include <string>

namespace relog::pipeline
{

class DiagnosticRecord final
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

	public:
		bool m_locatable = true;
		librelog::LocationReference m_location;

		relog::service::logging::LogDomainProxy<std::string>& m_rec_domain;

		relog::service::logging::LogLevel m_criticality;
		unsigned int m_criticality_offset;

		std::string m_message;

		int m_ret_value;

	public:
		// clang-format off
		DiagnosticRecord(
			const librelog::LocationReference& location,
			relog::service::logging::LogDomainProxy<std::string>& domain,
			relog::service::logging::LogLevel criticality,
			unsigned int criticality_offset,
			const std::string& message,
			int ret_value
		);
		// clang-format on

		// clang-format off
		DiagnosticRecord(
			const librelog::LocationReference& location,
			relog::service::logging::LogDomainProxy<std::string>& domain,
			relog::service::logging::LogLevel criticality,
			const std::string& message,
			int ret_value
		);
		// clang-format on

		// clang-format off
		DiagnosticRecord(
			const librelog::LocationReference& location,
			relog::service::logging::LogDomainProxy<std::string>& domain,
			relog::service::logging::LogLevel criticality,
			unsigned int criticality_offset,
			const std::string& message
		);
		// clang-format on

		// clang-format off
		DiagnosticRecord(
			const librelog::LocationReference& location,
			relog::service::logging::LogDomainProxy<std::string>& domain,
			relog::service::logging::LogLevel criticality,
			const std::string& message
		);
		// clang-format on

		// clang-format off
		DiagnosticRecord(
			relog::service::logging::LogDomainProxy<std::string>& domain,
			relog::service::logging::LogLevel criticality,
			unsigned int criticality_offset,
			const std::string& message,
			int ret_value
		);
		// clang-format on

		// clang-format off
		DiagnosticRecord(
			relog::service::logging::LogDomainProxy<std::string>& domain,
			relog::service::logging::LogLevel criticality,
			const std::string& message,
			int ret_value
		);
		// clang-format on

		// clang-format off
		DiagnosticRecord(
			relog::service::logging::LogDomainProxy<std::string>& domain,
			relog::service::logging::LogLevel criticality,
			unsigned int criticality_offset,
			const std::string& message
		);
		// clang-format on

		// clang-format off
		DiagnosticRecord(
			relog::service::logging::LogDomainProxy<std::string>& domain,
			relog::service::logging::LogLevel criticality,
			const std::string& message
		);
		// clang-format on

		void printout();

	protected:
		static int retByDomain(int default_ret_value, relog::service::logging::LogDomainProxy<std::string>& domain);
};

} // namespace relog::pipeline
