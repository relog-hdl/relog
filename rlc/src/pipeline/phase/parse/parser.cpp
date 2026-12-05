#include "parser.hpp"

#include <librelog/ast.hpp>

namespace relog::pipeline::parse
{

// TODO(Gleb Salmanov): Lvalue expressions that actually allow
//                      you to edit a bus selectively lol

// TODO(Gleb Salmanov): {} concatenation statements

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
Parser::error(const std::string& message)
{
	m_l.error("%s", message.c_str());
	exit(2);
}

} // namespace relog::pipeline::parse
