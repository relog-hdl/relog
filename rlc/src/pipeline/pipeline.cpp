#include "pipeline.hpp"

#include <pipeline/phase/inliner/inliner.hpp>
#include <pipeline/phase/lex/lexer.hpp>
#include <pipeline/phase/parse/parser.hpp>
#include <pipeline/phase/tidy/verilog_writer.hpp>

#include <bootstrap/opts.hpp>

#include <service/logging/log_domain.hxx>
#include <service/logging/logger_backend_terminal.hpp>
#include <service/logging/logger_formatter_terminal.hpp>
#include <service/logging/loggerf.hpp>

#include <librelog/ast.hxx>

#include <iostream>
#include <sstream>

namespace relog::pipeline
{

using relog::service::logging::LogDomainOwner;
using relog::service::logging::LogDomainProxy;
using relog::service::logging::Loggerf;
using relog::service::logging::LogLevel;
using relog::service::source::SourceStackController;

// clang-format off
Pipeline::Pipeline(
	SourceStackController& ssc
) :
	m_self(*this),
	m_ssc(ssc)
// clang-format on
{
}

void
Pipeline::initLogging()
{
	using relog::service::logging::LoggerBackendTerminal;
	using relog::service::logging::LoggerFormatterTerminalPlain;

	auto backend = std::make_shared<LoggerBackendTerminal>(stderr);
	auto formatter = std::make_shared<LoggerFormatterTerminalPlain>();

	m_domain.changePipeline(backend, formatter);
	m_domain.setThreshold(LogLevel::FLOW);
}

// TODO(Gleb Salmanov): Location tracking & referencing

// TODO(Gleb Salmanov): Better error handling

// TODO(Gleb Salmanov): Gather constants in a sensible place

// TODO(Gleb Salmanov): Keep an active cache of decanted files
//                      to reuse in case files are re-included,
//                      keep most used, then most recently used
//                      among equal usage counts

// TODO(Gleb Salmanov): Make lexer ask inliner for tokens on yywrap,
//                      inliner ask decanter on yywrap,
//                      so that processing happens sequentially
//                      (either that, or reorder log messages by
//                      location before printing them out)

// TODO(Gleb Salmanov): Fix different case on functions across the
//                      pipeline phase classes

// TODO(Gleb Salmanov): Move librelog into its own repository,
//                      utilize git submodules

// TODO(Gleb Salmanov): Check out and switch over to apparently more
//                      conventional hpp & hxx pattern (where hpp
//                      includes hxx at the bottom)

// TODO(Gleb Salmanov): Switch from optional to statement list in
//                      delay statmenets

// TODO(Gleb Salmanov): Move begin/end generation to statement list
//                      visit functions in VerilogWriter

// TODO(Gleb Salmanov): Remove redundant bracing from expressions,
//                      delay control operator usages, etc. when
//                      generating output with VerilogWriter

int
Pipeline::entrypoint()
{
	// clang-format off
	using relog::bootstrap::opts::preprocess;
	using relog::bootstrap::opts::dump_tree_raw;

	using relog::bootstrap::opts::output;
	// clang-format on

	using relog::pipeline::inliner::Decanter;
	using relog::pipeline::inliner::Inliner;
	using relog::pipeline::lex::Lexer;
	using relog::pipeline::parse::Parser;
	using relog::pipeline::tidy::VerilogWriter;

	using librelog::ast::IRelogNode;
	using librelog::ast::RelogPrintVisitor;

	if(m_ssc.empty())
		return 0;

	std::stringbuf i2l_buf{std::ios::in | std::ios::out};

	std::ostream i2l_buf_in{&i2l_buf};
	std::istream i2l_buf_out{&i2l_buf};

	std::stringbuf output_buf{std::ios::in | std::ios::out};

	std::ostream output_buf_in{&output_buf};
	std::istream output_buf_out{&output_buf};

	Decanter decanter{m_self};
	Inliner inliner{m_self, decanter, i2l_buf_in};

	inliner.run();

	if(preprocess)
	{
		if(output == RELOG_OPTS_OUTPUT_DEFAULT_OPT)
			output = RELOG_PIPELINE_OUTPUT_STDOUT_OPT;

		if(i2l_buf_out.peek() != std::istream::traits_type::eof())
			output_buf_in << i2l_buf_out.rdbuf();
	}
	else
	{
		Lexer lexer{m_self, i2l_buf_out};
		Parser parser{m_self, lexer};

		parser.parseAndLink();

		std::shared_ptr<IRelogNode>& ast = parser.getAstRoot();

		if(dump_tree_raw)
		{
			if(output == RELOG_OPTS_OUTPUT_DEFAULT_OPT)
				output = RELOG_PIPELINE_OUTPUT_SYNTREE_DEFAULT_FILENAME;

			RelogPrintVisitor pvis{output_buf_in};
			ast->admit(pvis);
		}
		else
		{
			if(output == RELOG_OPTS_OUTPUT_DEFAULT_OPT)
				output = RELOG_PIPELINE_OUTPUT_VERILOG_DEFAULT_FILENAME;

			VerilogWriter vw{output_buf_in};
			ast->admit(vw);
		}
	}

	if(output == RELOG_PIPELINE_OUTPUT_STDOUT_OPT)
		std::cout << output_buf_out.rdbuf();
	else
	{
		std::ofstream of{relog::bootstrap::opts::output, std::ios::out | std::ios::trunc};
		of << output_buf_out.rdbuf();
	}

	return 0;
}

} // namespace relog::pipeline
