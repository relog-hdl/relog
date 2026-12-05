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
		get_domain()
		{
			static relog::service::logging::LogDomainProxy<std::string> domain_ = relog::pipeline::Pipeline::get_domain() / "tidy";
			return domain_;
		}

		static relog::service::logging::Loggerf&
		get_logger()
		{
			static relog::service::logging::Loggerf _logger{get_domain(), relog::service::logging::LogLevel::INFO};
			return _logger;
		}

	protected:
		relog::service::logging::LogDomainProxy<std::string>& domain = get_domain();
		relog::service::logging::Loggerf& l = get_logger();

	protected:
		std::ostream& o;
		std::string tabs;

	public:
		VerilogWriter(std::ostream& o_);

	protected:
		inline void push_tab();

		inline void pop_tab();

		inline void print_tabs();
};

} // namespace relog::pipeline::tidy
