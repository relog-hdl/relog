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

	#include <pipeline/phase/inliner/inliner.hpp>

	#include <rlc/constants.h>

	#include "inliner.cl.h"

	/* Inliner needs to return continue token upon EOF
	   so that previously echoed characters get noticed
	   by Lexer, only after that can it send end token */
	#define yyterminate() \
		m_mark_eof = true; \
		return RELOG_INLINER_END;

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

%option c++
%option yyclass="Inliner"
%option prefix="Inliner_"

/* whitespace */
WS      [ \t]

/* newline */
NL      (\r\n|\r|\n)

/* token separator */
TS      [^_0-9a-zA-Z]

/* identifier */
ID      [_a-zA-Z]+[_0-9a-zA-Z]*

/* string literal */
SL      \"([^"\\]|\\.)*\"

%x ctxMacroArgumentsPre

%x ctxMacroArguments

%x ctxMacroArgumentsBracedInside

%x ctxPreprocessor

%x ctxPreprocessorShadowed

%x ctxPreprocessorUnrecognized

%x ctxInclude

%x ctxDefine

%x ctxDefineObjectLikeMacro

%x ctxDefineFunctionLikeMacro

%x ctxDefineFunctionLikeMacroArgs

%x ctxDefineFunctionLikeMacroReplacement

%x ctxUndef

%x ctxIfdef

%x ctxIfndef

%x ctxElifdef

%x ctxElifndef

%x ctxElse

%x ctxEndif

%x ctxConditionalCompilation

%%

<INITIAL,ctxConditionalCompilation>{SL} {
	// ignore preprocessor directives inside of string literals
	if(ccAllowsComp())
		yyout << yytext;
}

<INITIAL,ctxConditionalCompilation>^{WS}*` {
	flow("begin preprocessor directive");
	BEGINCONTEXT(ctxPreprocessor);
}

<INITIAL,ctxConditionalCompilation>{ID}/{TS} {
	if(ccAllowsComp())
	{
		std::string id{yytext};
		if(m_object_like_macros.count(id) > 0)
		{
			m_expand_macro = std::make_unique<ExpandMacroStatus>();
			m_expand_macro->m_name = id;
			m_loc_head->columns(-yyleng);
			syncBody();
			m_loc_head->step();
			m_loc_head->columns(yyleng);
#if RELOG_CONFIG_INLINER_DEBUG_LOCATIONS
			m_loc_head->printout(std::cerr, "pre-ret inliner head (retval MACRO_BEGIN): ");
			m_loc_body->printout(std::cerr, "pre-ret inliner body (retval MACRO_BEGIN): ");
#endif
			handleExpandObjectLike();
			return RELOG_INLINER_MACRO_BEGIN;
		}
		else if(m_function_like_macros.count(id) > 0)
		{
			m_expand_macro = std::make_unique<ExpandMacroStatus>();
			m_expand_macro->m_name = id;
			m_expand_macro->m_arg_root = std::make_unique<ExpandMacroArgCall>(id);
			flow("collecting arguments for function-like macro");
			BEGINCONTEXT(ctxMacroArgumentsPre);
			m_loc_head->columns(-yyleng);
			syncBody();
			m_loc_head->step();
			m_loc_head->columns(yyleng);
#if RELOG_CONFIG_INLINER_DEBUG_LOCATIONS
			m_loc_head->printout(std::cerr, "function expand start inliner head: ");
			m_loc_body->printout(std::cerr, "function expand start inliner body: ");
#endif
		}
		else
			yyout << yytext;
	}
}

<ctxMacroArgumentsPre>\({WS}*\)

<ctxMacroArgumentsPre>\(/{WS}*[^\,\)] {
	BEGINCONTEXT(ctxMacroArguments);
}

<ctxMacroArgumentsPre>\(/{WS}*\, {
	BEGINCONTEXT(ctxMacroArguments);
	m_expand_macro->pushArgPlain("");
}

<ctxMacroArguments,ctxMacroArgumentsBracedInside>{WS}

<ctxMacroArguments,ctxMacroArgumentsBracedInside>[^ \t\(\)\,\r\n]+/{WS}*\( {
	m_expand_macro->pushArgCall(yytext);
}

<ctxMacroArguments,ctxMacroArgumentsBracedInside>[^ \t\(\)\,\r\n]+/{WS}*[\)\,] {
	m_expand_macro->pushArgPlain(yytext);
}

<ctxMacroArguments,ctxMacroArgumentsBracedInside>\({WS}*/\, {
	BEGINCONTEXT(ctxMacroArgumentsBracedInside);
	m_expand_macro->pushArgPlain("");
}

<ctxMacroArguments,ctxMacroArgumentsBracedInside>\({WS}*/\( {
	BEGINCONTEXT(ctxMacroArgumentsBracedInside);
	m_expand_macro->pushArgCall("");
}

<ctxMacroArguments,ctxMacroArgumentsBracedInside>\({WS}*/\) {
	BEGINCONTEXT(ctxMacroArgumentsBracedInside);
	m_expand_macro->pushArgPlain("");
}

<ctxMacroArguments,ctxMacroArgumentsBracedInside>\({WS}* {
	BEGINCONTEXT(ctxMacroArgumentsBracedInside);
}

<ctxMacroArgumentsBracedInside>\) {
	ENDCONTEXT(); // pops either to ctxMacroArgumentsBracedInside or to ctxMacroArguments
	              // in which case next brace will end macro arguments
	m_expand_macro->popPushBack();
}

<ctxMacroArguments,ctxMacroArgumentsBracedInside>\,{WS}*/\, {
	m_expand_macro->popPushBack();
	m_expand_macro->pushArgPlain("");
}

<ctxMacroArguments,ctxMacroArgumentsBracedInside>\,{WS}*/\( {
	m_expand_macro->popPushBack();
	m_expand_macro->pushArgCall("");
}

<ctxMacroArguments,ctxMacroArgumentsBracedInside>\,{WS}*/\) {
	m_expand_macro->popPushBack();
	m_expand_macro->pushArgPlain("");
}

<ctxMacroArguments,ctxMacroArgumentsBracedInside>\,{WS}* {
	m_expand_macro->popPushBack();
}

<ctxMacroArguments>\) {
	m_expand_macro->popPushBack();
	ENDCONTEXT();
	ENDCONTEXT(); // also pop ctxMacroArgumentsPre context
	handleExpandFunctionLike();
	// syncBody() already happened on macro identifier,
	// therefore not syncing
#if RELOG_CONFIG_INLINER_DEBUG_LOCATIONS
	m_loc_body->printout(std::cerr, "pre-ret inliner body (retval MACRO_BEGIN): ");
#endif
	return RELOG_INLINER_MACRO_BEGIN;
}

<ctxInclude>{WS}

<ctxInclude>\"([^\"\r\n]|\\\")*\"{WS}*{NL} {
	ENDCONTEXT();
	ENDCONTEXT(); // also pop ctxPreprocessor context
	handleInclude(yytext);
}

<ctxInclude>\<([^\<\>\r\n]|\\\<|\\\>)*\>{WS}*{NL} {
	ENDCONTEXT();
	ENDCONTEXT(); // also pop ctxPreprocessor context
	handleInclude(yytext);
}

<ctxDefine>{WS}

<ctxDefine>{ID}/\( {
	m_construct_macro->m_name = yytext;
	BEGINCONTEXT(ctxDefineFunctionLikeMacro);
}

<ctxDefine>{ID}/[^\(] {
	m_construct_macro->m_name = yytext;
	BEGINCONTEXT(ctxDefineObjectLikeMacro);
}

<ctxDefineObjectLikeMacro>{WS}

<ctxDefineObjectLikeMacro>{NL} {
	ENDCONTEXT();
	ENDCONTEXT(); // also pop ctxDefine context
	ENDCONTEXT(); // also pop ctxPreporcessor context
	handleDefineObjectLike();
}

<ctxDefineObjectLikeMacro>[^ \t\r\n][^\r\n]*/{NL} {
	m_construct_macro->m_repl = yytext;
}

<ctxDefineFunctionLikeMacro>\(/{WS}*[^\,] {
	BEGINCONTEXT(ctxDefineFunctionLikeMacroArgs);
}

<ctxDefineFunctionLikeMacro>\({WS}*[\,][^\r\n]*{NL} {
	ENDCONTEXT();
	ENDCONTEXT(); // also pop ctxDefine context
	ENDCONTEXT(); // also pop ctxPreporcessor context
	error("argument name cannot be empty");
	m_construct_macro = nullptr;
}

<ctxDefineFunctionLikeMacroArgs>{WS}

<ctxDefineFunctionLikeMacroArgs>[^\,\(\) \t\r\n][^\,\(\)\r\n]*/[\,\(\)] {
	m_construct_macro->m_args.push_back(yytext);
}

<ctxDefineFunctionLikeMacroArgs>\,/{WS}*[^\)\,]

<ctxDefineFunctionLikeMacroArgs>\,{WS}*[\)\,][^\r\n]*{NL} {
	ENDCONTEXT();
	ENDCONTEXT(); // also pop ctxDefineFunctionLikeMacro context
	ENDCONTEXT(); // also pop ctxDefine context
	ENDCONTEXT(); // also pop ctxPreporcessor context
	error("argument name cannot be empty");
	m_construct_macro = nullptr;
}

<ctxDefineFunctionLikeMacroArgs>\([^\r\n]*{NL} {
	ENDCONTEXT();
	ENDCONTEXT(); // also pop ctxDefineFunctionLikeMacro context
	ENDCONTEXT(); // also pop ctxDefine context
	ENDCONTEXT(); // also pop ctxPreporcessor context
	error("unexpected opening brace in macro definition argument list context");
	m_construct_macro = nullptr;
}

<ctxDefineFunctionLikeMacroArgs>\)/{TS} {
	ENDCONTEXT();
	BEGINCONTEXT(ctxDefineFunctionLikeMacroReplacement);
}

<ctxDefineFunctionLikeMacroReplacement>{WS}

<ctxDefineFunctionLikeMacroReplacement>{NL} {
	ENDCONTEXT();
	ENDCONTEXT(); // also pop ctxDefineFunctionLikeMacro context
	ENDCONTEXT(); // also pop ctxDefine context
	ENDCONTEXT(); // also pop ctxPreporcessor context
	handleDefineFunctionLike();
}

<ctxDefineFunctionLikeMacroReplacement>[^ \t\r\n][^\r\n]*/{NL} {
	m_construct_macro->m_repl = yytext;
}

<ctxUndef>{WS}

<ctxUndef>{NL} {
	ENDCONTEXT();
	ENDCONTEXT(); // also pop ctxPreporcessor context
}

<ctxUndef>{ID}/{WS}*{NL} {
	handleUndefine(yytext);
}

<ctxUndef>[^\r\n]*[^ \t0-9a-zA-Z_\r\n]+[^\r\n]*/{NL} {
	error("invalid undefine directive trailer: %s", yytext);
}

<ctxIfdef,ctxIfndef,ctxElifdef,ctxElifndef>{WS}

<ctxIfdef,ctxIfndef>{NL} {
	ENDCONTEXT();
	ENDCONTEXT(); // also pop ctxPreporcessor context
	BEGINCONTEXT(ctxConditionalCompilation);
}

<ctxElifdef,ctxElifndef>{NL} {
	ENDCONTEXT();
	ENDCONTEXT(); // also pop ctxPreporcessor context
}

<ctxIfdef,ctxIfndef>{ID}/{WS}*{NL} {
	handleIfDefined(yytext, YY_START == ctxIfndef);
}

<ctxElifdef,ctxElifndef>{ID}/{WS}*{NL} {
	handleElifDefined(yytext, YY_START == ctxElifndef);
}

<ctxIfdef,ctxIfndef,ctxElifdef,ctxElifndef>[^\r\n]*[^ \t0-9a-zA-Z_\r\n]+[^\r\n]*{NL} {
	ENDCONTEXT();
	ENDCONTEXT(); // also pop ctxPreporcessor context
	yytext[strlen(yytext)-1] = '\0';
	error("invalid definition-conditional directive trailer: %s", yytext);
}

<ctxEndif,ctxElse>{WS}

<ctxEndif>{NL} {
	ENDCONTEXT();
	ENDCONTEXT(); // also pop ctxPreporcessor context
	ENDCONTEXT(); // also pop ctxConditionalCompilation context
	handleEndif();
}

<ctxElse>{NL} {
	ENDCONTEXT();
	ENDCONTEXT(); // also pop ctxPreporcessor context
	handleElseDirective();
}

<ctxEndif,ctxElse>[^ \t\r\n]+[^\r\n]*/{NL} {
	error("invalid endif directive trailer: %s", yytext);
}

<ctxPreprocessor>{NL} {
	flow("end preprocessor directive");
	ENDCONTEXT();
}

<ctxPreprocessor>include/{TS} {
	BEGINCONTEXT(ccAllowsComp() ? ctxInclude : ctxPreprocessorShadowed);
}

<ctxPreprocessor>define/{TS} {
	if(ccAllowsComp())
	{
		BEGINCONTEXT(ctxDefine);
		m_construct_macro = std::make_unique<ConstructMacroStatus>();
	}
	else
		BEGINCONTEXT(ctxPreprocessorShadowed);
}

<ctxPreprocessor>undef/{TS} {
	BEGINCONTEXT(ccAllowsComp() ? ctxUndef : ctxPreprocessorShadowed);
}

<ctxPreprocessor>ifdef/{TS} {
	BEGINCONTEXT(ctxIfdef);
}

<ctxPreprocessor>ifndef/{TS} {
	BEGINCONTEXT(ctxIfndef);
}

<ctxPreprocessor>elifdef/{TS} {
	BEGINCONTEXT(ctxElifdef);
}

<ctxPreprocessor>elifndef/{TS} {
	BEGINCONTEXT(ctxElifndef);
}

<ctxPreprocessor>else/{TS} {
	BEGINCONTEXT(ctxElse);
}

<ctxPreprocessor>endif/{TS} {
	BEGINCONTEXT(ctxEndif);
}

<ctxPreprocessor>[^ \t\r\n]+/{TS} {
	warning("unrecognized preprocessor directive: %s", yytext);
	BEGINCONTEXT(ctxPreprocessorUnrecognized);
}

<ctxPreprocessorUnrecognized>{NL} {
	ENDCONTEXT();
	ENDCONTEXT(); // also pop ctxPreprocessor context
}

<ctxPreprocessorUnrecognized>[^\r\n]* {
	warning("ignoring unrecognized preprocessor directive trailer: %s", yytext);
}

<ctxPreprocessorShadowed>{NL} {
	ENDCONTEXT();
	ENDCONTEXT(); // also pop ctxPreprocessor context
}

<ctxPreprocessorShadowed>[^\r\n]*/{NL}

<ctxConditionalCompilation>{NL} {
	if(m_ccs_stack.top()->m_inside_match)
	{
		ECHO;
		syncBody();
#if RELOG_CONFIG_INLINER_DEBUG_LOCATIONS
		m_loc_body->printout(std::cerr, "pre-ret inliner body (retval CNT): ");
#endif
		return RELOG_INLINER_CNT;
	}
}

<ctxConditionalCompilation>. {
	if(m_ccs_stack.top()->m_inside_match)
		ECHO;
}

{NL} {
	ECHO;
	syncBody();
#if RELOG_CONFIG_INLINER_DEBUG_LOCATIONS
	m_loc_body->printout(std::cerr, "pre-ret inliner body (retval CNT): ");
#endif
	return RELOG_INLINER_CNT;
}

<<EOF>> {
	if(m_mark_end_of_macro)
	{
		m_mark_end_of_macro = false;
#if RELOG_CONFIG_INLINER_DEBUG_LOCATIONS
		m_loc_body->printout(std::cerr, "pre-ret inliner body (retval MACRO_END): ");
#endif
		return RELOG_INLINER_MACRO_END;
	}

	if(m_mark_tear_passthrough)
	{
		m_mark_tear_passthrough = false;
#if RELOG_CONFIG_INLINER_DEBUG_LOCATIONS
		m_loc_body->printout(std::cerr, "pre-ret inliner body (retval TEAR_PASSTHROUGH): ");
#endif
		return RELOG_INLINER_TEAR_PASSTHROUGH;
	}

	flow("eof");
	yyterminate();
}

%%

int Inliner_FlexLexer::yywrap() {
	return 1;
}

#pragma clang diagnostic pop
#pragma GCC diagnostic pop
