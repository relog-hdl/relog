#include "pipeline.hpp"

#include <pipeline/phase/inliner/inliner.hpp>
#include <pipeline/phase/lex/lexer.hpp>
#include <pipeline/phase/parse/parser.hpp>
#include <pipeline/phase/tidy/verilog_writer.hpp>

#include <bootstrap/opts.hpp>

#include <service/logging/log_domain.hpp>
#include <service/logging/logger_backend_terminal.hpp>
#include <service/logging/logger_formatter_terminal.hpp>
#include <service/logging/loggerf.hpp>

#include <util/ansi_styling.hpp>

#include <librelog/ast.hpp>
#include <librelog/ast_print_visitor.hpp>
#include <librelog/scope_print_visitor.hpp>

#include <librelog/synced_ptr.hpp>

#include <rlc/exit_codes.h>

#include <iostream>
#include <sstream>

#include "pipeline.cl.h"

namespace relog::pipeline
{

using relog::service::config::ControlObject;
using relog::service::logging::LogDomainOwner;
using relog::service::logging::LogDomainProxy;
using relog::service::logging::Loggerf;
using relog::service::logging::LogLevel;
using relog::service::source::SourceStackController;

using relog::pipeline::inliner::Decanter;
using relog::pipeline::inliner::Inliner;
using relog::pipeline::lex::Lexer;
using relog::pipeline::parse::Parser;
using relog::pipeline::tidy::VerilogWriter;

// clang-format off
Pipeline::Pipeline(
	ControlObject& co,
	SourceStackController& ssc
) :
	m_co(co),
	m_ssc(ssc)
// clang-format on
{
}

void
Pipeline::initLogging()
{
	using relog::service::logging::LoggerBackendTerminal;
	using relog::service::logging::LoggerFormatterTerminalPlain;
	using relog::service::logging::LoggerFormatterTerminalRich;

	using relogstd::ansi_styling_support;

	auto backend = std::make_shared<LoggerBackendTerminal>(stderr);
	if(ansi_styling_support)
		m_domain.changePipeline(backend, std::make_shared<LoggerFormatterTerminalRich>());
	else
		m_domain.changePipeline(backend, std::make_shared<LoggerFormatterTerminalPlain>());

	if(m_domain.getThreshold() == LogLevel::DISABLED__)
		m_domain.setThreshold(static_cast<LogLevel>(RELOG_CONFIG_PIPELINE_LOG_LEVEL), false);

	if(Inliner::getDomain().getThreshold() == LogLevel::DISABLED__)
		Inliner::getDomain().setThreshold(static_cast<LogLevel>(RELOG_CONFIG_PIPELINE_INLINER_LOG_LEVEL), false);
	if(Decanter::getDomain().getThreshold() == LogLevel::DISABLED__)
		Decanter::getDomain().setThreshold(static_cast<LogLevel>(RELOG_CONFIG_PIPELINE_INLINER_DECANTER_LOG_LEVEL), false);

	if(Lexer::getDomain().getThreshold() == LogLevel::DISABLED__)
		Lexer::getDomain().setThreshold(static_cast<LogLevel>(RELOG_CONFIG_PIPELINE_LEX_LOG_LEVEL), false);

	if(Parser::getDomain().getThreshold() == LogLevel::DISABLED__)
		Parser::getDomain().setThreshold(static_cast<LogLevel>(RELOG_CONFIG_PIPELINE_PARSE_LOG_LEVEL), false);

	if(VerilogWriter::getDomain().getThreshold() == LogLevel::DISABLED__)
		VerilogWriter::getDomain().setThreshold(static_cast<LogLevel>(RELOG_CONFIG_PIPELINE_TIDY_LOG_LEVEL), false);
}

void
Pipeline::checkErrorState()
{
	m_dq.checkErrorState();
}

int
Pipeline::entrypoint()
{
	using librelog::ast::IRelogNode;
	using librelog::ast::RelogPrintNodeVisitor;
	using librelog::scope::RelogPrintScopeVisitor;

	if(m_ssc.empty())
		return RELOG_EXIT_OK;

	std::stringbuf i2l_buf{std::ios::in | std::ios::out};

	std::ostream i2l_buf_in{&i2l_buf};
	std::istream i2l_buf_out{&i2l_buf};

	std::stringbuf output_buf{std::ios::in | std::ios::out};

	std::ostream output_buf_in{&output_buf};
	std::istream output_buf_out{&output_buf};

	Decanter decanter{*this};
	Inliner inliner{*this, decanter, i2l_buf_in};

	if(m_co.preprocess)
	{
		while(true)
		{
			if(inliner.getNextToken() == RELOG_INLINER_END)
				break;
		}

		checkErrorState();

		if(i2l_buf_out.peek() != std::istream::traits_type::eof())
			output_buf_in << i2l_buf_out.rdbuf();
	}
	else
	{
		Lexer lexer{*this, inliner, i2l_buf_out};
		Parser parser{*this, lexer};

		parser.parseCheckErr();
		parser.link();

		librelogstd::synced_ptr<IRelogNode>& ast = parser.getAstRoot();

		if(m_co.dump_tree_raw)
		{
			RelogPrintNodeVisitor tpvis{output_buf_in};
			ast->admit(tpvis);
		}
		else if(m_co.dump_scopes_raw)
		{
			RelogPrintScopeVisitor spvis{output_buf_in};
			ast->getScope()->admit(spvis);
		}
		else
		{
			VerilogWriter vw{*this, output_buf_in};
			ast->admit(vw);
		}

		checkErrorState();
	}

	if(m_co.isOutputStdout())
		std::cout << output_buf_out.rdbuf();
	else
	{
		std::ofstream of{m_co.output, std::ios::out | std::ios::trunc};
		of << output_buf_out.rdbuf();
	}

	return RELOG_EXIT_OK;
}

} // namespace relog::pipeline
