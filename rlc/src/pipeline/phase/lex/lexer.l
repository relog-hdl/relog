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

	#define yyterminate() return relog::pipeline::parse::Parser::make_END();

	using relog::pipeline::parse::Parser;

	#define BEGINCONTEXT(ctx) {\
		yy_push_state(ctx);\
		m_l.flow("begin context");\
	}

	#define ENDCONTEXT() {\
		yy_pop_state();\
		m_l.flow("end context");\
	}
%}

/* disable stdout printouts */
%option nodefault

/* end of stream is handled by inliner, when eof is encountered
   that means lexer's job is finished and yyterminate should be called */
%option noyywrap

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

if/{TS} {
	return Parser::make_if();
}

else/{TS} {
	return Parser::make_else();
}

switch/{TS} {
	return Parser::make_switch();
}

zswitch/{TS} {
	return Parser::make_zswitch();
}

xswitch/{TS} {
	return Parser::make_xswitch();
}

case/{TS} {
	return Parser::make_case();
}

default/{TS} {
	return Parser::make_default();
}

while/{TS} {
	return Parser::make_while();
}

do/{TS} {
	return Parser::make_do();
}

for/{TS} {
	return Parser::make_for();
}

generate/{TS} {
	return Parser::make_generate();
}

repeat/{TS} {
	return Parser::make_repeat();
}

@init/{TS} {
	queue(Parser::make_init());
	return yytext[0];
}

@rise/{TS} {
	queue(Parser::make_rise());
	return yytext[0];
}

@fall/{TS} {
	queue(Parser::make_fall());
	return yytext[0];
}

@edge/{TS} {
	BEGINCONTEXT(ctxEdgeDescriptor);
	queue(Parser::make_edge());
	return yytext[0];
}

wire|wand|wor|tri|triand|trior|tri0|tri1|supply0|supply1/{TS} {
	m_l.flow("net: %s", yytext);
	return Parser::make_net(yytext);
}

reg/{TS} {
	m_l.flow("reg");
	return Parser::make_reg();
}

trireg/{TS} {
	m_l.flow("trireg");
	return Parser::make_trireg();
}

in/{TS} {
	return Parser::make_in();
}

out/{TS} {
	return Parser::make_out();
}

io/{TS} {
	return Parser::make_io();
}

module/{TS} {
	return Parser::make_module();
}

">=" {
	m_l.flow("opGtEq");
	return Parser::make_opGtEq();
}

"=<" {
	m_l.flow("opEqLt");
	return Parser::make_opEqLt();
}

"==" {
	m_l.flow("opEqEq");
	return Parser::make_opEqEq();
}

"!=" {
	m_l.flow("opExclEq");
	return Parser::make_opExclEq();
}

"===" {
	m_l.flow("opEqEqEq");
	return Parser::make_opEqEqEq();
}

"!==" {
	m_l.flow("opExclEqEq");
	return Parser::make_opExclEqEq();
}

"&&" {
	m_l.flow("opAmpAmp");
	return Parser::make_opAmpAmp();
}

"||" {
	m_l.flow("opPipePipe");
	return Parser::make_opPipePipe();
}

"<-" {
	m_l.flow("opLtDash");
	return Parser::make_opLtDash();
}

"<->" {
	m_l.flow("opLtDashGt");
	return Parser::make_opLtDashGt();
}

"->" {
	m_l.flow("opDashGt");
	return Parser::make_opDashGt();
}

"<=" {
	m_l.flow("opLtEq");
	return Parser::make_opLtEq();
}

"<=>" {
	m_l.flow("opLtEqGt");
	return Parser::make_opLtEqGt();
}

"=>" {
	m_l.flow("opEqGt");
	return Parser::make_opEqGt();
}

"~&" {
	m_l.flow("opTildAmp");
	return Parser::make_opTildAmp();
}

"~|" {
	m_l.flow("opCaretPipe");
	return Parser::make_opTildPipe();
}

"~^" {
	m_l.flow("opTildCaret");
	return Parser::make_opTildCaret();
}

"^~" {
	m_l.flow("opCaretTild");
	return Parser::make_opCaretTild();
}

"<<" {
	m_l.flow("opLtLt");
	return Parser::make_opLtLt();
}

">>" {
	m_l.flow("opGtGt");
	return Parser::make_opGtGt();
}

"<<<" {
	m_l.flow("opLtLtLt");
	return Parser::make_opLtLtLt();
}

">>>" {
	m_l.flow("opGtGtGt");
	return Parser::make_opGtGtGt();
}

\<|\> {
	switch(yytext[0]) {
		case '<':
			m_l.flow("lt");
			return '<';
		case '>':
			m_l.flow("gt");
			return '>';
		default:
			m_l.warning("lt/gt unknown token");
			return yytext[0];
	}
}

\^|\&|\||\~|\!|\+|\-|\*|\/|\%|\= {
	m_l.flow("op: %c", yytext[0]);
	return yytext[0];
}

\?|\:|\@|\# {
	//m_l.flow("control flow: %c", yytext[0]);
	return yytext[0];
}

\[|\]|\(|\)|\{|\} {
	//m_l.flow("brace: %c", yytext[0]);
	return yytext[0];
}

\.|\,|\; {
	//m_l.flow("separator: %c", yytext[0]);
	return yytext[0];
}

{ID} {
	m_l.flow("identifier: %s", yytext);
	return Parser::make_identifier(yytext);
}

{UN} {
	m_l.flow("unum: %s", yytext);
	return Parser::make_unsigned_number(yytext);
}

{BN} {
	m_l.flow("bnum: %s", yytext);
	return Parser::make_based_number(yytext);
}

{RN} {
	m_l.flow("rnum: %s", yytext);
	return Parser::make_real_number(yytext);
}

{SL} {
	m_l.flow("stringlit: %s", yytext);
	std::string str = yytext;
	std::string trimmed_str = str.substr(1, str.size()-2);
	relogstd::desanitize_string(trimmed_str);
	return Parser::make_string(trimmed_str);
}

{WS}

{NL}

. {
	m_l.warning("unknown character");
}

<<EOF>> {
	m_l.flow("eof");
	yyterminate();
}

<ctxEdgeDescriptor>{WS}

<ctxEdgeDescriptor>{NL}

<ctxEdgeDescriptor>[01x]{2}/{TS} {
	ENDCONTEXT();
	m_l.flow("edge descriptor: %s", yytext);
	return Parser::make_edge_descriptor(yytext);
}

<ctxEdgeDescriptor>[^ \t\r\n]+ {
	ENDCONTEXT();
	m_l.warning("unexpected string, expected edge descriptor: %s", yytext);
}

%%

#pragma GCC diagnostic pop
