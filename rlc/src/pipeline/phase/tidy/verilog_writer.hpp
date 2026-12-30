#pragma once

#include <pipeline/phase/tidy/tidier.hpp>
#include <pipeline/pipeline.hpp>

#include <service/logging/loggerf.hpp>

#include <rlc/strings.h>

#include <librelog/ast/ast.hpp>

#include <iostream>

namespace relog::pipeline::tidy
{

extern std::unordered_map<int, int> op_prec;

// TODO(Gleb Salmanov): Move begin/end generation to statement list
//                      visit functions in VerilogWriter

class VerilogWriter final : public librelog::ast::IRelogNodeVisitor
{
		LIBRELOG_AST_VISITOR_VISIT_BOILERPLATE;

	protected:
		Pipeline& m_pl;
		Tidier& m_td;
		std::ostream& m_o;
		std::string m_tabs;

	public:
		VerilogWriter(Pipeline& pl, Tidier& td, std::ostream& o);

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
