#pragma once

#include "log_domain.h"

#include <service/logging/logger_backend.hpp>
#include <service/logging/logger_formatter.h>

#include <service/logging/log_level.hpp>

#include <lib/domain/domain.hpp>

#include <memory>
#include <set>

namespace relog::service::logging
{

template<typename TMessage>
class LogDomain final : public relog::lib::Domain<LogDomain<TMessage>>
{
		using relog::lib::Domain<LogDomain<TMessage>>::Domain;

	protected:
		LogLevel m_level = DISABLED__;
		std::set<std::pair<std::shared_ptr<ILoggerBackend>, std::shared_ptr<LoggerFormatter<TMessage>>>> m_pipeline;

	public:
		LogLevel getThreshold();

		void setThreshold(LogLevel level, bool hierarchical = true);

		void changePipeline(std::shared_ptr<ILoggerBackend> backend, std::shared_ptr<LoggerFormatter<TMessage>> formatter);

		std::set<std::pair<std::weak_ptr<ILoggerBackend>, std::weak_ptr<LoggerFormatter<TMessage>>>> getPipeline();

		void log(LogDomainProxy<TMessage> domain, LogLevel level, TMessage message);

	protected:
		void onCreated() override;

		void forceLog(LogDomainProxy<TMessage> domain, LogLevel level, TMessage message);
};

template<typename TMessage>
class LogDomainProxy final : public relog::lib::DomainProxy<LogDomainProxy<TMessage>, LogDomain<TMessage>>
{
		using relog::lib::DomainProxy<LogDomainProxy<TMessage>, LogDomain<TMessage>>::DomainProxy;

	public:
		LogLevel getThreshold();

		void setThreshold(LogLevel level, bool hierarchical = true);

		void changePipeline(std::shared_ptr<ILoggerBackend> backend, std::shared_ptr<LoggerFormatter<TMessage>> formatter);

		std::set<std::pair<std::weak_ptr<ILoggerBackend>, std::weak_ptr<LoggerFormatter<TMessage>>>> getPipeline();

		void log(LogDomainProxy<TMessage> domain, LogLevel level, TMessage message);
};

template<typename TMessage>
class LogDomainOwner final : public relog::lib::DomainOwner<LogDomainProxy<TMessage>, LogDomain<TMessage>>
{
		using relog::lib::DomainOwner<LogDomainProxy<TMessage>, LogDomain<TMessage>>::DomainOwner;
};

} // namespace relog::service::logging

#include "log_domain.hxx"
