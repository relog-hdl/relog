#include "lexer.hpp"

#include <rlc/exit_codes.h>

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
	exit(RELOG_EXIT_ERR_LEX_UNK);
}

} // namespace relog::pipeline::lex
