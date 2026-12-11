#pragma once

#include <pipeline/pipeline.hpp>

#include <service/logging/loggerf.hpp>

#include <rlc/strings.h>

#include <librelog/ast.hpp>

#include <iostream>

namespace relog::pipeline::tidy
{

class VerilogWriter final : public librelog::ast::IRelogVisitor
{
		LIBRELOG_AST_VISITOR_VISIT_BOILERPLATE;

	public:
		static relog::service::logging::LogDomainProxy<std::string>&
		getDomain()
		{
			static relog::service::logging::LogDomainProxy<std::string> domain = relog::pipeline::Pipeline::getDomain() / RELOG_PIPELINE_TIDY_LOGGING_DOMAIN_NAME;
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
		std::ostream& m_o;
		std::string m_tabs;

	public:
		VerilogWriter(std::ostream& o);

	protected:
		inline void pushTab();

		inline void popTab();

		inline void printTabs();
};

} // namespace relog::pipeline::tidy

#include "verilog_writer.hxx"
