#include "reformer.hpp"

#include "reformer.cl.h"

namespace relog::pipeline::reform
{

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
Reformer::reform()
{
}

} // namespace relog::pipeline::reform
