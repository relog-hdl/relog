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

	#define yyterminate() return relog::pipeline::parse::Parser::make_END();

	using relog::pipeline::parse::Parser;

	#define BEGINCONTEXT(ctx) {\
		yy_push_state(ctx);\
		flow("begin context");\
	}

	#define ENDCONTEXT() {\
		yy_pop_state();\
		flow("end context");\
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

@p/{TS} {
	queue(Parser::make_p());
	return yytext[0];
}

@n/{TS} {
	queue(Parser::make_n());
	return yytext[0];
}

@e/{TS} {
	BEGINCONTEXT(ctxEdgeDescriptor);
	queue(Parser::make_e());
	return yytext[0];
}

wire|wand|wor|tri|triand|trior|tri0|tri1|supply0|supply1/{TS} {
	flow("net: %s", yytext);
	return Parser::make_net(yytext);
}

reg/{TS} {
	flow("reg");
	return Parser::make_reg();
}

trireg/{TS} {
	flow("trireg");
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
	flow("opGtEq");
	return Parser::make_opGtEq();
}

"=<" {
	flow("opEqLt");
	return Parser::make_opEqLt();
}

"==" {
	flow("opEqEq");
	return Parser::make_opEqEq();
}

"!=" {
	flow("opExclEq");
	return Parser::make_opExclEq();
}

"===" {
	flow("opEqEqEq");
	return Parser::make_opEqEqEq();
}

"!==" {
	flow("opExclEqEq");
	return Parser::make_opExclEqEq();
}

"&&" {
	flow("opAmpAmp");
	return Parser::make_opAmpAmp();
}

"||" {
	flow("opPipePipe");
	return Parser::make_opPipePipe();
}

"<-" {
	flow("opLtDash");
	return Parser::make_opLtDash();
}

"<->" {
	flow("opLtDashGt");
	return Parser::make_opLtDashGt();
}

"->" {
	flow("opDashGt");
	return Parser::make_opDashGt();
}

"<=" {
	flow("opLtEq");
	return Parser::make_opLtEq();
}

"<=>" {
	flow("opLtEqGt");
	return Parser::make_opLtEqGt();
}

"=>" {
	flow("opEqGt");
	return Parser::make_opEqGt();
}

"~&" {
	flow("opTildAmp");
	return Parser::make_opTildAmp();
}

"~|" {
	flow("opCaretPipe");
	return Parser::make_opTildPipe();
}

"~^" {
	flow("opTildCaret");
	return Parser::make_opTildCaret();
}

"^~" {
	flow("opCaretTild");
	return Parser::make_opCaretTild();
}

"<<" {
	flow("opLtLt");
	return Parser::make_opLtLt();
}

">>" {
	flow("opGtGt");
	return Parser::make_opGtGt();
}

"<<<" {
	flow("opLtLtLt");
	return Parser::make_opLtLtLt();
}

">>>" {
	flow("opGtGtGt");
	return Parser::make_opGtGtGt();
}

\<|\> {
	switch(yytext[0]) {
		case '<':
			flow("lt");
			return '<';
		case '>':
			flow("gt");
			return '>';
		default:
			warning("lt/gt unknown token");
			return yytext[0];
	}
}

\^|\&|\||\~|\!|\+|\-|\*|\/|\%|\= {
	flow("op: %c", yytext[0]);
	return yytext[0];
}

\?|\:|\@|\# {
	//flow("control flow: %c", yytext[0]);
	return yytext[0];
}

\[|\]|\(|\)|\{|\} {
	//flow("brace: %c", yytext[0]);
	return yytext[0];
}

\.|\,|\; {
	//flow("separator: %c", yytext[0]);
	return yytext[0];
}

{ID} {
	flow("identifier: %s", yytext);
	return Parser::make_identifier(yytext);
}

{UN} {
	flow("unum: %s", yytext);
	return Parser::make_unsigned_number(yytext);
}

{BN} {
	flow("bnum: %s", yytext);
	return Parser::make_based_number(yytext);
}

{RN} {
	flow("rnum: %s", yytext);
	return Parser::make_real_number(yytext);
}

{SL} {
	flow("stringlit: %s", yytext);
	std::string str = yytext;
	std::string trimmed_str = str.substr(1, str.size()-2);
	relogstd::desanitize_string(trimmed_str);
	return Parser::make_string(trimmed_str);
}

{WS}

{NL}

. {
	warning("unknown character");
}

<<EOF>> {
	flow("eof");
	yyterminate();
}

<ctxEdgeDescriptor>{WS}

<ctxEdgeDescriptor>{NL}

<ctxEdgeDescriptor>[01x]{2}/{TS} {
	ENDCONTEXT();
	flow("edge descriptor: %s", yytext);
	return Parser::make_edge_descriptor(yytext);
}

<ctxEdgeDescriptor>[^ \t\r\n]+ {
	ENDCONTEXT();
	warning("unexpected string, expected edge descriptor: %s", yytext);
}

%%

#pragma GCC diagnostic pop
