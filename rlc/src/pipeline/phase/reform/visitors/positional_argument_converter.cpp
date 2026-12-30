#include "positional_argument_converter.hpp"

#include <librelog/symbol/symbol.hpp>

// clang-format off
#define RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_HEADER(TYPE) \
void \
PositionalArgumentConverter::visit(TYPE& node)

#define RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(TYPE) \
void \
PositionalArgumentConverter::visit(TYPE& node) \
{ \
	node.admitToChildren(*this); \
}
// clang-format on

namespace relog::pipeline::reform::visitor
{

USING_LIBRELOG_AST_AST;
USING_LIBRELOG_AST_UTILS;
USING_LIBRELOG_SYMBOL_SYMBOLS;
USING_LIBRELOG_SYMBOL_UTILS;

// clang-format off
PositionalArgumentConverter::PositionalArgumentConverter(
	Pipeline& pl,
	Reformer& rf
) :
	m_pl(pl),
	m_rf(rf)
// clang-format on
{
}

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogModuleDeclaration);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogModuleDefinition);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogModuleParameterDeclaration);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogModuleConnectionDeclaration);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogModuleConnectionDeclarationAssignment);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogStatementList);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogTopLevelStatementList);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogIfConditional);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogSwitchConditional);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogSwitchCase);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogWhileLoop);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogForLoop);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogAtEvent);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogAtEvery);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogAtEventSpecifierSignal);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogAtEventSpecifierSignalEdge);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogAtEventSpecifierInit);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogAtEventSpecifierAuto);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogRepeat);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogGenerate);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_HEADER(RelogModuleInstantiation)
{
	librelogstd::synced_ptr<RelogNamedType> type_node
		= as_node<RelogNamedType>(node.m_module_identifier);

	librelogstd::synced_ptr<RelogModule> symbol
		= as_symbol<RelogModule>(type_node->m_symbol);

	librelogstd::synced_ptr<IRelogNode> expr;

	if(node.m_parameters.size() > symbol->m_parameters.size())
	{
		// clang-format off
		m_pl.m_dq.emplace(
			node.m_loc,
			m_rf.getDomain(),
			relog::service::logging::LogLevel::ERROR,
			"instantiation parameter count exceeds declaration parameter count"
		);
		// clang-format on
		return;
	}

	if(node.m_connections.size() > symbol->m_connections.size())
	{
		// clang-format off
		m_pl.m_dq.emplace(
			node.m_loc,
			m_rf.getDomain(),
			relog::service::logging::LogLevel::ERROR,
			"instantiation connection count exceeds declaration connection count"
		);
		// clang-format on
		return;
	}

	bool positional_allowed;

	positional_allowed = true;

	for(std::size_t i = 0; i < node.m_parameters.size(); ++i)
	{
		if(node.m_parameters[i]->getType() == RelogNodeType::Type_RelogModuleParameterNamed)
			positional_allowed = false;
		else
		{
			if(!positional_allowed)
			{
				// clang-format off
				m_pl.m_dq.emplace(
					node.m_parameters[i]->m_loc,
					m_rf.getDomain(),
					relog::service::logging::LogLevel::ERROR,
					"positional parameters must precede named parameters"
				);
				// clang-format on
				return;
			}

			std::string& identifier = symbol->m_parameters[i]->m_name;

			// clang-format off
			expr = replace_node<RelogModuleParameterNamed>(
				node.m_parameters[i],
				make_node<RelogParameterIdentifier, RelogParameterIdentifier>(
					node.m_parameters[i]->m_loc,
					identifier
				),
				nullptr
			);
			// clang-format on

			as_node<RelogModuleParameterNamed>(node.m_parameters[i])->m_expr = to_node<IRelogExpression>(expr);
		}
	}

	positional_allowed = true;

	for(std::size_t i = 0; i < node.m_connections.size(); ++i)
	{
		if(node.m_connections[i]->getType() == RelogNodeType::Type_RelogModuleConnectionNamed)
			positional_allowed = false;
		else
		{
			if(!positional_allowed)
			{
				// clang-format off
				m_pl.m_dq.emplace(
					node.m_parameters[i]->m_loc,
					m_rf.getDomain(),
					relog::service::logging::LogLevel::ERROR,
					"positional connections must precede named connections"
				);
				// clang-format on
				return;
			}

			std::string& identifier = symbol->m_connections[i]->m_name;

			// clang-format off
			expr = replace_node<RelogModuleConnectionNamed>(
				node.m_connections[i],
				make_node<RelogEntityIdentifier, RelogEntityIdentifier>(
					node.m_connections[i]->m_loc,
					identifier
				),
				nullptr
			);
			// clang-format on

			as_node<RelogModuleConnectionNamed>(node.m_connections[i])->m_expr = to_node<IRelogExpression>(expr);
		}
	}
}

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogModuleParameterNamed);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogModuleConnectionNamed);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogDelayStatement);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogDeclarationList);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogAssignment);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogLoopAssignment);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogDeclarationAssignment);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogBitSelect);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogPartSelect);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogConcatenation);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogReplication);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogModifiedValue);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogValueModifierDelay);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogValueModifierRepeated);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogValueModifierAtEventSpecifierList);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogUnaryOperator);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogBinaryOperator);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogTernaryConditional);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogMagicType);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogDirectionalType);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogRangedType);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogNetType);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogVariableType);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogNamedType);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogAmbiguousIdentifier);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogParameterIdentifier);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogGenvarIdentifier);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogEntityIdentifier);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogNumberUnsigned);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogNumberBased);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogNumberReal);

RELOG_REFORM_POSITIONAL_ARGUMENT_CONVERTER_VISIT_FUNCTION_PROPAGATING(RelogString);

} // namespace relog::pipeline::reform::visitor
