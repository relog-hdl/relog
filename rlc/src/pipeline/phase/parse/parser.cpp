#include "parser.hpp"

#include <librelog/ast.hxx>

namespace relog::pipeline::parse
{

Parser::Parser(Pipeline& pipeline_, relog::pipeline::lex::Lexer& lexer_) : Parser_BisonParser(*this, lexer_, get_logger(), ast_r), pl(pipeline_) {}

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
