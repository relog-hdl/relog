#include "diagnostic_queue.hpp"

#include <service/logging/log_level.hpp>

#include <rlc/exit_codes.h>

#include "diagnostic_queue.cl.h"

namespace relog::pipeline
{

using relog::service::logging::LogLevel;

void
DiagnosticQueue::push(std::unique_ptr<DiagnosticRecord> record)
{
	bool proceed = true;
	if(record->m_criticality >= LogLevel::CRITICAL)
		proceed = false;

	echo_push(record);
	m_queue.push_back(std::move(record));

	if(!proceed)
		checkErrorState();
}

void
DiagnosticQueue::echo_push(std::unique_ptr<DiagnosticRecord>& record)
{
	const char* criticality_str;

	switch(record->m_criticality)
	{
		case LogLevel::FLOW:
			criticality_str = "flow";
			break;
		case LogLevel::DEBUG:
			criticality_str = "debug";
			break;
		case LogLevel::INFO:
			criticality_str = "info";
			break;
		case LogLevel::NOTICE:
			criticality_str = "notice";
			break;
		case LogLevel::WARNING:
			criticality_str = "warning";
			break;
		case LogLevel::ERROR:
			criticality_str = "error";
			break;
		case LogLevel::CRITICAL:
			criticality_str = "critical";
			break;
		case LogLevel::ICE:
			criticality_str = "ice";
			break;
		case LogLevel::DISABLED__:
			criticality_str = "unset";
			break;
		default:
			ice("criticality_str empty due to a missing log level case handler (non-critical)");
			criticality_str = "";
			break;
	}

	// clang-format off
	if(record->m_criticality_offset != 0)
		flow("pushing diagnostic record: %s(+%d): %s: %s: %s",
			criticality_str,
			record->m_criticality_offset,
			record->m_rec_domain.getFullyQualifiedName().c_str(),
			record->m_location.string().c_str(),
			record->m_message.c_str()
		);
	else
		flow("pushing diagnostic record: %s: %s: %s: %s",
			criticality_str,
			record->m_rec_domain.getFullyQualifiedName().c_str(),
			record->m_location.string().c_str(),
			record->m_message.c_str()
		);
	// clang-format on
}

void
DiagnosticQueue::checkErrorState()
{
	if(m_queue.empty())
		return;

	int exit_code = RELOG_EXIT_OK;

	std::unique_ptr<DiagnosticRecord> record;
	do
	{
		record = std::move(m_queue.front());
		m_queue.pop_front();

		if(record->m_ret_value != 0)
		{
			if(exit_code != 0)
				exit_code = RELOG_EXIT_ERR_MULTIPLE_ERORS;
			else
				exit_code = record->m_ret_value;
		}

		record->printout();
	}
	while(!m_queue.empty());

	if(exit_code != RELOG_EXIT_OK)
		exit(exit_code);
}

bool
DiagnosticQueue::isErrorState()
{
	for(const auto& record : m_queue)
	{
		if(record->m_ret_value != 0)
			return true;
	}

	return false;
}

} // namespace relog::pipeline
