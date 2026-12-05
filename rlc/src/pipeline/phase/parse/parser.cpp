#include "parser.hpp"

#include <librelog/ast.hxx>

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
	Pipeline& pipeline_,
	relog::pipeline::lex::Lexer& lexer_
) :
	Parser_BisonParser(
		*this,
		lexer_,
		get_logger(),
		ast_r
	),
	pl(pipeline_)
// clang-format on
{
}

int
Parser::parse_and_link()
{
	using librelog::ast::RelogLinkVisitor;

	int ret = parse();
	if(ret == 0)
	{
		RelogLinkVisitor link_visitor{ast_r};
		ast_r->admit(link_visitor);
	}
	return ret;
}

std::shared_ptr<librelog::ast::IRelogNode>&
Parser::getAstRoot()
{
	return ast_r;
}

void
Parser::error(const std::string& message)
{
	l.error("%s", message.c_str());
	exit(2);
}

} // namespace relog::pipeline::parse
