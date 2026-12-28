#include "parser.hpp"

#include <rlc/exit_codes.h>

#include <librelog/ast.hpp>
#include <librelog/ast_link_visitor.hpp>
#include <librelog/ast_name_resolution_visitor.hpp>
#include <librelog/ast_scope_identification_visitor.hpp>
#include <librelog/ast_scope_propagation_visitor.hpp>
#include <librelog/scope_table_link_visitor.hpp>

#include "parser.cl.h"

namespace relog::pipeline::parse
{

using librelog::LocationReference;

// TODO(Gleb Salmanov): Look into mintypmax, gates, primitives, etc.

// clang-format off
Parser::Parser(
	Pipeline& pipeline,
	relog::pipeline::lex::Lexer& lexer
) :
	Parser_BisonParser(
		*this,
		lexer,
		getLogger(),
		m_ast_r
	),
	m_pl(pipeline)
// clang-format on
{
}

void
Parser::parseCheckErr()
{
	int ret = parse();

	m_pl.checkErrorState();

	if(ret != 0)
	{
		// clang-format off
		m_pl.m_dq.emplace(
			m_domain,
			relog::service::logging::ICE,
			std::format("unknown parser error {}", ret),
			RELOG_EXIT_ERR_PARSE_UNK
		);
		// clang-format on
	}
}

void
Parser::link()
{
	using librelog::ast::RelogLinkNodeVisitor;

	debug("linking AST");

	{
		RelogLinkNodeVisitor link_visitor{};
		m_ast_r->admit(link_visitor);
	}

	using librelog::ast::RelogScopeIdentificationNodeVisitor;

	debug("identifying scopes");

	{
		RelogScopeIdentificationNodeVisitor scope_id_visitor{};
		m_ast_r->admit(scope_id_visitor);
	}

	using librelog::ast::RelogScopePropagationNodeVisitor;

	debug("propagating scopes");

	{
		RelogScopePropagationNodeVisitor scope_prop_visitor{};
		m_ast_r->admit(scope_prop_visitor);
	}

	flow("extracting scope root");

	using librelog::scope::RelogScope;

	librelogstd::synced_ptr<RelogScope> scope_r = m_ast_r->getScope();

	debug("linking symbol tables");

	using librelog::scope::RelogTableLinkScopeVisitor;

	{
		RelogTableLinkScopeVisitor symbol_table_link_visitor{};
		scope_r->admit(symbol_table_link_visitor);
	}

	debug("populating symbol tables");

	using librelog::ast::RelogNameResolutionNodeVisitor;
	using NameResolutionNodeVisitorError = RelogNameResolutionNodeVisitor::NameResolutionNodeVisitorError;

	using librelog::DetailedError;

	using relog::service::logging::LogLevel;

	{
		// clang-format off
		RelogNameResolutionNodeVisitor symbol_declaration_visitor{
			[this](const IRelogNode& node, DetailedError<NameResolutionNodeVisitorError> err)
			{
				switch(err.type)
				{
					case NameResolutionNodeVisitorError::IDENTIFIER_REDECLARATION:
						m_pl.m_dq.emplace(
							node.m_loc,
							m_domain,
							LogLevel::ERROR,
							"identifier redeclared: " + err.detail,
							RELOG_EXIT_ERR_PARSE_UNK
						);
						break;
					case NameResolutionNodeVisitorError::IDENTIFIER_NOT_FOUND:
					case NameResolutionNodeVisitorError::MODULE_REDEFINITION:
						m_pl.m_dq.emplace(
							node.m_loc,
							m_domain,
							LogLevel::ERROR,
							err.detail,
							RELOG_EXIT_ERR_PARSE_UNK
						);
						break;
					default:
						m_pl.m_dq.emplace(
							node.m_loc,
							m_domain,
							LogLevel::ICE,
							"unknown error: " + err.detail,
							RELOG_EXIT_ERR_PARSE_UNK
						);
						break;
				}
			}
		};
		// clang-format on
		m_ast_r->admit(symbol_declaration_visitor);
	}
}

librelogstd::synced_ptr<librelog::ast::IRelogNode>&
Parser::getAstRoot()
{
	return m_ast_r;
}

void
Parser::ParserError(const LocationReference& loc, const std::string& message)
{
	// clang-format off
	m_pl.m_dq.emplace(
		loc,
		m_domain,
		relog::service::logging::LogLevel::ERROR,
		message
	);
	// clang-format on
}

} // namespace relog::pipeline::parse
