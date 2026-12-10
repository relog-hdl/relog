/*
 * Cpp structure & integration based on Flex & Bison LALR C++ Example
 * used under The MIT License (MIT)
 * Copyright (c) 2014 Krzysztof Narkiewicz <krzysztof.narkiewicz@ezaquarii.com>
 * (https://github.com/ezaquarii/bison-flex-cpp-example)
 *
 * Rules based on (in large but limited part) cppparser
 * used under The MIT License (MIT)
 * Copyright (c) 2022 Satya Das <SatyaRanjan.Das@tomtom.com>
 * (https://github.com/satya-das/cppparser)
 */

%{
	#pragma GCC diagnostic push
	#pragma GCC diagnostic ignored "-Wunknown-pragmas"
	#pragma GCC diagnostic ignored "-Wswitch-default"
	#pragma GCC diagnostic ignored "-Wunused-function"
	#pragma GCC diagnostic ignored "-Wsuggest-attribute=noreturn"

	#pragma clang diagnostic push
	#pragma clang diagnostic ignored "-Wmisleading-indentation"

	#include <pipeline/phase/inliner/decanter.hpp>

	#include <rlc/constants.h>

	#include "decanter.cl.h"

	/* Decanter needs to return continue token upon EOF
	   so that previously echoed characters get noticed
	   by Inliner, only after that can it send end token */
	#define yyterminate() \
		m_mark_eof = true; \
		return RELOG_DECANTER_CNT;

	#define BEGINCONTEXT(ctx) {\
		yy_push_state(ctx);\
		flow("begin context");\
	}

	#define ENDCONTEXT() {\
		yy_pop_state();\
		flow("end context");\
	}

	#define YY_USER_ACTION \
		for(char* txt = yytext; *txt != '\0'; txt++) \
			if(*txt == '\t') \
				m_loc_head->columns(m_tab_size); \
			else \
				m_loc_head->columns();
%}

/* end of stream is handled by Inliner, when eof is encountered
   that means decanter is finished with the provided file stream
   and yyterminate should be called */
%option noyywrap

%option c++
%option yyclass="Decanter"
%option prefix="Decanter_"

/* newline */
NL      (\r\n|\r|\n)

/* string literal */
SL      \"([^"\\]|\\.)*\"

%x ctxMultilineComment

%x ctxCodeDisablingComment

%%

%{
	m_loc_head->step();
%}

{SL} {
	// ignore comment start/end tokens inside of string literals
	yyout << yytext;
}

<*>"//"([^\n]|\\\n|\\\r\n)* {
	if(YY_START == ctxMultilineComment || YY_START == ctxCodeDisablingComment)
		REJECT;
	flow("comment: %s", yytext);
	yyout << RELOG_DECANTER_WS;
}

<*>"/*" {
	if(YY_START == ctxMultilineComment || YY_START == ctxCodeDisablingComment)
		REJECT;
	flow("begin multiline comment");
	BEGINCONTEXT(ctxMultilineComment);
	yyout << RELOG_DECANTER_WS;
	syncBody();
	m_loc_body->columns(-2);
#if RELOG_CONFIG_DECANTER_DEBUG_LOCATIONS
	m_loc_body->printout(std::cerr, "pre-ret decanter body (retval TEAR): ");
#endif
	return RELOG_DECANTER_TEAR;
}

<*>"/---" {
	if(YY_START == ctxMultilineComment)
		REJECT;
	flow("begin code disabling comment");
	BEGINCONTEXT(ctxCodeDisablingComment);
	yyout << RELOG_DECANTER_WS;
	syncBody();
	m_loc_body->columns(-4);
#if RELOG_CONFIG_DECANTER_DEBUG_LOCATIONS
	m_loc_body->printout(std::cerr, "pre-ret decanter body (retval TEAR): ");
#endif
	return RELOG_DECANTER_TEAR;
}

<ctxMultilineComment>"*/" {
	flow("end multiline comment");
	ENDCONTEXT();
	m_loc_head->step();
}

<ctxMultilineComment>[^\*\/\r\n]* {
	flow("multi-line comment: %s", yytext);
}

<ctxMultilineComment>\*

<ctxMultilineComment>\/

<ctxMultilineComment>{NL} {
	m_loc_head->newline();
}

<ctxCodeDisablingComment>"---/" {
	flow("end code disabling comment");
	ENDCONTEXT();
	m_loc_head->step();
}

<ctxCodeDisablingComment>[^\-\/\r\n]* {
	flow("code-disabling comment: %s", yytext);
}

<ctxCodeDisablingComment>\-

<ctxCodeDisablingComment>\/

<ctxCodeDisablingComment>{NL} {
	m_loc_head->newline();
}

\\{NL} {
	m_loc_head->newline();
}

{NL} {
	ECHO;
	syncBody();
	m_loc_head->newline();
#if RELOG_CONFIG_DECANTER_DEBUG_LOCATIONS
	m_loc_body->printout(std::cerr, "pre-ret decanter body (retval CNT): ");
#endif
	return RELOG_DECANTER_CNT;
}

<<EOF>> {
	flow("eof");
#if RELOG_CONFIG_DECANTER_DEBUG_LOCATIONS
	m_loc_body->printout(std::cerr, "pre-ret decanter body (retvals CNT, END): ");
#endif
	yyterminate();
}

%%

#pragma clang diagnostic pop
#pragma GCC diagnostic pop
