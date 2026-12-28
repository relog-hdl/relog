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

%require "3.2"
%skeleton "glr2.cc"
%defines
%define parse.assert

%define api.parser.class { Parser_BisonParser }
%define api.namespace { relog::pipeline::parse }

%locations
%define api.location.type { librelog::LocationReference }

%define api.token.constructor
%define api.value.type variant

%code requires
{
	#include <service/logging/loggerf.hpp>

	#include <librelog/location_reference.hpp>
	#include <librelog/synced_ptr.hpp>

	#include <librelog/ast.hpp>

	#include <cstdio>
	#include <cstdlib>

	namespace relog::pipeline::lex
	{
		class Lexer;
	}

	namespace relog::pipeline::parse
	{
		class Parser;
	}

	USING_LIBRELOG_AST_AST;
	using librelog::ast::make_node;

	#ifndef YY_NULLPTR
	#define YY_NULLPTR nullptr
	#endif
}

%code top
{
	#pragma GCC diagnostic push
	#pragma GCC diagnostic ignored "-Wshadow"
	#pragma GCC diagnostic ignored "-Wunknown-pragmas"
	#pragma GCC diagnostic ignored "-Wsuggest-attribute=noreturn"

	#pragma clang diagnostic push
	#pragma clang diagnostic ignored "-Wunused-but-set-variable"

	#include <pipeline/phase/lex/lexer.hpp>
	#include <pipeline/phase/parse/parser.y.hpp>
	#include <pipeline/phase/parse/parser.hpp>

	#include <utility>

	#include <cstdlib>

	#include "parser.cl.h"
	#undef error // this macro conflicts with bison internals

	using relog::pipeline::lex::Lexer;
	using namespace relog::pipeline::parse;

	static Parser::symbol_type yylex(Lexer &lexer)
	{
		return lexer.getNextToken();
	}

	#ifndef YYLLOC_DEFAULT
	#define YYLLOC_DEFAULT(Current, Rhs, N) \
		do \
		if(N) \
		{ \
			(Current).begin  = YYRHSLOC (Rhs, 1).begin; \
			(Current).end    = YYRHSLOC (Rhs, N).end; \
		} \
		else \
		{ \
			(Current).begin = (Current).end = YYRHSLOC (Rhs, 0).end; \
		} \
		while(false)
	#endif
}

%lex-param { relog::pipeline::lex::Lexer &m_lexer }
%parse-param { relog::pipeline::parse::Parser &m_self }
%parse-param { relog::pipeline::lex::Lexer &m_lexer }
%parse-param { relog::service::logging::Loggerf &m_l }
%parse-param { librelogstd::synced_ptr<IRelogNode> &m_ast_root }

%define parse.trace
%define parse.error verbose

%define api.token.prefix {TOKEN_}

%token END 0 "eof"

%token module;

%token in;
%token out;
%token io;

%token if;
%token else;
%token switch;
%token zswitch;
%token xswitch;
%token case;
%token default;

%token while;
%token do;
%token for;

%token generate;
%token repeat;

%token init;
%token p;
%token n;
%token e;

%token <std::string> identifier;
%token <RelogNetType::NetType> net;
%token <RelogVariableType::VariableType> reg;
%token trireg;

%token <std::string> edge_descriptor;
%token <std::string> unsigned_number;
%token <std::string> based_number;
%token <std::string> real_number;
%token <std::string> string;


%token opGtEq ">=";
%token opEqLt "=<";
%token opEqEq "==";
%token opExclEq "!=";
%token opEqEqEq "===";
%token opExclEqEq "!==";

%token opAmpAmp "&&";
%token opPipePipe "||";

%token opLtDash "<-";
%token opLtDashGt "<->";
%token opDashGt "->";

%token opLtEq "<=";
%token opLtEqGt "<=>";
%token opEqGt "=>";

%token lt "<";
%token gt ">";

%token opLtLt "<<";
%token opGtGt ">>";
%token opLtLtLt "<<<";
%token opGtGtGt ">>>";

%token opTildAmp "~&";
%token opTildPipe "~|";
%token opTildCaret "~^";
%token opCaretTild "^~";

%token '^' '&' '|' '~' '!' '+' '-' '*' '/' '%' '=';


%token '?' ':' '@' '#';
%token '[' ']' '(' ')' '{' '}';
%token '.' ',' ';';

%nonassoc IF_STMT
%nonassoc else

%right '?' TERNARYCOND
%left "||"
%left "&&"
%left '|'
%left '^' "^~" "~^"
%left '&'

%left "==" "!=" "===" "!=="
%left '<' '>' "=<" ">="
%left "<<" ">>" "<<<" ">>>"
%left '+' '-'
%left '*' '/' '%'
%right UNARYPLUS UNARYMINUS '!' '~' UNARYAMP "~&" UNARYPIPE "~|" UNARYCARET UNARYTILDCARET UNARYCARETTILD
%left '[' // bit/part selects

%type <librelogstd::synced_ptr<RelogTopLevelStatementList>> top_level_statement_list
%type <std::optional<librelogstd::synced_ptr<IRelogStatement>>> top_level_statement

%type <librelogstd::synced_ptr<IRelogStatement>> module_decl
%type <librelogstd::synced_ptr<IRelogStatement>> module_defn
%type <librelogstd::synced_ptr<RelogNamedType>> module_head
%type <std::vector<librelogstd::synced_ptr<RelogModuleParameterDeclaration>>> module_parameter_decl_wagon_opt
%type <std::vector<librelogstd::synced_ptr<RelogModuleParameterDeclaration>>> module_parameter_decl_wagon
%type <std::vector<librelogstd::synced_ptr<RelogModuleParameterDeclaration>>> module_parameter_decl_list
%type <librelogstd::synced_ptr<RelogModuleParameterDeclaration>> module_parameter_decl
%type <std::vector<librelogstd::synced_ptr<RelogModuleConnectionDeclaration>>> module_connection_decl_list_opt
%type <std::vector<librelogstd::synced_ptr<RelogModuleConnectionDeclaration>>> module_connection_decl_list
%type <librelogstd::synced_ptr<RelogModuleConnectionDeclaration>> module_connection_decl
%type <RelogModuleConnectionDeclarationAssignment::AssignmentType> module_connection_assignment_type
%type <librelogstd::synced_ptr<RelogStatementList>> module_body

%type <librelogstd::synced_ptr<RelogStatementList>> statement_list_opt
%type <librelogstd::synced_ptr<RelogStatementList>> statement_list
%type <librelogstd::synced_ptr<RelogStatementList>> statement_loop_cond
%type <std::optional<librelogstd::synced_ptr<IRelogStatement>>> statement

%type <librelogstd::synced_ptr<IRelogStatement>> statement_if_cond
%type <librelogstd::synced_ptr<RelogIfConditional>> if_head

%type <librelogstd::synced_ptr<IRelogStatement>> statement_switch_cond
%type <librelogstd::synced_ptr<RelogSwitchConditional>> switch_head
%type <RelogSwitchConditional::SwitchType> switch_type_keyword
%type <std::vector<librelogstd::synced_ptr<RelogSwitchCase>>> switch_cond_case_list_opt
%type <std::vector<librelogstd::synced_ptr<RelogSwitchCase>>> switch_cond_case_list
%type <librelogstd::synced_ptr<RelogSwitchCase>> switch_cond_case
%type <librelogstd::synced_ptr<RelogSwitchCase>> case_cond
%type <std::vector<librelogstd::synced_ptr<IRelogExpression>>> case_cond_expr_list

%type <librelogstd::synced_ptr<IRelogStatement>> statement_while_loop
%type <librelogstd::synced_ptr<IRelogStatement>> statement_do_while_loop
%type <librelogstd::synced_ptr<RelogWhileLoop>> while_head

%type <librelogstd::synced_ptr<IRelogStatement>> statement_for_loop
%type <librelogstd::synced_ptr<RelogForLoop>> for_head
%type <librelogstd::synced_ptr<RelogLoopAssignment>> assignment_loop

%type <librelogstd::synced_ptr<IRelogStatement>> statement_at_event
%type <librelogstd::synced_ptr<IRelogStatement>> statement_at_every
%type <std::vector<librelogstd::synced_ptr<IRelogAtEventSpecifier>>> at_event_specifier_list_or_auto
%type <std::vector<librelogstd::synced_ptr<IRelogAtEventSpecifier>>> at_event_specifier_list
%type <librelogstd::synced_ptr<IRelogAtEventSpecifier>> at_event_specifier
%type <RelogAtEventSpecifierSignalEdge::EdgeType> at_event_edge
%type <librelogstd::synced_ptr<IRelogExpression>> at_event_signal

%type <librelogstd::synced_ptr<IRelogStatement>> statement_repeat
%type <librelogstd::synced_ptr<RelogRepeat>> repeat_head

%type <librelogstd::synced_ptr<IRelogStatement>> statement_generate
%type <librelogstd::synced_ptr<RelogGenerate>> generate_head
%type <librelogstd::synced_ptr<IRelogStatement>> generate_trailer

%type <librelogstd::synced_ptr<IRelogStatement>> statement_module_inst
%type <std::vector<librelogstd::synced_ptr<IRelogNode>>> module_inst_parameter_wagon_opt
%type <std::vector<librelogstd::synced_ptr<IRelogNode>>> module_inst_parameter_wagon
%type <std::vector<librelogstd::synced_ptr<IRelogNode>>> module_inst_parameter_list
%type <std::vector<librelogstd::synced_ptr<IRelogNode>>> module_inst_parameter_positional_list
%type <librelogstd::synced_ptr<IRelogNode>> module_inst_parameter_positional
%type <std::vector<librelogstd::synced_ptr<IRelogNode>>> module_inst_parameter_named_list
%type <librelogstd::synced_ptr<IRelogNode>> module_inst_parameter_named
%type <std::vector<librelogstd::synced_ptr<IRelogNode>>> module_inst_connection_list_opt
%type <std::vector<librelogstd::synced_ptr<IRelogNode>>> module_inst_connection_list
%type <std::vector<librelogstd::synced_ptr<IRelogNode>>> module_inst_connection_positional_list
%type <librelogstd::synced_ptr<IRelogNode>> module_inst_connection_positional
%type <std::vector<librelogstd::synced_ptr<IRelogNode>>> module_inst_connection_named_list
%type <librelogstd::synced_ptr<IRelogNode>> module_inst_connection_named

%type <librelogstd::synced_ptr<IRelogStatement>> statement_decl
%type <librelogstd::synced_ptr<IRelogStatement>> statement_assignment
%type <librelogstd::synced_ptr<IRelogStatement>> statement_delay_control
%type <std::optional<librelogstd::synced_ptr<IRelogStatement>>> statement_empty
%type <librelogstd::synced_ptr<IRelogStatement>> decl
%type <librelogstd::synced_ptr<IRelogStatement>> net_decl
%type <std::vector<librelogstd::synced_ptr<IRelogNode>>> net_decl_unit_list
%type <librelogstd::synced_ptr<IRelogNode>> net_decl_unit
%type <librelogstd::synced_ptr<IRelogStatement>> var_decl
%type <std::vector<librelogstd::synced_ptr<IRelogNode>>> var_decl_unit_list
%type <librelogstd::synced_ptr<IRelogNode>> var_decl_unit
%type <librelogstd::synced_ptr<IRelogExpression>> decl_name
//%type <librelogstd::synced_ptr<IRelogStatement>> named_decl
//%type <std::vector<librelogstd::synced_ptr<IRelogNode>>> named_decl_unit_list
//%type <librelogstd::synced_ptr<IRelogNode>> named_decl_unit
%type <librelogstd::synced_ptr<IRelogStatement>> assignment
%type <librelogstd::synced_ptr<IRelogStatement>> assignment_continous
%type <librelogstd::synced_ptr<IRelogStatement>> assignment_blocking
%type <librelogstd::synced_ptr<IRelogStatement>> assignment_nonblocking
%type <librelogstd::synced_ptr<IRelogExpression>> assignment_repeat_head

%type <librelogstd::synced_ptr<IRelogExpression>> lvalue_expr
%type <std::vector<librelogstd::synced_ptr<IRelogExpression>>> lvalue_expr_concat_list

%type <librelogstd::synced_ptr<IRelogExpression>> expr
%type <std::vector<librelogstd::synced_ptr<IRelogExpression>>> expr_concat_list

%type <RelogPartSelect::PartSelectType> part_select_type

%type <librelogstd::synced_ptr<IRelogExpression>> base
%type <librelogstd::synced_ptr<IRelogExpression>> delay_control
%type <librelogstd::synced_ptr<IRelogExpression>> number
%type <librelogstd::synced_ptr<RelogAmbiguousIdentifier>> ambiguous_name
%type <librelogstd::synced_ptr<RelogGenvarIdentifier>> genvar_name
%type <librelogstd::synced_ptr<RelogParameterIdentifier>> parameter_name
%type <librelogstd::synced_ptr<RelogEntityIdentifier>> entity_name

%type <librelogstd::synced_ptr<IRelogType>> port_type
%type <librelogstd::synced_ptr<IRelogType>> port_wire_shorthand_type
%type <librelogstd::synced_ptr<IRelogType>> port_wire_shorthand_type_base
%type <librelogstd::synced_ptr<IRelogType>> type
%type <librelogstd::synced_ptr<IRelogType>> net_type
%type <librelogstd::synced_ptr<IRelogType>> net_type_directional
%type <librelogstd::synced_ptr<IRelogType>> net_type_rangeable
%type <librelogstd::synced_ptr<IRelogType>> net_type_base
%type <librelogstd::synced_ptr<IRelogType>> var_type
%type <librelogstd::synced_ptr<IRelogType>> var_type_directional
%type <librelogstd::synced_ptr<IRelogType>> var_type_rangeable
%type <librelogstd::synced_ptr<IRelogType>> var_type_base
//%type <librelogstd::synced_ptr<IRelogType>> named_type
//%type <librelogstd::synced_ptr<IRelogType>> named_type_directional
%type <librelogstd::synced_ptr<IRelogType>> named_type_rangeable
%type <librelogstd::synced_ptr<IRelogType>> named_type_base

%type <RelogDirectionalType::Direction> direction

%start description_text

%%

description_text
	: top_level_statement_list
		{
			m_ast_root = $1;
			flow("description_text: top_level_statement_list");
		}
	| %empty
		{
			m_ast_root = make_node<RelogTopLevelStatementList, RelogTopLevelStatementList>(@$);
			flow("description_text: %%empty");
		}
	;

top_level_statement_list
	: top_level_statement
		{
			librelogstd::synced_ptr<RelogTopLevelStatementList> node = make_node<RelogTopLevelStatementList, RelogTopLevelStatementList>(@$);
			if($1.has_value())
				node->m_statements.push_back($1.value());
			$$ = node;
			flow("top_level_statement_list: (start)");
		}
	| top_level_statement_list top_level_statement
		{
			if($2.has_value())
			{
				librelogstd::synced_ptr<RelogTopLevelStatementList> node = make_node<RelogTopLevelStatementList, RelogTopLevelStatementList>(@$);
				node->m_statements = std::vector<librelogstd::synced_ptr<IRelogStatement>>{$1->m_statements};
				node->m_statements.push_back($2.value());
				$$ = node;
			}
			else
				$$ = $1;
			flow("top_level_statement_list: (continuation)");
		}
	;

top_level_statement
	: module_defn
		{
			$$ = $1;
			flow("top_level_statement: module_defn");
		}
	| module_decl
		{
			$$ = $1;
			flow("top_level_statement: module_decl");
		}
	| statement_decl
		{
			$$ = $1;
			flow("top_level_statement: statement_decl");
		}
	| statement_empty
		{
			$$ = std::nullopt;
			flow("top_level_statement: statement_empty");
		}
	| error ';'
		{
			$$ = std::nullopt;
			yyerrok;
		}
	| error '}'
		{
			$$ = std::nullopt;
			yyerrok;
		}
	;

module_decl
	: module_head module_parameter_decl_wagon_opt '(' module_connection_decl_list_opt ')' ';'
		{
			$$ = make_node<RelogModuleDeclaration, IRelogStatement>(
				@$,
				$1,
				$2,
				$4
			);
		}
	;

module_defn
	: module_head module_parameter_decl_wagon_opt '(' module_connection_decl_list_opt ')' '{' module_body '}'
		{
			$$ = make_node<RelogModuleDefinition, IRelogStatement>(
				@$,
				$1,
				$2,
				$4,
				$7
			);
		}
	;

module_head
	: module identifier
		{
			$$ = make_node<RelogNamedType, RelogNamedType>(@$, $2);
		}
	;

module_parameter_decl_wagon_opt
	: module_parameter_decl_wagon
		{
			$$ = $1;
		}
	| %empty
		{
			std::vector<librelogstd::synced_ptr<RelogModuleParameterDeclaration>> v;
			$$ = v;
		}
	;

module_parameter_decl_wagon
	: '#' '(' module_parameter_decl_list ')'
		{
			$$ = $3;
			flow("module_parameter_decl_wagon");
		}
	;

module_parameter_decl_list
	: module_parameter_decl
		{
			std::vector<librelogstd::synced_ptr<RelogModuleParameterDeclaration>> v;
			v.push_back($1);
			$$ = v;
			flow("module_parameter_decl_list: (start)");
		}
	| module_parameter_decl_list ',' module_parameter_decl
		{
			std::vector<librelogstd::synced_ptr<RelogModuleParameterDeclaration>> v{$1};
			v.push_back($3);
			$$ = v;
			flow("module_parameter_decl_list: (continuation)");
		}
	;

module_parameter_decl
	: parameter_name '=' expr
		{
			$$ = make_node<RelogModuleParameterDeclaration, RelogModuleParameterDeclaration>(
				@$,
				$1,
				$3
			);
			flow("module_parameter_decl");
		}
	;

module_connection_decl_list_opt
	: module_connection_decl_list
		{
			$$ = $1;
		}
	| %empty
		{
			std::vector<librelogstd::synced_ptr<RelogModuleConnectionDeclaration>> v;
			$$ = v;
		}
	;

module_connection_decl_list
	: module_connection_decl
		{
			std::vector<librelogstd::synced_ptr<RelogModuleConnectionDeclaration>> v;
			v.push_back($1);
			$$ = v;
			flow("module_connection_decl_list: (start)");
		}
	| module_connection_decl_list ',' module_connection_decl
		{
			std::vector<librelogstd::synced_ptr<RelogModuleConnectionDeclaration>> v{$1};
			v.push_back($3);
			$$ = v;
			flow("module_connection_decl_list: (continuation)");
		}
	;

module_connection_decl
	: port_type entity_name
		{
			$$ = make_node<RelogModuleConnectionDeclaration, RelogModuleConnectionDeclaration>(
				@$,
				$1,
				$2
			);
		}
	| port_type entity_name module_connection_assignment_type expr
		{
			$$ = make_node<RelogModuleConnectionDeclarationAssignment, RelogModuleConnectionDeclaration>(
				@$,
				$1,
				$2,
				$3,
				$4
			);
		}
	;

module_connection_assignment_type
	: "<-"
		{
			$$ = RelogModuleConnectionDeclarationAssignment::AssignmentType::CONTINOUS;
		}
	| '='
		{
			$$ = RelogModuleConnectionDeclarationAssignment::AssignmentType::BLOCKING;
		}
	| "<="
		{
			$$ = RelogModuleConnectionDeclarationAssignment::AssignmentType::NON_BLOCKING;
		}
	;

module_body
	: statement_list_opt
		{
			$$ = $1;
		}
	;

statement_list_opt
	: statement_list
		{
			$$ = $1;
			flow("statement_list_opt: statement_list");
		}
	| %empty
		{
			$$ = make_node<RelogStatementList, RelogStatementList>(@$);
			flow("statement_list_opt: %%empty");
		}
	;

statement_list
	: statement
		{
			librelogstd::synced_ptr<RelogStatementList> node = make_node<RelogStatementList, RelogStatementList>(@$);
			if($1.has_value())
				node->m_statements.push_back($1.value());
			$$ = node;
			flow("statement_list: (start)");
		}
	| statement_list statement
		{
			if($2.has_value())
			{
				librelogstd::synced_ptr<RelogStatementList> node = make_node<RelogStatementList, RelogStatementList>(@$);
				node->m_statements = std::vector<librelogstd::synced_ptr<IRelogStatement>>{$1->m_statements};
				node->m_statements.push_back($2.value());
				$$ = node;
			}
			else
				$$ = $1;
			flow("statement_list: (continuation)");
		}
	;

statement_loop_cond
	: statement
		{
			if($1.has_value())
			{
				if($1.value()->getType() == RelogNodeType::Type_RelogStatementList)
					$$ = as_node<RelogStatementList>($1.value());
				else
				{
					librelogstd::synced_ptr<RelogStatementList> node = make_node<RelogStatementList, RelogStatementList>(@$);
					node->m_statements.push_back($1.value());
					$$ = node;
				}
			}
			else
			{
				$$ = make_node<RelogStatementList, RelogStatementList>(@$);
			}
		}
	;

statement
	: statement_empty
		{
			$$ = $1;
			flow("statement: statement_empty");
		}
	| '{' statement_list_opt '}'
		{
			if($2->m_statements.empty())
			{
				$$ = std::nullopt;
				flow("statement: statement_list_opt (empty)");
			}
			else
			{
				$$ = $2;
				flow("statement: statement_list_opt (non-empty)");
			}
		}
	| statement_delay_control
		{
			$$ = $1;
			flow("statement: statement_delay_control");
		}
	| statement_decl
		{
			$$ = $1;
			flow("statement: statement_decl");
		}
	| statement_assignment
		{
			$$ = $1;
			flow("statement: statement_assignment");
		}
	| statement_if_cond
		{
			$$ = $1;
			flow("statement: statement_if_cond");
		}
	| statement_switch_cond
		{
			$$ = $1;
			flow("statement: statement_switch_cond");
		}
	| statement_while_loop
		{
			$$ = $1;
			flow("statement: statement_while_loop");
		}
	| statement_do_while_loop
		{
			$$ = $1;
			flow("statement: statement_do_while_loop");
		}
	| statement_for_loop
		{
			$$ = $1;
			flow("statement: statement_for_loop");
		}
	| statement_at_event
		{
			$$ = $1;
			flow("statement: statement_at_event");
		}
	| statement_at_every
		{
			$$ = $1;
			flow("statement: statement_at_every");
		}
	| statement_module_inst
		{
			$$ = $1;
			flow("statement: statement_module_inst");
		}
	| statement_repeat
		{
			$$ = $1;
			flow("statement: statement_repeat");
		}
	| statement_generate
		{
			$$ = $1;
			flow("statement: statement_generate");
		}
	| error ';'
		{
			$$ = std::nullopt;
			yyerrok;
		}
	| error '}'
		{
			$$ = std::nullopt;
			yyerrok;
		}
	;

statement_if_cond
	: if_head statement_loop_cond %prec IF_STMT
		{
			$1->m_if_body = $2;
			$1->m_else_body = make_node<RelogStatementList, RelogStatementList>(@$);
			$1->m_loc = @$;
			$$ = $1;
		}
	| if_head statement_loop_cond else statement_loop_cond
		{
			$1->m_if_body = $2;
			$1->m_else_body = $4;
			$1->m_loc = @$;
			$$ = $1;
		}
	;

if_head
	: if '(' expr ')'
		{
			$$ = make_node<RelogIfConditional, RelogIfConditional>(@$, $3);
		}
	;

statement_switch_cond
	: switch_head '{' switch_cond_case_list_opt '}'
		{
			$1->m_cases = $3;
			$1->m_loc = @$;
			$$ = $1;
		}
	;

switch_head
	: switch_type_keyword '(' expr ')'
		{
			$$ = make_node<RelogSwitchConditional, RelogSwitchConditional>(
				@$,
				$1,
				$3
			);
		}
	;

switch_type_keyword
	: switch
		{
			$$ = RelogSwitchConditional::SwitchType::SWITCH;
		}
	| zswitch
		{
			$$ = RelogSwitchConditional::SwitchType::ZSWITCH;
		}
	| xswitch
		{
			$$ = RelogSwitchConditional::SwitchType::XSWITCH;
		}
	;

switch_cond_case_list_opt
	: switch_cond_case_list
		{
			$$ = $1;
		}
	| %empty
		{
			std::vector<librelogstd::synced_ptr<RelogSwitchCase>> v;
			$$ = v;
		}
	;

switch_cond_case_list
	: switch_cond_case
		{
			std::vector<librelogstd::synced_ptr<RelogSwitchCase>> v;
			v.push_back($1);
			$$ = v;
		}
	| switch_cond_case_list switch_cond_case
		{
			std::vector<librelogstd::synced_ptr<RelogSwitchCase>> v{$1};
			v.push_back($2);
			$$ = v;
		}
	;

switch_cond_case
	: case_cond ':' statement_list_opt
		{
			$1->m_body = $3;
			$1->m_loc = @$;
			$$ = $1;
		}
	;

case_cond
	: case case_cond_expr_list
		{
			$$ = make_node<RelogSwitchCase, RelogSwitchCase>(@$, $2);
		}
	| default
		{
			$$ = make_node<RelogSwitchCase, RelogSwitchCase>(@$);
		}
	;

case_cond_expr_list
	: expr
		{
			std::vector<librelogstd::synced_ptr<IRelogExpression>> v;
			v.push_back($1);
			$$ = v;
		}
	| case_cond_expr_list ',' expr
		{
			std::vector<librelogstd::synced_ptr<IRelogExpression>> v{$1};
			v.push_back($3);
			$$ = v;
		}
	;

statement_while_loop
	: while_head statement_loop_cond
		{
			$1->m_body = $2;
			$1->m_loc = @$;
			$$ = $1;
		}
	;

statement_do_while_loop
	: do statement_loop_cond while_head ';'
		{
			$3->m_is_do_while = true;
			$3->m_body = $2;
			$3->m_loc = @$;
			$$ = $3;
		}
	;

while_head
	: while '(' expr ')'
		{
			$$ = make_node<RelogWhileLoop, RelogWhileLoop>(
				@$,
				$3
			);
		}
	;

statement_for_loop
	: for_head statement_loop_cond
		{
			$1->m_body = $2;
			$1->m_loc = @$;
			$$ = $1;
		}
	;

for_head
	: for '(' assignment_loop ';' expr ';' assignment_loop ')'
		{
			$$ = make_node<RelogForLoop, RelogForLoop>(
				@$,
				$3,
				$5,
				$7
			);
		}
	;

assignment_loop
	: lvalue_expr '=' expr
		{
			$$ = make_node<RelogLoopAssignment, RelogLoopAssignment>(
				@$,
				$1,
				$3
			);
		}
	;

/* There is no 'at_event_specifier_list_or_auto statement' construct here.
 * This is an intentional choice to avoid ambiguity:
 *
 * @p clk
 *     do_stuff;
 *
 * looks too much like
 *
 * @p_clk {
 *     do_stuff;
 * }
 *
 * while not being at all the same thing.
 */

statement_at_event
	: at_event_specifier_list_or_auto ';'
		{
			$$ = make_node<RelogAtEvent, IRelogStatement>(
				@$,
				$1
			);
		}
	;

statement_at_every
	: at_event_specifier_list_or_auto '{' statement_list_opt '}'
		{
			$$ = make_node<RelogAtEvery, IRelogStatement>(
				@$,
				$1,
				$3
			);
		}
	;

at_event_specifier_list_or_auto
	: at_event_specifier_list
		{
			$$ = $1;
		}
	| '@' '*'
		{
			std::vector<librelogstd::synced_ptr<IRelogAtEventSpecifier>> v;
			v.push_back(make_node<RelogAtEventSpecifierAuto, IRelogAtEventSpecifier>(@$));
			$$ = v;
		}
	;

at_event_specifier_list
	: at_event_specifier
		{
			std::vector<librelogstd::synced_ptr<IRelogAtEventSpecifier>> v;
			v.push_back($1);
			$$ = v;
		}
	| at_event_specifier_list ',' at_event_specifier
		{
			std::vector<librelogstd::synced_ptr<IRelogAtEventSpecifier>> v{$1};
			v.push_back($3);
			$$ = v;
		}
	;

at_event_specifier
	: '@' at_event_edge at_event_signal
		{
			$$ = make_node<RelogAtEventSpecifierSignalEdge, IRelogAtEventSpecifier>(@$, $2, $3);
		}
	| '@' at_event_signal
		{
			$$ = make_node<RelogAtEventSpecifierSignal, IRelogAtEventSpecifier>(@$, $2);
		}
	| '@' init
		{
			$$ = make_node<RelogAtEventSpecifierInit, IRelogAtEventSpecifier>(@$);
		}
	;

at_event_edge
	: p
		{
			$$ = RelogAtEventSpecifierSignalEdge::EdgeType::RISE;
		}
	| n
		{
			$$ = RelogAtEventSpecifierSignalEdge::EdgeType::FALL;
		}
	| e edge_descriptor
		{
			if($2 == "01")
			{
				$$ = RelogAtEventSpecifierSignalEdge::EdgeType::EDGE_01;
			}
			else if($2 == "10")
			{
				$$ = RelogAtEventSpecifierSignalEdge::EdgeType::EDGE_10;
			}
			else if($2 == "0x")
			{
				$$ = RelogAtEventSpecifierSignalEdge::EdgeType::EDGE_0x;
			}
			else if($2 == "1x")
			{
				$$ = RelogAtEventSpecifierSignalEdge::EdgeType::EDGE_1x;
			}
			else if($2 == "x1")
			{
				$$ = RelogAtEventSpecifierSignalEdge::EdgeType::EDGE_x1;
			}
			else if($2 == "x0")
			{
				$$ = RelogAtEventSpecifierSignalEdge::EdgeType::EDGE_x0;
			}
			else
			{
				$$ = RelogAtEventSpecifierSignalEdge::EdgeType::EDGE_UNK;
			}
		}
	;

at_event_signal
	: expr
		{
			$$ = $1;
		}
	;

statement_repeat
	: repeat_head statement_loop_cond
		{
			$1->m_body = $2;
			$1->m_loc = @$;
			$$ = $1;
		}
	;

repeat_head
	: repeat '(' expr ')'
		{
			$$ = make_node<RelogRepeat, RelogRepeat>(@$, $3);
		}
	;

statement_generate
	: generate_head generate_trailer
		{
			$1->m_body = $2;
			$1->m_loc = @$;
			$$ = $1;
		}
	;

generate_head
	: generate '(' genvar_name ')'
		{
			$$ = make_node<RelogGenerate, RelogGenerate>(@$, $3);
		}
	;

generate_trailer
	: statement_if_cond
		{
			$$ = $1;
		}
	| statement_for_loop
		{
			$$ = $1;
		}
	| statement_switch_cond
		{
			$$ = $1;
		}
	;

statement_module_inst
	: named_type_base module_inst_parameter_wagon_opt entity_name '{' module_inst_connection_list_opt '}' ';'
		{
			$$ = make_node<RelogModuleInstantiation, IRelogStatement>(
				@$,
				$1,
				$3,
				$2,
				$5
			);
		}
	| named_type_base module_inst_parameter_wagon_opt entity_name '(' module_inst_connection_list_opt ')' ';'
		{
			$$ = make_node<RelogModuleInstantiation, IRelogStatement>(
				@$,
				$1,
				$3,
				$2,
				$5
			);
		}
	;

module_inst_parameter_wagon_opt
	: module_inst_parameter_wagon
		{
			$$ = $1;
		}
	| %empty
		{
			std::vector<librelogstd::synced_ptr<IRelogNode>> v;
			$$ = v;
		}
	;

module_inst_parameter_wagon
	: '#' '(' module_inst_parameter_list ')'
		{
			$$ = $3;
		}
	;

module_inst_parameter_list
	: module_inst_parameter_named_list
		{
			$$ = $1;
		}
	| module_inst_parameter_positional_list
		{
			$$ = $1;
		}
	;

module_inst_parameter_positional_list
	: module_inst_parameter_positional
		{
			std::vector<librelogstd::synced_ptr<IRelogNode>> v;
			v.push_back($1);
			$$ = v;
		}
	| module_inst_parameter_positional_list ',' module_inst_parameter_positional
		{
			std::vector<librelogstd::synced_ptr<IRelogNode>> v{$1};
			v.push_back($3);
			$$ = v;
		}
	;

module_inst_parameter_positional
	: expr
		{
			$$ = $1;
		}
	;

module_inst_parameter_named_list
	: module_inst_parameter_named
		{
			std::vector<librelogstd::synced_ptr<IRelogNode>> v;
			v.push_back($1);
			$$ = v;
		}
	| module_inst_parameter_named_list ',' module_inst_parameter_named
		{
			std::vector<librelogstd::synced_ptr<IRelogNode>> v{$1};
			v.push_back($3);
			$$ = v;
		}
	;

module_inst_parameter_named
	: '.' parameter_name '(' expr ')'
		{
			$$ = make_node<RelogModuleParameterNamed>(
				@$,
				$2,
				$4
			);
		}
	;

module_inst_connection_list_opt
	: module_inst_connection_list
		{
			$$ = $1;
		}
	| %empty
		{
			std::vector<librelogstd::synced_ptr<IRelogNode>> v;
			$$ = v;
		}
	;

module_inst_connection_list
	: module_inst_connection_named_list
		{
			$$ = $1;
		}
	| module_inst_connection_positional_list
		{
			$$ = $1;
		}
	;

module_inst_connection_positional_list
	: module_inst_connection_positional
		{
			std::vector<librelogstd::synced_ptr<IRelogNode>> v;
			v.push_back($1);
			$$ = v;
		}
	| module_inst_connection_positional_list ',' module_inst_connection_positional
		{
			std::vector<librelogstd::synced_ptr<IRelogNode>> v{$1};
			v.push_back($3);
			$$ = v;
		}
	;

module_inst_connection_positional
	: lvalue_expr
		{
			$$ = $1;
		}
	;

module_inst_connection_named_list
	: module_inst_connection_named
		{
			std::vector<librelogstd::synced_ptr<IRelogNode>> v;
			v.push_back($1);
			$$ = v;
		}
	| module_inst_connection_named_list ',' module_inst_connection_named
		{
			std::vector<librelogstd::synced_ptr<IRelogNode>> v{$1};
			v.push_back($3);
			$$ = v;
		}
	;

module_inst_connection_named
	: '.' entity_name '(' lvalue_expr ')'
		{
			$$ = make_node<RelogModuleConnectionNamed>(
				@$,
				$2,
				$4
			);
		}
	;

statement_decl
	: decl ';'
		{
			$$ = $1;
		}
	;

statement_assignment
	: assignment ';'
		{
			$$ = $1;
		}
	;

/*
statement_assignment_transfer
	: assignment_transfer ';'
	;

statement_assignment_continous
	: assignment_continous ';'
	;

statement_assignment_blocking
	: assignment_blocking ';'
	;

statement_assignment_nonblocking
	: assignment_nonblocking ';'
	;
*/

statement_delay_control
	: delay_control statement_loop_cond
		{
			$$ = make_node<RelogDelayStatement, IRelogStatement>(
				@$,
				$1,
				$2
			);
		}
	;

statement_empty
	: ';'
		{
			$$ = std::nullopt;
		}
	;

decl
	: net_decl
		{
			$$ = $1;
		}
	| var_decl
		{
			$$ = $1;
		}
//	| named_decl
//		{
//			$$ = $1;
//		}
	;

net_decl
	: net_type_rangeable net_decl_unit_list
		{
			$$ = make_node<RelogDeclarationList, IRelogStatement>(
				@$,
				$1,
				$2
			);
		}
	;

net_decl_unit_list
	: net_decl_unit
		{
			std::vector<librelogstd::synced_ptr<IRelogNode>> v;
			v.push_back($1);
			$$ = v;
		}
	| net_decl_unit_list ',' net_decl_unit
		{
			std::vector<librelogstd::synced_ptr<IRelogNode>> v{$1};
			v.push_back($3);
			$$ = v;
		}
	;

net_decl_unit
	: decl_name
		{
			$$ = $1;
		}
	| decl_name "<-" expr
		{
			$$ = make_node<RelogDeclarationAssignment>(
				@$,
				RelogDeclarationAssignment::AssignmentType::CONTINOUS,
				$1,
				$3
			);
		}
	| decl_name "<-" expr delay_control
		{
			$$ = make_node<RelogDeclarationAssignment>(
				@$,
				RelogDeclarationAssignment::AssignmentType::CONTINOUS,
				$1,
				make_node<RelogModifiedValue, IRelogExpression>(
					@3 + @4,
					make_node<RelogValueModifierDelay, IRelogValueModifier>(
						@4,
						$4
					),
					$3
				)
			);
		}
	;

var_decl
	: var_type_rangeable var_decl_unit_list
		{
			$$ = make_node<RelogDeclarationList, IRelogStatement>(
				@$,
				$1,
				$2
			);
		}
	;

var_decl_unit_list
	: var_decl_unit
		{
			std::vector<librelogstd::synced_ptr<IRelogNode>> v;
			v.push_back($1);
			$$ = v;
		}
	| var_decl_unit_list ',' var_decl_unit
		{
			std::vector<librelogstd::synced_ptr<IRelogNode>> v{$1};
			v.push_back($3);
			$$ = v;
		}
	;

var_decl_unit
	: decl_name
		{
			$$ = $1;
		}
	| decl_name '=' expr
		{
			$$ = make_node<RelogDeclarationAssignment>(
				@$,
				RelogDeclarationAssignment::AssignmentType::BLOCKING,
				$1,
				$3
			);
		}
	| decl_name '=' expr delay_control
		{
			$$ = make_node<RelogDeclarationAssignment>(
				@$,
				RelogDeclarationAssignment::AssignmentType::BLOCKING,
				$1,
				make_node<RelogModifiedValue, IRelogExpression>(
					@3 + @4,
					make_node<RelogValueModifierDelay, IRelogValueModifier>(
						@4,
						$4
					),
					$3
				)
			);
		}
	;

decl_name
	: entity_name
		{
			$$ = $1;
		}
	| entity_name delay_control
		{
			$$ = make_node<RelogModifiedValue, IRelogExpression>(
				@$,
				make_node<RelogValueModifierDelay, IRelogValueModifier>(
					@2,
					$2
				),
				$1
			);
		}
	;

/*
named_decl
	: named_type_base named_decl_unit_list
		{
			$$ = make_node<RelogDeclarationList, IRelogStatement>(
				@$,
				$1,
				$2
			);
		}
	;

named_decl_unit_list
	: named_decl_unit
		{
			std::vector<librelogstd::synced_ptr<IRelogNode>> v;
			v.push_back($1);
			$$ = v;
		}
	| named_decl_unit_list ',' named_decl_unit
		{
			std::vector<librelogstd::synced_ptr<IRelogNode>> v{$1};
			v.push_back($3);
			$$ = v;
		}
	;

named_decl_unit
	: entity_name
		{
			$$ = $1;
		}
	| entity_name '=' expr
		{
			$$ = make_node<RelogDeclarationAssignment>(
				@$,
				RelogDeclarationAssignment::AssignmentType::BLOCKING,
				$1,
				$3
			);
		}
	;
*/

assignment
	: assignment_continous
		{
			$$ = $1;
		}
	| assignment_blocking
		{
			$$ = $1;
		}
	| assignment_nonblocking
		{
			$$ = $1;
		}
	;

/*
assignment_transfer
	: assignment_blocking
		{
			$$ = $1;
		}
	| assignment_nonblocking
		{
			$$ = $1;
		}
	;
*/

assignment_continous
	: lvalue_expr "<-" expr
		{
			$$ = make_node<RelogAssignment, IRelogStatement>(
				@$,
				RelogAssignment::AssignmentType::CONTINOUS,
				$1,
				$3
			);
		}
	| lvalue_expr "<-" expr delay_control
		{
			$$ = make_node<RelogAssignment, IRelogStatement>(
				@$,
				RelogAssignment::AssignmentType::CONTINOUS,
				$1,
				make_node<RelogModifiedValue, IRelogExpression>(
					@3 + @4,
					make_node<RelogValueModifierDelay, IRelogValueModifier>(
						@4,
						$4
					),
					$3
				)
			);
		}
	;

assignment_blocking
	: lvalue_expr '=' expr
		{
			$$ = make_node<RelogAssignment, IRelogStatement>(
				@$,
				RelogAssignment::AssignmentType::BLOCKING,
				$1,
				$3
			);
		}
	| lvalue_expr '=' expr delay_control
		{
			$$ = make_node<RelogAssignment, IRelogStatement>(
				@$,
				RelogAssignment::AssignmentType::BLOCKING,
				$1,
				make_node<RelogModifiedValue, IRelogExpression>(
					@3 + @4,
					make_node<RelogValueModifierDelay, IRelogValueModifier>(
						@4,
						$4
					),
					$3
				)
			);
		}
	;

assignment_nonblocking
	: lvalue_expr "<=" expr
		{
			$$ = make_node<RelogAssignment, IRelogStatement>(
				@$,
				RelogAssignment::AssignmentType::NON_BLOCKING,
				$1,
				$3
			);
		}
	| lvalue_expr "<=" expr delay_control
		{
			$$ = make_node<RelogAssignment, IRelogStatement>(
				@$,
				RelogAssignment::AssignmentType::NON_BLOCKING,
				$1,
				make_node<RelogModifiedValue, IRelogExpression>(
					@3 + @4,
					make_node<RelogValueModifierDelay, IRelogValueModifier>(
						@4,
						$4
					),
					$3
				)
			);
		}
	| lvalue_expr "<=" expr at_event_specifier_list_or_auto
		{
			$$ = make_node<RelogAssignment, IRelogStatement>(
				@$,
				RelogAssignment::AssignmentType::NON_BLOCKING,
				$1,
				make_node<RelogModifiedValue, IRelogExpression>(
					@3 + @4,
					make_node<RelogValueModifierAtEventSpecifierList, IRelogValueModifier>(
						@4,
						$4
					),
					$3
				)
			);
		}
	| lvalue_expr "<=" expr assignment_repeat_head at_event_specifier_list_or_auto
		{
			$$ = make_node<RelogAssignment, IRelogStatement>(
				@$,
				RelogAssignment::AssignmentType::NON_BLOCKING,
				$1,
				make_node<RelogModifiedValue, IRelogExpression>(
					@3 + @4 + @5,
					make_node<RelogValueModifierRepeated, IRelogValueModifier>(
						@4 + @5,
						$4,
						make_node<RelogValueModifierAtEventSpecifierList, IRelogValueModifier>(
							@5,
							$5
						)
					),
					$3
				)
			);
		}
	;

assignment_repeat_head
	: repeat '(' expr ')'
		{
			$$ = $3;
		}
	;

lvalue_expr
	: ambiguous_name
		{
			$$ = $1;
		}
	| lvalue_expr '[' expr ']'
		{
			$$ = make_node<RelogBitSelect, IRelogExpression>(
				@$,
				$1,
				$3
			);
		}
	| lvalue_expr '[' expr part_select_type ':' expr ']'
		{
			$$ = make_node<RelogPartSelect, IRelogExpression>(
				@$,
				$1,
				$4,
				$3,
				$6
			);
		}
	| '{' lvalue_expr_concat_list '}'
		{
			$$ = make_node<RelogConcatenation, IRelogExpression>(
				@$,
				$2
			);
		}
	;

lvalue_expr_concat_list
	: lvalue_expr
		{
			std::vector<librelogstd::synced_ptr<IRelogExpression>> v;
			v.push_back($1);
			$$ = v;
		}
	| lvalue_expr_concat_list ',' lvalue_expr
		{
			std::vector<librelogstd::synced_ptr<IRelogExpression>> v{$1};
			v.push_back($3);
			$$ = v;
		}
	;

expr
	: base
		{
			$$ = $1;
			flow("expr: base");
		}
	| expr '[' expr ']'
		{
			$$ = make_node<RelogBitSelect, IRelogExpression>(
				@$,
				$1,
				$3
			);
		}
	| expr '[' expr part_select_type ':' expr ']'
		{
			$$ = make_node<RelogPartSelect, IRelogExpression>(
				@$,
				$1,
				$4,
				$3,
				$6
			);
		}
	| '{' expr_concat_list '}'
		{
			$$ = make_node<RelogConcatenation, IRelogExpression>(
				@$,
				$2
			);
		}
	| '{' expr '{' expr_concat_list '}' '}'
		{
			$$ = make_node<RelogReplication, IRelogExpression>(
				@$,
				$2,
				$4
			);
		}
	| '(' expr ')'
		{
			$$ = $2;
		}
	| '+' expr %prec UNARYPLUS
		{
			$$ = make_node<RelogUnaryOperator, IRelogExpression>(
				@$,
				RelogUnaryOperator::OperatorType::PLUS,
				$2
			);
		}
	| '-' expr %prec UNARYMINUS
		{
			$$ = make_node<RelogUnaryOperator, IRelogExpression>(
				@$,
				RelogUnaryOperator::OperatorType::MINUS,
				$2
			);
		}
	| '!' expr
		{
			$$ = make_node<RelogUnaryOperator, IRelogExpression>(
				@$,
				RelogUnaryOperator::OperatorType::LOGICAL_NEGATION,
				$2
			);
		}
	| '~' expr
		{
			$$ = make_node<RelogUnaryOperator, IRelogExpression>(
				@$,
				RelogUnaryOperator::OperatorType::BITWISE_NEGATION,
				$2
			);
		}
	| '&' expr %prec UNARYAMP
		{
			$$ = make_node<RelogUnaryOperator, IRelogExpression>(
				@$,
				RelogUnaryOperator::OperatorType::REDUCTION_AND,
				$2
			);
		}
	| "~&" expr
		{
			$$ = make_node<RelogUnaryOperator, IRelogExpression>(
				@$,
				RelogUnaryOperator::OperatorType::REDUCTION_NAND,
				$2
			);
		}
	| '|' expr %prec UNARYPIPE
		{
			$$ = make_node<RelogUnaryOperator, IRelogExpression>(
				@$,
				RelogUnaryOperator::OperatorType::REDUCTION_OR,
				$2
			);
		}
	| "~|" expr
		{
			$$ = make_node<RelogUnaryOperator, IRelogExpression>(
				@$,
				RelogUnaryOperator::OperatorType::REDUCTION_NOR,
				$2
			);
		}
	| '^' expr %prec UNARYCARET
		{
			$$ = make_node<RelogUnaryOperator, IRelogExpression>(
				@$,
				RelogUnaryOperator::OperatorType::REDUCTION_XOR,
				$2
			);
		}
	| "~^" expr %prec UNARYTILDCARET
		{
			$$ = make_node<RelogUnaryOperator, IRelogExpression>(
				@$,
				RelogUnaryOperator::OperatorType::REDUCTION_XNOR,
				$2
			);
		}
	| "^~" expr %prec UNARYCARETTILD
		{
			$$ = make_node<RelogUnaryOperator, IRelogExpression>(
				@$,
				RelogUnaryOperator::OperatorType::REDUCTION_XNOR,
				$2
			);
		}
	| expr '+' expr
		{
			$$ = make_node<RelogBinaryOperator, IRelogExpression>(
				@$,
				RelogBinaryOperator::OperatorType::PLUS,
				$1,
				$3
			);
		}
	| expr '-' expr
		{
			$$ = make_node<RelogBinaryOperator, IRelogExpression>(
				@$,
				RelogBinaryOperator::OperatorType::MINUS,
				$1,
				$3
			);
		}
	| expr '*' expr
		{
			$$ = make_node<RelogBinaryOperator, IRelogExpression>(
				@$,
				RelogBinaryOperator::OperatorType::MULTIPLY,
				$1,
				$3
			);
		}
	| expr '/' expr
		{
			$$ = make_node<RelogBinaryOperator, IRelogExpression>(
				@$,
				RelogBinaryOperator::OperatorType::DIVIDE,
				$1,
				$3
			);
		}
	| expr '%' expr
		{
			$$ = make_node<RelogBinaryOperator, IRelogExpression>(
				@$,
				RelogBinaryOperator::OperatorType::MODULUS,
				$1,
				$3
			);
		}
	| expr "==" expr
		{
			$$ = make_node<RelogBinaryOperator, IRelogExpression>(
				@$,
				RelogBinaryOperator::OperatorType::EQUALS,
				$1,
				$3
			);
		}
	| expr "!=" expr
		{
			$$ = make_node<RelogBinaryOperator, IRelogExpression>(
				@$,
				RelogBinaryOperator::OperatorType::NOT_EQUALS,
				$1,
				$3
			);
		}
	| expr "===" expr
		{
			$$ = make_node<RelogBinaryOperator, IRelogExpression>(
				@$,
				RelogBinaryOperator::OperatorType::EQUALS,
				$1,
				$3
			);
		}
	| expr "!==" expr
		{
			$$ = make_node<RelogBinaryOperator, IRelogExpression>(
				@$,
				RelogBinaryOperator::OperatorType::NOT_EQUALS,
				$1,
				$3
			);
		}
	| expr "&&" expr
		{
			$$ = make_node<RelogBinaryOperator, IRelogExpression>(
				@$,
				RelogBinaryOperator::OperatorType::LOGICAL_AND,
				$1,
				$3
			);
		}
	| expr "||" expr
		{
			$$ = make_node<RelogBinaryOperator, IRelogExpression>(
				@$,
				RelogBinaryOperator::OperatorType::LOGICAL_OR,
				$1,
				$3
			);
		}
	| expr '<' expr
		{
			$$ = make_node<RelogBinaryOperator, IRelogExpression>(
				@$,
				RelogBinaryOperator::OperatorType::LESS_THAN,
				$1,
				$3
			);
		}
	| expr "=<" expr
		{
			$$ = make_node<RelogBinaryOperator, IRelogExpression>(
				@$,
				RelogBinaryOperator::OperatorType::LESS_THAN_OR_EQ,
				$1,
				$3
			);
		}
	| expr '>' expr
		{
			$$ = make_node<RelogBinaryOperator, IRelogExpression>(
				@$,
				RelogBinaryOperator::OperatorType::GREATER_THAN,
				$1,
				$3
			);
		}
	| expr ">=" expr
		{
			$$ = make_node<RelogBinaryOperator, IRelogExpression>(
				@$,
				RelogBinaryOperator::OperatorType::GREATER_THAN_OR_EQ,
				$1,
				$3
			);
		}
	| expr '&' expr
		{
			$$ = make_node<RelogBinaryOperator, IRelogExpression>(
				@$,
				RelogBinaryOperator::OperatorType::BITWISE_AND,
				$1,
				$3
			);
		}
	| expr '|' expr
		{
			$$ = make_node<RelogBinaryOperator, IRelogExpression>(
				@$,
				RelogBinaryOperator::OperatorType::BITWISE_OR,
				$1,
				$3
			);
		}
	| expr '^' expr
		{
			$$ = make_node<RelogBinaryOperator, IRelogExpression>(
				@$,
				RelogBinaryOperator::OperatorType::BITWISE_XOR,
				$1,
				$3
			);
		}
	| expr "^~" expr
		{
			$$ = make_node<RelogBinaryOperator, IRelogExpression>(
				@$,
				RelogBinaryOperator::OperatorType::BITWISE_XNOR,
				$1,
				$3
			);
		}
	| expr "~^" expr
		{
			$$ = make_node<RelogBinaryOperator, IRelogExpression>(
				@$,
				RelogBinaryOperator::OperatorType::BITWISE_XNOR,
				$1,
				$3
			);
		}
	| expr ">>" expr
		{
			$$ = make_node<RelogBinaryOperator, IRelogExpression>(
				@$,
				RelogBinaryOperator::OperatorType::LOGICAL_SHIFT_RIGHT,
				$1,
				$3
			);
		}
	| expr "<<" expr
		{
			$$ = make_node<RelogBinaryOperator, IRelogExpression>(
				@$,
				RelogBinaryOperator::OperatorType::LOGICAL_SHIFT_LEFT,
				$1,
				$3
			);
		}
	| expr ">>>" expr
		{
			$$ = make_node<RelogBinaryOperator, IRelogExpression>(
				@$,
				RelogBinaryOperator::OperatorType::ARITHMETIC_SHIFT_RIGHT,
				$1,
				$3
			);
		}
	| expr "<<<" expr
		{
			$$ = make_node<RelogBinaryOperator, IRelogExpression>(
				@$,
				RelogBinaryOperator::OperatorType::ARITHMETIC_SHIFT_LEFT,
				$1,
				$3
			);
		}
	| expr '?' expr ':' expr %prec TERNARYCOND
		{
			$$ = make_node<RelogTernaryConditional, IRelogExpression>(
				@$,
				$1,
				$3,
				$5
			);
			flow("expr: (ternary)");
		}
	;

expr_concat_list
	: expr
		{
			std::vector<librelogstd::synced_ptr<IRelogExpression>> v;
			v.push_back($1);
			$$ = v;
		}
	| expr_concat_list ',' expr
		{
			std::vector<librelogstd::synced_ptr<IRelogExpression>> v{$1};
			v.push_back($3);
			$$ = v;
		}
	;

part_select_type
	: '+'
		{
			$$ = RelogPartSelect::PartSelectType::BASE_ASCENDING;
		}
	| '-'
		{
			$$ = RelogPartSelect::PartSelectType::BASE_DESCENDING;
		}
	| %empty
		{
			$$ = RelogPartSelect::PartSelectType::CONSTANT;
		}
	;

base
	: ambiguous_name
		{
			$$ = $1;
		}
	| number
		{
			$$ = $1;
		}
	| string
		{
			$$ = make_node<RelogString, IRelogExpression>(@$, $1);
		}
	;

delay_control
	: '#' number
		{
			$$ = $2;
		}
	| '#' identifier
		{
			$$ = make_node<RelogEntityIdentifier, IRelogExpression>(@$, $2);
		}
	| '#' '(' expr ')'
		{
			$$ = $3;
		}
	;

number
	: unsigned_number
		{
			std::string s{$1};
			std::erase(s, '_');
			$$ = make_node<RelogNumberUnsigned, IRelogExpression>(@$, std::stoul(s));
		}
	| based_number
		{
			std::string s{$1};

			std::erase(s, '_');

			std::erase(s, ' ');
			std::erase(s, '\t');

			std::size_t base_separator_pos = s.find('\'');

			std::string bit_count = s.substr(0, base_separator_pos);
			char base = s[base_separator_pos+1];
			std::string number = s.substr(base_separator_pos+2, s.length()-base_separator_pos-2);

			$$ = make_node<RelogNumberBased, IRelogExpression>(@$, stoul(bit_count), base, number);
		}
	| real_number
		{
			std::string s{$1};
			std::erase(s, '_');
			$$ = make_node<RelogNumberReal, IRelogExpression>(@$, std::stod(s));
		}
	;

ambiguous_name
	: identifier
		{
			$$ = make_node<RelogAmbiguousIdentifier, RelogAmbiguousIdentifier>(@$, $1);
			flow("ambiguous_name: %s", $1.c_str());
		}
	;

genvar_name
	: identifier
		{
			$$ = make_node<RelogGenvarIdentifier, RelogGenvarIdentifier>(@$, $1);
			flow("genvar_name: %s", $1.c_str());
		}
	;

parameter_name
	: identifier
		{
			$$ = make_node<RelogParameterIdentifier, RelogParameterIdentifier>(@$, $1);
			flow("parameter_name: %s", $1.c_str());
		}
	;

entity_name
	: identifier
		{
			$$ = make_node<RelogEntityIdentifier, RelogEntityIdentifier>(@$, $1);
			flow("entity_name: %s", $1.c_str());
		}
	;

port_type
	: type
		{
			$$ = $1;
		}
	| port_wire_shorthand_type
		{
			$$ = $1;
		}
	;

port_wire_shorthand_type
	: direction port_wire_shorthand_type_base
		{
			$$ = make_node<RelogDirectionalType, IRelogType>(
				@$,
				$1,
				$2
			);
		}
	;

port_wire_shorthand_type_base
	: %empty
		{
			$$ = make_node<RelogNetType, IRelogType>(@$, RelogNetType::NetType::WIRE);
		}
	| port_wire_shorthand_type_base '[' expr ':' expr ']'
		{
			$$ = make_node<RelogRangedType, IRelogType>(
				@$,
				$3,
				$5,
				$1
			);
		}
	;

type
	: net_type
		{
			$$ = $1;
		}
	| var_type
		{
			$$ = $1;
		}
	| named_type_rangeable
		{
			$$ = $1;
		}
	;

net_type
	: net_type_rangeable
		{
			$$ = $1;
		}
	| net_type_directional
		{
			$$ = $1;
		}
	;

net_type_directional
	: direction net_type_rangeable
		{
			$$ = make_node<RelogDirectionalType, IRelogType>(
				@$,
				$1,
				$2
			);
		}
	;

net_type_rangeable
	: net_type_base
		{
			$$ = $1;
		}
	| net_type_rangeable '[' expr ':' expr ']'
		{
			$$ = make_node<RelogRangedType, IRelogType>(
				@$,
				$3,
				$5,
				$1
			);
		}
	;

net_type_base
	: net
		{
			$$ = make_node<RelogNetType, IRelogType>(@$, $1);
		}
	;

var_type
	: var_type_rangeable
		{
			$$ = $1;
		}
	| var_type_directional
		{
			$$ = $1;
		}
	;

var_type_directional
	: direction var_type_rangeable
		{
			$$ = make_node<RelogDirectionalType, IRelogType>(
				@$,
				$1,
				$2
			);
		}
	;

var_type_rangeable
	: var_type_base
		{
			$$ = $1;
		}
	| var_type_rangeable '[' expr ':' expr ']'
		{
			$$ = make_node<RelogRangedType, IRelogType>(
				@$,
				$3,
				$5,
				$1
			);
		}
	;

var_type_base
	: reg
		{
			$$ = make_node<RelogVariableType, IRelogType>(@$, $1);
		}
	;

/*
named_type
	: named_type_rangeable
		{
			$$ = $1;
		}
	| named_type_directional
		{
			$$ = $1;
		}
	;

named_type_directional
	: direction named_type_rangeable
		{
			$$ = make_node<RelogDirectionalType, IRelogType>(
				@$,
				$1,
				$2
			);
		}
	;
*/

named_type_rangeable
	: named_type_base
		{
			$$ = $1;
		}
	| named_type_rangeable '[' expr ':' expr ']'
		{
			$$ = make_node<RelogRangedType, IRelogType>(
				@$,
				$3,
				$5,
				$1
			);
		}
	;

named_type_base
	: identifier
		{
			$$ = make_node<RelogNamedType, IRelogType>(@$, $1);
		}
	;

direction
	: in
		{
			$$ = RelogDirectionalType::Direction::IN;
			flow("direction: in");
		}
	| out
		{
			$$ = RelogDirectionalType::Direction::OUT;
			flow("direction: out");
		}
	| io
		{
			$$ = RelogDirectionalType::Direction::IO;
			flow("direction: io");
		}
	;

%%

void Parser_BisonParser::error(const location_type& loc, const std::string& msg)
{
	m_self.ParserError(loc, msg);
}

#pragma clang diagnostic pop
#pragma GCC diagnostic pop
