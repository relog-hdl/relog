#include "diagnostic_record.hpp"

#include <pipeline/pipeline.hpp>

#include <service/logging/log_domain.hpp>
#include <service/logging/log_level.hpp>

#include <rlc/config.h>
#include <rlc/exit_codes.h>
#include <rlc/strings.h>

#include <librelog/location_reference.hpp>

#include <string>

#include "diagnostic_record.cl.h"

namespace relog::pipeline
{

using librelog::LocationReference;
using relog::service::logging::LogDomainProxy;
using relog::service::logging::LogLevel;

// clang-format off
DiagnosticRecord::DiagnosticRecord(
	const LocationReference& location,
	LogDomainProxy<std::string>& domain,
	LogLevel criticality,
	unsigned int criticality_offset,
	const std::string& message,
	int ret_value
) :
	m_location(location),
	m_rec_domain(domain),
	m_criticality(criticality),
	m_criticality_offset(criticality_offset),
	m_message(message),
	m_ret_value(ret_value)
// clang-format on
{
}

// clang-format off
DiagnosticRecord::DiagnosticRecord(
	const LocationReference& location,
	LogDomainProxy<std::string>& domain,
	LogLevel criticality,
	const std::string& message,
	int ret_value
) :
	DiagnosticRecord(
		location,
		domain,
		criticality,
		0,
		message,
		ret_value
	)
// clang-format on
{
}

// clang-format off
DiagnosticRecord::DiagnosticRecord(
	const LocationReference& location,
	LogDomainProxy<std::string>& domain,
	LogLevel criticality,
	unsigned int criticality_offset,
	const std::string& message
) :
	DiagnosticRecord(
		location,
		domain,
		criticality,
		criticality_offset,
		message,
		0
	)
// clang-format on
{
	if(criticality >= LogLevel::ERROR)
		m_ret_value = retByDomain(m_ret_value, domain);
}

// clang-format off
DiagnosticRecord::DiagnosticRecord(
	const LocationReference& location,
	LogDomainProxy<std::string>& domain,
	LogLevel criticality,
	const std::string& message
) :
	DiagnosticRecord(
		location,
		domain,
		criticality,
		0,
		message
	)
// clang-format on
{
}

// clang-format off
DiagnosticRecord::DiagnosticRecord(
	LogDomainProxy<std::string>& domain,
	LogLevel criticality,
	unsigned int criticality_offset,
	const std::string& message,
	int ret_value
) :
	m_locatable(false),
	m_rec_domain(domain),
	m_criticality(criticality),
	m_criticality_offset(criticality_offset),
	m_message(message),
	m_ret_value(ret_value)
// clang-format on
{
}

// clang-format off
DiagnosticRecord::DiagnosticRecord(
	LogDomainProxy<std::string>& domain,
	LogLevel criticality,
	const std::string& message,
	int ret_value
) :
	DiagnosticRecord(
		domain,
		criticality,
		0,
		message,
		ret_value
	)
// clang-format on
{
}

// clang-format off
DiagnosticRecord::DiagnosticRecord(
	LogDomainProxy<std::string>& domain,
	LogLevel criticality,
	unsigned int criticality_offset,
	const std::string& message
) :
	DiagnosticRecord(
		domain,
		criticality,
		criticality_offset,
		message,
		0
	)
// clang-format on
{
	if(criticality >= LogLevel::ERROR)
		m_ret_value = retByDomain(m_ret_value, domain);
}

// clang-format off
DiagnosticRecord::DiagnosticRecord(
	LogDomainProxy<std::string>& domain,
	LogLevel criticality,
	const std::string& message
) :
	DiagnosticRecord(
		domain,
		criticality,
		0,
		message
	)
// clang-format on
{
}

void
DiagnosticRecord::printout()
{
#if RELOG_CONFIG_LOGGING_DYNAMIC
	auto&& domain = m_rec_domain;
#else
	std::string domain_str = m_domain.getFullyQualifiedName();
	const char* domain = domain_str.c_str();
#endif

	if(m_locatable)
	{
		switch(m_criticality)
		{
			case LogLevel::FLOW:
				flow_domain(domain, "%s: %s", m_location.string().c_str(), m_message.c_str());
				break;
			case LogLevel::DEBUG:
				debug_domain(domain, "%s: %s", m_location.string().c_str(), m_message.c_str());
				break;
			case LogLevel::INFO:
				info_domain(domain, "%s: %s", m_location.string().c_str(), m_message.c_str());
				break;
			case LogLevel::NOTICE:
				notice_domain(domain, "%s: %s", m_location.string().c_str(), m_message.c_str());
				break;
			case LogLevel::WARNING:
				warning_domain(domain, "%s: %s", m_location.string().c_str(), m_message.c_str());
				break;
			case LogLevel::ERROR:
				error_domain(domain, "%s: %s", m_location.string().c_str(), m_message.c_str());
				break;
			case LogLevel::CRITICAL:
				critical_domain(domain, "%s: %s", m_location.string().c_str(), m_message.c_str());
				break;
			case LogLevel::ICE:
				ice_domain(domain, "%s: %s", m_location.string().c_str(), m_message.c_str());
				break;
			default:
				ice("error printout omitted due to a missing log level case handler (non-critical)");
				break;
		}
	}
	else
	{
		switch(m_criticality)
		{
			case LogLevel::FLOW:
				flow_domain(domain, "%s", m_message.c_str());
				break;
			case LogLevel::DEBUG:
				debug_domain(domain, "%s", m_message.c_str());
				break;
			case LogLevel::INFO:
				info_domain(domain, "%s", m_message.c_str());
				break;
			case LogLevel::NOTICE:
				notice_domain(domain, "%s", m_message.c_str());
				break;
			case LogLevel::WARNING:
				warning_domain(domain, "%s", m_message.c_str());
				break;
			case LogLevel::ERROR:
				error_domain(domain, "%s", m_message.c_str());
				break;
			case LogLevel::CRITICAL:
				critical_domain(domain, "%s", m_message.c_str());
				break;
			case LogLevel::ICE:
				ice_domain(domain, "%s", m_message.c_str());
				break;
			default:
				ice("error printout omitted due to a missing log level case handler (non-critical)");
				break;
		}
	}
}

int
DiagnosticRecord::retByDomain(int default_ret_value, LogDomainProxy<std::string>& domain)
{
	int ret_value = default_ret_value;

	if(domain <= Pipeline::getDomainOwner().get(RELOG_PIPELINE_LOGGING_DOMAIN_NAME, RELOG_PIPELINE_INLINER_LOGGING_DOMAIN_NAME, RELOG_PIPELINE_INLINER_DECANTER_LOGGING_DOMAIN_NAME))
	{
		ret_value = RELOG_EXIT_ERR_DECANTER_UNK;
	}
	else if(domain <= Pipeline::getDomainOwner().get(RELOG_PIPELINE_LOGGING_DOMAIN_NAME, RELOG_PIPELINE_INLINER_LOGGING_DOMAIN_NAME))
	{
		ret_value = RELOG_EXIT_ERR_INLINER_UNK;
	}
	else if(domain <= Pipeline::getDomainOwner().get(RELOG_PIPELINE_LOGGING_DOMAIN_NAME, RELOG_PIPELINE_LEX_LOGGING_DOMAIN_NAME))
	{
		ret_value = RELOG_EXIT_ERR_LEX_UNK;
	}
	else if(domain <= Pipeline::getDomainOwner().get(RELOG_PIPELINE_LOGGING_DOMAIN_NAME, RELOG_PIPELINE_PARSE_LOGGING_DOMAIN_NAME))
	{
		ret_value = RELOG_EXIT_ERR_PARSE_UNK;
	}
	else if(domain <= Pipeline::getDomainOwner().get(RELOG_PIPELINE_LOGGING_DOMAIN_NAME, RELOG_PIPELINE_REFORM_LOGGING_DOMAIN_NAME))
	{
		ret_value = RELOG_EXIT_ERR_REFORM_UNK;
	}
	else if(domain <= Pipeline::getDomainOwner().get(RELOG_PIPELINE_LOGGING_DOMAIN_NAME, RELOG_PIPELINE_TIDY_LOGGING_DOMAIN_NAME))
	{
		ret_value = RELOG_EXIT_ERR_TIDY_UNK;
	}
	else if(domain <= Pipeline::getDomainOwner().get(RELOG_PIPELINE_LOGGING_DOMAIN_NAME))
	{
		ret_value = RELOG_EXIT_ERR_PIPELINE_UNK;
	}

	return ret_value;
}

} // namespace relog::pipeline
