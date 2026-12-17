#pragma once

#include "diagnostic_queue.hpp"

namespace relog::pipeline
{

template<typename... Args>
void
DiagnosticQueue::emplace(Args&&... args)
{
	std::unique_ptr<DiagnosticRecord> rec = std::make_unique<DiagnosticRecord>(args...);
	push(std::move(rec));
}

} // namespace relog::pipeline
