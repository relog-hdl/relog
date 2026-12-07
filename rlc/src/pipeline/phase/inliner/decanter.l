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

	#define yyterminate() return RELOG_DECANTER_END;

	#define BEGINCONTEXT(ctx) {\
		yy_push_state(ctx);\
		m_l.flow("begin context");\
	}

	#define ENDCONTEXT() {\
		yy_pop_state();\
		m_l.flow("end context");\
	}
%}

/* end of stream is handled by inliner, when eof is encountered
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

{SL} {
	// ignore comment start/end tokens inside of string literals
	yyout << yytext;
}

<*>"//"([^\n]|\\\n|\\\r\n)* {
	if(YY_START == ctxMultilineComment || YY_START == ctxCodeDisablingComment)
		REJECT;
	yyout << RELOG_DECANTER_WS;
	m_l.flow("comment: %s", yytext);
}

<*>"/*" {
	if(YY_START == ctxMultilineComment || YY_START == ctxCodeDisablingComment)
		REJECT;
	m_l.flow("begin multiline comment");
	BEGINCONTEXT(ctxMultilineComment);
}

<*>"/---" {
	if(YY_START == ctxMultilineComment)
		REJECT;
	m_l.flow("begin code disabling comment");
	BEGINCONTEXT(ctxCodeDisablingComment);
}

<ctxMultilineComment>"*/" {
	m_l.flow("end multiline comment");
	yyout << RELOG_DECANTER_WS;
	ENDCONTEXT();
}

<ctxMultilineComment>[^\*\/\r\n]* {
	m_l.flow("multi-line comment: %s", yytext);
}

<ctxMultilineComment>\*

<ctxMultilineComment>\/

<ctxMultilineComment>{NL}

<ctxCodeDisablingComment>"---/" {
	m_l.flow("end code disabling comment");
	yyout << RELOG_DECANTER_WS;
	ENDCONTEXT();
}

<ctxCodeDisablingComment>[^\-\/\r\n]* {
	m_l.flow("code-disabling comment: %s", yytext);
}

<ctxCodeDisablingComment>\-

<ctxCodeDisablingComment>\/

<ctxCodeDisablingComment>{NL}

\\{NL}

<<EOF>> {
	m_l.flow("eof");
	yyterminate();
}

%%

#pragma clang diagnostic pop
#pragma GCC diagnostic pop
