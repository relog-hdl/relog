#pragma once

#include <librelog/ast.hxx>

#include <iostream>

namespace relog::tidy
{

class VerilogWriter final : public librelog::ast::IRelogVisitor
{
		LIBRELOG_AST_VISITOR_VISIT_BOILERPLATE;

	protected:
		std::ostream& o;

	public:
		VerilogWriter(std::ostream& o_);
};

} // namespace relog::tidy
