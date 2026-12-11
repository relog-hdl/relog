#pragma once

#include "verilog_writer.hpp"

namespace relog::pipeline::tidy
{

inline void
VerilogWriter::pushTab()
{
	m_tabs.push_back('\t');
}

inline void
VerilogWriter::popTab()
{
	m_tabs.pop_back();
}

inline void
VerilogWriter::printTabs()
{
	m_o << m_tabs;
}

} // namespace relog::pipeline::tidy
