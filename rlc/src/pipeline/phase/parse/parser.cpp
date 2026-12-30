#include "parser.hpp"

#include <rlc/exit_codes.h>

#include <librelog/ast/ast.hpp>

#include "parser.cl.h"

namespace relog::pipeline::parse
{

using librelog::LocationReference;

// TODO(Gleb Salmanov): Look into mintypmax, gates, primitives, etc.

// clang-format off
Parser::Parser(
	Pipeline& pipeline,
	relog::pipeline::lex::Lexer& lexer
) :
	Parser_BisonParser(
		*this,
		lexer,
		getLogger(),
		m_ast
	),
	m_pl(pipeline)
// clang-format on
{
}

librelogstd::synced_ptr<IRelogNode>
Parser::parse()
{
	int ret = this->Parser_BisonParser::parse();

	// this should never happen, but worth checking
	if(ret != 0 && !m_pl.m_dq.isErrorState())
	{
		// clang-format off
		m_pl.m_dq.emplace(
			m_domain,
			relog::service::logging::ICE,
			std::format("unknown parser error {}", ret),
			RELOG_EXIT_ERR_PARSE_UNK
		);
		// clang-format on
	}

	return m_ast;
}

void
Parser::ParserError(const LocationReference& loc, const std::string& message)
{
	// clang-format off
	m_pl.m_dq.emplace(
		loc,
		m_domain,
		relog::service::logging::LogLevel::ERROR,
		message
	);
	// clang-format on
}

} // namespace relog::pipeline::parse
