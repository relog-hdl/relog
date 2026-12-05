#pragma once

#include <pipeline/pipeline.hpp>

#include <service/logging/loggerf.hpp>

#include <librelog/ast.hxx>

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
			static relog::service::logging::LogDomainProxy<std::string> domain_ = relog::pipeline::Pipeline::getDomain() / "tidy";
			return domain_;
		}

		static relog::service::logging::Loggerf&
		getLogger()
		{
			static relog::service::logging::Loggerf _logger{getDomain(), relog::service::logging::LogLevel::INFO};
			return _logger;
		}

	protected:
		relog::service::logging::LogDomainProxy<std::string>& domain = getDomain();
		relog::service::logging::Loggerf& l = getLogger();

	protected:
		std::ostream& o;
		std::string tabs;

	public:
		VerilogWriter(std::ostream& o_);

	protected:
		inline void pushTab();

		inline void popTab();

		inline void printTabs();
};

} // namespace relog::pipeline::tidy
