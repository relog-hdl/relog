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

{SL} {
	// ignore comment start/end tokens inside of string literals
	yyout << yytext;
}

<*>"//"([^\n]|\\\n|\\\r\n)* {
	if(YY_START == ctxMultilineComment || YY_START == ctxCodeDisablingComment)
		REJECT;
	yyout << RELOG_DECANTER_WS;
	flow("comment: %s", yytext);
}

<*>"/*" {
	if(YY_START == ctxMultilineComment || YY_START == ctxCodeDisablingComment)
		REJECT;
	flow("begin multiline comment");
	BEGINCONTEXT(ctxMultilineComment);
}

<*>"/---" {
	if(YY_START == ctxMultilineComment)
		REJECT;
	flow("begin code disabling comment");
	BEGINCONTEXT(ctxCodeDisablingComment);
}

<ctxMultilineComment>"*/" {
	flow("end multiline comment");
	yyout << RELOG_DECANTER_WS;
	ENDCONTEXT();
}

<ctxMultilineComment>[^\*\/\r\n]* {
	flow("multi-line comment: %s", yytext);
}

<ctxMultilineComment>\*

<ctxMultilineComment>\/

<ctxMultilineComment>{NL}

<ctxCodeDisablingComment>"---/" {
	flow("end code disabling comment");
	yyout << RELOG_DECANTER_WS;
	ENDCONTEXT();
}

<ctxCodeDisablingComment>[^\-\/\r\n]* {
	flow("code-disabling comment: %s", yytext);
}

<ctxCodeDisablingComment>\-

<ctxCodeDisablingComment>\/

<ctxCodeDisablingComment>{NL}

\\{NL}

{NL} {
	ECHO;
	return RELOG_DECANTER_CNT;
}

<<EOF>> {
	flow("eof");
	yyterminate();
}

%%

#pragma clang diagnostic pop
#pragma GCC diagnostic pop
