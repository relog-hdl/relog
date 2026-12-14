#include "parser.hpp"

#include <rlc/exit_codes.h>

#include <librelog/ast.hpp>
#include <librelog/ast_link_visitor.hpp>

#include "parser.cl.h"

namespace relog::pipeline::parse
{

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
		m_ast_r
	),
	m_pl(pipeline)
// clang-format on
{
}

void
Parser::parseCheckErr()
{
	int ret = parse();

	m_pl.checkErrorState();

	if(ret != 0)
		exit(RELOG_EXIT_ERR_PARSE_UNK);
}

void
Parser::link()
{
	using librelog::ast::RelogLinkNodeVisitor;

	{
		RelogLinkNodeVisitor link_visitor{};
		m_ast_r->admit(link_visitor);
	}
}

std::shared_ptr<librelog::ast::IRelogNode>&
Parser::getAstRoot()
{
	return m_ast_r;
}

void
Parser::ParserError(const relog::lib::LocationReference& loc, const std::string& message)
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
