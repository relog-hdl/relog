#pragma once

#include <pipeline/phase/reform/reformer.hpp>
#include <pipeline/pipeline.hpp>

#include <librelog/ast/ast.hpp>

namespace relog::pipeline::reform::visitor
{

class PositionalArgumentConverter final : public librelog::ast::IRelogNodeVisitor
{
		LIBRELOG_AST_VISITOR_VISIT_BOILERPLATE;

	protected:
		Pipeline& m_pl;
		Reformer& m_rf;

	public:
		PositionalArgumentConverter(Pipeline& pl, Reformer& rf);
};

} // namespace relog::pipeline::reform::visitor
