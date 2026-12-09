#include "lexer.hpp"

#include <rlc/exit_codes.h>

#include <iostream>

#include "lexer.cl.h"

namespace relog::pipeline::lex
{

using symbol_type = relog::pipeline::parse::Parser::symbol_type;

using relog::pipeline::inliner::Inliner;

// clang-format off
Lexer::Lexer(
	Pipeline& pipeline,
	Inliner& inliner,
	std::istream& in
) :
	yyFlexLexer(
		in,
		std::cout
	),
	m_pl(pipeline),
	m_inliner(inliner),
	m_is(in)
// clang-format on
{
}

symbol_type
Lexer::getNextToken()
{
	if(!m_queue.empty())
	{
		symbol_type token = std::move(m_queue.top());
		m_queue.pop();

		return token;
	}

	return getNextToken_();
}

int
Lexer::yywrap()
{
	if(m_inliner.getNextToken() != RELOG_INLINER_END)
		return false;

	return true;
}

void
Lexer::queue(symbol_type token)
{
	m_queue.push(std::move(token));
}

void
Lexer::LexerError(const char* msg)
{
	error("%s", msg);
	exit(RELOG_EXIT_ERR_LEX_UNK);
}

} // namespace relog::pipeline::lex
