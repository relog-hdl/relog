#pragma once

#include "diagnostic_queue.hpp"

namespace relog::pipeline
{

template<typename... Args>
void
DiagnosticQueue::emplace(Args&&... args)
{
	std::unique_ptr<DiagnosticRecord> rec = std::make_unique<DiagnosticRecord>(args...);
	echo_push(rec);
	m_queue.emplace(std::move(rec));
}

} // namespace relog::pipeline
