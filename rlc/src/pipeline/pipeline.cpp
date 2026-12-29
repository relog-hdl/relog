#include "pipeline.hpp"

#include <pipeline/phase/inliner/inliner.hpp>
#include <pipeline/phase/lex/lexer.hpp>
#include <pipeline/phase/parse/parser.hpp>
#include <pipeline/phase/parse/validator.hpp>
#include <pipeline/phase/reform/reformer.hpp>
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
using relog::pipeline::parse::Validator;
using relog::pipeline::reform::Reformer;
using relog::pipeline::tidy::VerilogWriter;

// clang-format off
Pipeline::Pipeline(
	ControlObject& co,
	SourceStackController& ssc
) :
	m_co(co),
	m_ssc(ssc),
	m_output_buf(std::ios::in | std::ios::out),
	m_output_buf_in(&m_output_buf),
	m_output_buf_out(&m_output_buf)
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
	if(Validator::getDomain().getThreshold() == LogLevel::DISABLED__)
		Validator::getDomain().setThreshold(static_cast<LogLevel>(RELOG_CONFIG_PIPELINE_PARSE_VALIDATOR_LOG_LEVEL), false);

	if(Reformer::getDomain().getThreshold() == LogLevel::DISABLED__)
		Reformer::getDomain().setThreshold(static_cast<LogLevel>(RELOG_CONFIG_PIPELINE_REFORM_LOG_LEVEL), false);

	if(VerilogWriter::getDomain().getThreshold() == LogLevel::DISABLED__)
		VerilogWriter::getDomain().setThreshold(static_cast<LogLevel>(RELOG_CONFIG_PIPELINE_TIDY_LOG_LEVEL), false);
}

void
Pipeline::checkErrorState()
{
	m_dq.checkErrorState();
}

void
Pipeline::frontendProduceAst()
{
	using librelog::ast::IRelogNode;
	using librelog::ast::RelogPrintNodeVisitor;
	using librelog::scope::RelogPrintScopeVisitor;

	std::stringbuf i2l_buf{std::ios::in | std::ios::out};

	std::ostream i2l_buf_in{&i2l_buf};
	std::istream i2l_buf_out{&i2l_buf};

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
			m_output_buf_in << i2l_buf_out.rdbuf();
	}
	else
	{
		Lexer lexer{*this, inliner, i2l_buf_out};
		Parser parser{*this, lexer};

		m_ast = parser.parse();

		if(m_co.dump_tree_raw)
		{
			RelogPrintNodeVisitor tpvis{m_output_buf_in};
			m_ast->admit(tpvis);
		}
		else if(m_co.dump_scopes_raw)
		{
			RelogPrintScopeVisitor spvis{m_output_buf_in};
			m_ast->getScope()->admit(spvis);
		}

		checkErrorState();
	}
}

void
Pipeline::frontendLinkValidateAst()
{
	Validator v{*this, m_ast};
	v.validate();

	checkErrorState();
}

void
Pipeline::frontendApply()
{
	frontendProduceAst();

	if(m_co.preprocess)
		return;

	frontendLinkValidateAst();
}

void
Pipeline::backendReformAst()
{
	Reformer rf{*this, m_ast};
	rf.reform();

	checkErrorState();
}

void
Pipeline::backendWriteVerilog()
{
	VerilogWriter vw{*this, m_output_buf_in};
	m_ast->admit(vw);

	checkErrorState();
}

void
Pipeline::backendApply()
{
	backendReformAst();
	backendWriteVerilog();
}

int
Pipeline::entrypoint()
{
	if(m_ssc.empty())
		return RELOG_EXIT_OK;

	frontendApply();

	if(m_co.preprocess || m_co.dump_tree_raw || m_co.dump_scopes_raw)
		goto out;

	backendApply();

out:
	if(m_co.isOutputStdout())
		std::cout << m_output_buf_out.rdbuf();
	else
	{
		std::ofstream of{m_co.output, std::ios::out | std::ios::trunc};
		of << m_output_buf_out.rdbuf();
	}

	return RELOG_EXIT_OK;
}

} // namespace relog::pipeline
