#include "lexer.hpp"

#include <iostream>

namespace relog::pipeline::lex
{

// clang-format off
Lexer::Lexer(
	Pipeline& pipeline,
	std::istream& in
) :
	yyFlexLexer(
		in,
		std::cout
	),
	m_pl(pipeline),
	m_is(in)
// clang-format on
{
}

void
Lexer::LexerError(const char* msg)
{
	m_l.error("%s", msg);
	exit(2);
}

} // namespace relog::pipeline::lex
