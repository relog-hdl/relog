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
	#pragma GCC diagnostic ignored "-Wswitch-default"
	#pragma GCC diagnostic ignored "-Wunused-function"
	#pragma GCC diagnostic ignored "-Wsuggest-attribute=noreturn"

	#include <pipeline/phase/lex/lexer.hpp>
	#include <pipeline/phase/parse/parser.y.hpp>

	#include <util/string.hpp>

	#include "lexer.cl.h"

	#define yyterminate() return relog::pipeline::parse::Parser::make_END(m_loc);

	using relog::pipeline::parse::Parser;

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
				m_loc->columns(m_tab_size); \
			else \
				m_loc->columns();
%}

/* disable stdout printouts */
%option nodefault

%option c++
%option yyclass="Lexer"
%option prefix="Lexer_"

/* whitespace */
WS      [ \t]

/* newline */
NL      (\r\n|\r|\n)

/* whitespace or newline */
WSNL    " "|\r\n|\r|\n|\t

/* token separator */
TS      [^_0-9a-zA-Z]

/* identifier */
ID      [_a-zA-Z]+[_0-9a-zA-Z]*

/* unbased number */
UN      [0-9]+[0-9_]*

/* based number */
BN      ([1-9]+[0-9_]*)?[ \t]*'[bBoOdDhH][ \t]*[0-9a-fA-FxXzZ?_]+

/* real number */
RN      [0-9]+[0-9_]*(\.[0-9][0-9_]*)?([eE][+-]?[0-9_]+)?

/* string literal */
SL      \"([^"\\]|\\.)*\"

%x ctxEdgeDescriptor

%%

%{
	m_loc->step();
%}

if/{TS} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> if: ");
#endif
	return Parser::make_if(m_loc);
}

else/{TS} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> else: ");
#endif
	return Parser::make_else(m_loc);
}

switch/{TS} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> switch: ");
#endif
	return Parser::make_switch(m_loc);
}

zswitch/{TS} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> zswitch: ");
#endif
	return Parser::make_zswitch(m_loc);
}

xswitch/{TS} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> xswitch: ");
#endif
	return Parser::make_xswitch(m_loc);
}

case/{TS} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> case: ");
#endif
	return Parser::make_case(m_loc);
}

default/{TS} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> default: ");
#endif
	return Parser::make_default(m_loc);
}

while/{TS} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> while: ");
#endif
	return Parser::make_while(m_loc);
}

do/{TS} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> do: ");
#endif
	return Parser::make_do(m_loc);
}

for/{TS} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> for: ");
#endif
	return Parser::make_for(m_loc);
}

generate/{TS} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> generate: ");
#endif
	return Parser::make_generate(m_loc);
}

repeat/{TS} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> repeat: ");
#endif
	return Parser::make_repeat(m_loc);
}

@init/{TS} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> @init: ");
#endif
	std::shared_ptr<librelog::LocationReference> loc_ret = m_loc->separate_columns();
	queue(Parser::make_init(m_loc));
	return Parser::symbol_type(yytext[0], loc_ret);
}

@p/{TS} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> @p: ");
#endif
	std::shared_ptr<librelog::LocationReference> loc_ret = m_loc->separate_columns();
	queue(Parser::make_p(m_loc));
	return Parser::symbol_type(yytext[0], loc_ret);
}

@n/{TS} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> @n: ");
#endif
	std::shared_ptr<librelog::LocationReference> loc_ret = m_loc->separate_columns();
	queue(Parser::make_n(m_loc));
	return Parser::symbol_type(yytext[0], loc_ret);
}

@e/{TS} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> @e: ");
#endif
	BEGINCONTEXT(ctxEdgeDescriptor);
	std::shared_ptr<librelog::LocationReference> loc_ret = m_loc->separate_columns();
	queue(Parser::make_e(m_loc));
	return Parser::symbol_type(yytext[0], loc_ret);
}

wire/{TS} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> wire: ");
#endif
	flow("wire");
	return Parser::make_net(RelogLogicType::LogicType::WIRE, m_loc);
}

wand/{TS} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> wand: ");
#endif
	flow("wand");
	return Parser::make_net(RelogLogicType::LogicType::WAND, m_loc);
}

wor/{TS} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> wor: ");
#endif
	flow("wor");
	return Parser::make_net(RelogLogicType::LogicType::WOR, m_loc);
}

tri/{TS} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> tri: ");
#endif
	flow("tri");
	return Parser::make_net(RelogLogicType::LogicType::TRI, m_loc);
}

triand/{TS} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> triand: ");
#endif
	flow("triand");
	return Parser::make_net(RelogLogicType::LogicType::TRIAND, m_loc);
}

trior/{TS} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> trior: ");
#endif
	flow("trior");
	return Parser::make_net(RelogLogicType::LogicType::TRIOR, m_loc);
}

tri0/{TS} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> tri0: ");
#endif
	flow("tri0");
	return Parser::make_net(RelogLogicType::LogicType::TRI0, m_loc);
}

tri1/{TS} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> tri1: ");
#endif
	flow("tri1");
	return Parser::make_net(RelogLogicType::LogicType::TRI1, m_loc);
}

supply0/{TS} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> supply0: ");
#endif
	flow("supply0");
	return Parser::make_net(RelogLogicType::LogicType::SUPPLY0, m_loc);
}

supply1/{TS} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> supply1: ");
#endif
	flow("supply1");
	return Parser::make_net(RelogLogicType::LogicType::SUPPLY1, m_loc);
}

reg/{TS} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> reg: ");
#endif
	flow("reg");
	return Parser::make_reg(RelogLogicType::LogicType::REG, m_loc);
}

trireg/{TS} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> trireg: ");
#endif
	return Parser::make_trireg(m_loc);
}

in/{TS} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> in: ");
#endif
	return Parser::make_in(m_loc);
}

out/{TS} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> out: ");
#endif
	return Parser::make_out(m_loc);
}

io/{TS} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> io: ");
#endif
	return Parser::make_io(m_loc);
}

module/{TS} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> module: ");
#endif
	return Parser::make_module(m_loc);
}

">=" {
	flow("opGtEq");
	return Parser::make_opGtEq(m_loc);
}

"=<" {
	flow("opEqLt");
	return Parser::make_opEqLt(m_loc);
}

"==" {
	flow("opEqEq");
	return Parser::make_opEqEq(m_loc);
}

"!=" {
	flow("opExclEq");
	return Parser::make_opExclEq(m_loc);
}

"===" {
	flow("opEqEqEq");
	return Parser::make_opEqEqEq(m_loc);
}

"!==" {
	flow("opExclEqEq");
	return Parser::make_opExclEqEq(m_loc);
}

"&&" {
	flow("opAmpAmp");
	return Parser::make_opAmpAmp(m_loc);
}

"||" {
	flow("opPipePipe");
	return Parser::make_opPipePipe(m_loc);
}

"<-" {
	flow("opLtDash");
	return Parser::make_opLtDash(m_loc);
}

"<->" {
	flow("opLtDashGt");
	return Parser::make_opLtDashGt(m_loc);
}

"->" {
	flow("opDashGt");
	return Parser::make_opDashGt(m_loc);
}

"<=" {
	flow("opLtEq");
	return Parser::make_opLtEq(m_loc);
}

"<=>" {
	flow("opLtEqGt");
	return Parser::make_opLtEqGt(m_loc);
}

"=>" {
	flow("opEqGt");
	return Parser::make_opEqGt(m_loc);
}

"~&" {
	flow("opTildAmp");
	return Parser::make_opTildAmp(m_loc);
}

"~|" {
	flow("opCaretPipe");
	return Parser::make_opTildPipe(m_loc);
}

"~^" {
	flow("opTildCaret");
	return Parser::make_opTildCaret(m_loc);
}

"^~" {
	flow("opCaretTild");
	return Parser::make_opCaretTild(m_loc);
}

"<<" {
	flow("opLtLt");
	return Parser::make_opLtLt(m_loc);
}

">>" {
	flow("opGtGt");
	return Parser::make_opGtGt(m_loc);
}

"<<<" {
	flow("opLtLtLt");
	return Parser::make_opLtLtLt(m_loc);
}

">>>" {
	flow("opGtGtGt");
	return Parser::make_opGtGtGt(m_loc);
}

\<|\> {
	switch(yytext[0]) {
		case '<':
			flow("lt");
			return Parser::symbol_type('<', m_loc);
		case '>':
			flow("gt");
			return Parser::symbol_type('>', m_loc);
		default:
			LexerError(relog::service::logging::LogLevel::WARNING, "lt/gt unknown token");
			return Parser::symbol_type(yytext[0], m_loc);
	}
}

\^|\&|\||\~|\!|\+|\-|\*|\/|\%|\= {
	flow("op: %c", yytext[0]);
	return Parser::symbol_type(yytext[0], m_loc);
}

\?|\:|\@|\# {
	//flow("control flow: %c", yytext[0]);
	return Parser::symbol_type(yytext[0], m_loc);
}

\[|\]|\(|\)|\{|\} {
	//flow("brace: %c", yytext[0]);
	return Parser::symbol_type(yytext[0], m_loc);
}

\.|\,|\; {
	//flow("separator: %c", yytext[0]);
	return Parser::symbol_type(yytext[0], m_loc);
}

{ID} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> identifier: ");
#endif
	flow("identifier: %s", yytext);
	return Parser::make_identifier(yytext, m_loc);
}

{UN} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> unsigned number: ");
#endif
	flow("unum: %s", yytext);
	return Parser::make_unsigned_number(yytext, m_loc);
}

{BN} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> based number: ");
#endif
	flow("bnum: %s", yytext);
	return Parser::make_based_number(yytext, m_loc);
}

{RN} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> real number: ");
#endif
	flow("rnum: %s", yytext);
	return Parser::make_real_number(yytext, m_loc);
}

{SL} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> string literal: ");
#endif
	flow("stringlit: %s", yytext);
	std::string str = yytext;
	std::string trimmed_str = str.substr(1, str.size()-2);
	relogstd::desanitize_string(trimmed_str);
	return Parser::make_string(trimmed_str, m_loc);
}

{WS} {
	m_loc->step();
}

{NL} {
	m_loc->step();
}

. {
	m_loc->step();
	LexerError(relog::service::logging::LogLevel::WARNING, "unknown character");
}

<<EOF>> {
	flow("eof");
	yyterminate();
}

<ctxEdgeDescriptor>{WS} {
	m_loc->step();
}

<ctxEdgeDescriptor>{NL} {
	m_loc->step();
}

<ctxEdgeDescriptor>[01x]{2}/{TS} {
#if RELOG_CONFIG_LEXER_DEBUG_LOCATIONS
	m_loc->printout(std::cerr, ">>> edge descriptor: ");
#endif
	ENDCONTEXT();
	flow("edge descriptor: %s", yytext);
	return Parser::make_edge_descriptor(yytext, m_loc);
}

<ctxEdgeDescriptor>[^ \t\r\n]+ {
	m_loc->step();
	ENDCONTEXT();
	std::string str = "unexpected string, expected edge descriptor: ";
	str.append(yytext);
	LexerError(relog::service::logging::LogLevel::WARNING, str.c_str());
}

%%

int Lexer_FlexLexer::yywrap() {
	return 1;
}

#pragma GCC diagnostic pop
