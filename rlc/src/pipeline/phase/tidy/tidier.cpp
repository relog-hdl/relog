#include "tidier.hpp"

#include <pipeline/phase/tidy/verilog_writer.hpp>

#include "tidier.cl.h"

namespace relog::pipeline::tidy
{

// clang-format off
Tidier::Tidier(
	Pipeline& pipeline,
	librelogstd::synced_ptr<librelog::ast::IRelogNode> ast,
	std::ostream& output
) :
	m_pl(pipeline),
	m_ast(std::move(ast)),
	m_output(output)
// clang-format on
{
}

void
Tidier::tidy()
{
	VerilogWriter vw{m_pl, *this, m_output};
	m_ast->admit(vw);
}

} // namespace relog::pipeline::tidy
