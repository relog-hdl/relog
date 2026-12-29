#include "reformer.hpp"

#include <pipeline/phase/reform/visitors/positional_argument_converter.hpp>

#include "reformer.cl.h"

namespace relog::pipeline::reform
{

using relog::pipeline::reform::visitor::PositionalArgumentConverter;

// clang-format off
Reformer::Reformer(
	Pipeline& pipeline,
	librelogstd::synced_ptr<librelog::ast::IRelogNode> ast
) :
	m_pl(pipeline),
	m_ast(std::move(ast))
// clang-format on
{
}

void
Reformer::convertPositionalArgumentsToNamed()
{
	PositionalArgumentConverter pac{m_pl, *this};
	m_ast->admit(pac);
}

void
Reformer::reform()
{
	convertPositionalArgumentsToNamed();
}

} // namespace relog::pipeline::reform
