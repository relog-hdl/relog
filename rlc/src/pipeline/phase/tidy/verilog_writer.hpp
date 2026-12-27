#pragma once

#include <pipeline/pipeline.hpp>

#include <service/logging/loggerf.hpp>

#include <rlc/strings.h>

#include <librelog/ast.hpp>

#include <iostream>

namespace relog::pipeline::tidy
{

extern std::unordered_map<int, int> op_prec;

// TODO(Gleb Salmanov): Move begin/end generation to statement list
//                      visit functions in VerilogWriter

class VerilogWriter final : public librelog::ast::IRelogNodeVisitor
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
		Pipeline& m_pl;
		std::ostream& m_o;
		std::string m_tabs;

	public:
		VerilogWriter(Pipeline& pl, std::ostream& o);

	protected:
		inline void pushTab();

		inline void popTab();

		inline void printTabs();

	protected:
		bool isBaseExpr(librelogstd::synced_ptr<librelog::ast::IRelogExpression>& expr);

		bool needsWrapOperand(bool left, int op_type_self, int op_type_child);

		bool needsWrapOperand(bool left, int op_type_self, librelogstd::synced_ptr<librelog::ast::IRelogExpression>& operand);
};

} // namespace relog::pipeline::tidy

#include "verilog_writer.hxx"
