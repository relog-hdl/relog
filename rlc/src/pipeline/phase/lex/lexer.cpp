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
	using librelog::LocationReference;

	m_tab_size = m_pl.m_co.tab_size;
	m_loc = std::make_shared<LocationReference>("");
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
	int ret = m_inliner.getNextToken();

	// lock advance if macro expansions is passed by inliner
	// otherwise unlock advance in case it was locked earlier
	if(ret == RELOG_INLINER_MACRO_END)
		m_loc->advance_lock = true;
	else
		m_loc->advance_lock = false;

	m_loc->sync(m_inliner.m_loc_body);
	m_loc->step_back();

#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, "post-inliner-sync lexer head: ");
#endif

	if(ret != RELOG_INLINER_END)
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
	return LexerError(relog::service::logging::LogLevel::ERROR, msg);
}

void
Lexer::LexerError(relog::service::logging::LogLevel level, const char* msg)
{
	// clang-format off
	m_pl.m_dq.emplace(
		m_loc,
		m_domain,
		level,
		msg
	);
	// clang-format on
}

} // namespace relog::pipeline::lex
