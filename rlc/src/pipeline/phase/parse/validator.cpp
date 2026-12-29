#include "validator.hpp"

#include <librelog/ast_link_visitor.hpp>
#include <librelog/ast_name_resolution_visitor.hpp>
#include <librelog/ast_scope_identification_visitor.hpp>
#include <librelog/ast_scope_propagation_visitor.hpp>
#include <librelog/scope_table_link_visitor.hpp>

#include <rlc/exit_codes.h>

#include "validator.cl.h"

namespace relog::pipeline::parse
{

USING_LIBRELOG_AST_AST;

// clang-format off
Validator::Validator(
	Pipeline& pipeline,
	librelogstd::synced_ptr<librelog::ast::IRelogNode> ast
) :
	m_pl(pipeline),
	m_ast(std::move(ast))
// clang-format on
{
}

void
Validator::linkAst()
{
	using librelog::ast::RelogLinkNodeVisitor;

	debug("linking AST");

	RelogLinkNodeVisitor link_visitor{};
	m_ast->admit(link_visitor);
}

void
Validator::identifyScopes()
{
	using librelog::ast::RelogScopeIdentificationNodeVisitor;

	debug("identifying scopes");

	RelogScopeIdentificationNodeVisitor scope_id_visitor{};
	m_ast->admit(scope_id_visitor);
}

void
Validator::propagateScopes()
{
	using librelog::ast::RelogScopePropagationNodeVisitor;

	debug("propagating scopes");

	RelogScopePropagationNodeVisitor scope_prop_visitor{};
	m_ast->admit(scope_prop_visitor);
}

void
Validator::extractScopeRoot()
{
	flow("extracting scope root");

	using librelog::scope::RelogScope;

	m_scope = m_ast->getScope();
}

void
Validator::linkSymbolTables()
{
	debug("linking symbol tables");

	using librelog::scope::RelogTableLinkScopeVisitor;

	RelogTableLinkScopeVisitor symbol_table_link_visitor{};
	m_scope->admit(symbol_table_link_visitor);
}

void
Validator::populateSymbolTables()
{
	debug("populating symbol tables");

	using librelog::ast::RelogNameResolutionNodeVisitor;
	using NameResolutionNodeVisitorError = RelogNameResolutionNodeVisitor::NameResolutionNodeVisitorError;

	using librelog::DetailedError;

	using relog::service::logging::LogLevel;

	// clang-format off
	RelogNameResolutionNodeVisitor name_resolution_visitor{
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
				case NameResolutionNodeVisitorError::NAMED_PARAMETER_NOT_FOUND:
				case NameResolutionNodeVisitorError::NAMED_CONNECTION_NOT_FOUND:
				case NameResolutionNodeVisitorError::PARAMETER_MISMATCH:
				case NameResolutionNodeVisitorError::CONNECTION_MISMATCH:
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
	m_ast->admit(name_resolution_visitor);
}

void
Validator::link()
{
	linkAst();
	identifyScopes();
	propagateScopes();
	extractScopeRoot();
	linkSymbolTables();
}

void
Validator::validate()
{
	populateSymbolTables();
}

} // namespace relog::pipeline::parse
