#include "parser.hpp"

#include <rlc/exit_codes.h>

#include <librelog/ast.hpp>

#include "parser.cl.h"

namespace relog::pipeline::parse
{

// TODO(Gleb Salmanov): Better handling of delay statements
//                      across phases & AST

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

int
Parser::parseAndLink()
{
	using librelog::ast::RelogLinkVisitor;

	int ret = parse();
	if(ret == 0)
	{
		RelogLinkVisitor link_visitor{m_ast_r};
		m_ast_r->admit(link_visitor);
	}
	return ret;
}

std::shared_ptr<librelog::ast::IRelogNode>&
Parser::getAstRoot()
{
	return m_ast_r;
}

void
Parser::ParserError(const relog::lib::LocationReference& loc, const std::string& message)
{
	error("%s: %s", loc.string().c_str(), message.c_str());
	exit(RELOG_EXIT_ERR_PARSE_UNK);
}

} // namespace relog::pipeline::parse
