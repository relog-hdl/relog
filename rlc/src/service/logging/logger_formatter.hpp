#pragma once

#include <service/logging/log_domain.hxx>
#include <service/logging/log_level.hpp>

namespace relog::service::logging
{

template<typename TMessage>
class LoggerFormatter
{
	public:
		virtual ~LoggerFormatter() = default;

		virtual std::string format(LogDomainProxy<TMessage> domain, LogLevel level, TMessage message) = 0;
};

} // namespace relog::service::logging
