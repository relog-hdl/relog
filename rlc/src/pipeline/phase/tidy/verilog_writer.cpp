#include "verilog_writer.hpp"

#include <service/logging/loggerf.hpp>

#include <util/string.hpp>

#include <rlc/exit_codes.h>

#include <librelog/ast.hpp>

#include <cstdlib>
#include <iostream>
#include <iterator>

#include "verilog_writer.cl.h"

namespace relog::pipeline::tidy
{

USING_LIBRELOG_AST_AST;
USING_LIBRELOG_AST_UTILS;

using OpTypeUnary = RelogUnaryOperator::OperatorType;
using OpTypeBinary = RelogBinaryOperator::OperatorType;

// clang-format off
std::unordered_map<int, int> op_prec = {
	{ RELOG_OP_TYPE_TERNARY, 100 },
	{ OpTypeBinary::LOGICAL_OR, 200 },
	{ OpTypeBinary::LOGICAL_AND, 300 },
	{ OpTypeBinary::BITWISE_OR, 400 },
	{ OpTypeBinary::BITWISE_XOR, 500 },
	{ OpTypeBinary::BITWISE_XNOR, 500 },
	{ OpTypeBinary::BITWISE_AND, 600 },
	{ OpTypeBinary::EQUALS, 700 },
	{ OpTypeBinary::NOT_EQUALS, 700 },
	{ OpTypeBinary::LESS_THAN, 800 },
	{ OpTypeBinary::GREATER_THAN, 800 },
	{ OpTypeBinary::LESS_THAN_OR_EQ, 800 },
	{ OpTypeBinary::GREATER_THAN_OR_EQ, 800 },
	{ OpTypeBinary::LOGICAL_SHIFT_LEFT, 900 },
	{ OpTypeBinary::LOGICAL_SHIFT_RIGHT, 900 },
	{ OpTypeBinary::ARITHMETIC_SHIFT_LEFT, 900 },
	{ OpTypeBinary::ARITHMETIC_SHIFT_RIGHT, 900 },
	{ OpTypeBinary::PLUS, 1000 },
	{ OpTypeBinary::MINUS, 1000 },
	{ OpTypeBinary::MULTIPLY, 1100 },
	{ OpTypeBinary::DIVIDE, 1100 },
	{ OpTypeBinary::MODULUS, 1100 },
	{ OpTypeUnary::PLUS, 2000 },
	{ OpTypeUnary::MINUS, 2000 },
	{ OpTypeUnary::LOGICAL_NEGATION, 2000 },
	{ OpTypeUnary::BITWISE_NEGATION, 2000 },
	{ OpTypeUnary::REDUCTION_AND, 2000 },
	{ OpTypeUnary::REDUCTION_NAND, 2000 },
	{ OpTypeUnary::REDUCTION_OR, 2000 },
	{ OpTypeUnary::REDUCTION_NOR, 2000 },
	{ OpTypeUnary::REDUCTION_XOR, 2000 },
	{ OpTypeUnary::REDUCTION_XNOR, 2000 }
};
// clang-format on

// clang-format off
VerilogWriter::VerilogWriter(
	Pipeline& pl,
	std::ostream& o
) :
	m_pl(pl),
	m_o(o)
// clang-format on
{
}

bool
VerilogWriter::isBaseExpr(std::shared_ptr<IRelogNode>& node)
{
	switch(node->getType())
	{
		case RelogNodeType::Type_RelogIdentifier:
		case RelogNodeType::Type_RelogNumberBased:
		case RelogNodeType::Type_RelogNumberReal:
		case RelogNodeType::Type_RelogNumberUnsigned:
		case RelogNodeType::Type_RelogString:
			return true;
		default:
			return false;
	}
}

bool
VerilogWriter::needsWrapOperand(bool left, int op_type_self, int op_type_child)
{
	int op_prec_self = op_prec[op_type_self];
	int op_prec_child = op_prec[op_type_child];

	if(op_prec_self < op_prec_child)
		return false;

	if(op_prec_self > op_prec_child)
		return true;

	// op_prec_self == op_prec_child
	return left ? false : true;
}

bool
VerilogWriter::needsWrapOperand(bool left, int op_type_self, std::shared_ptr<librelog::ast::IRelogNode>& operand)
{
	if(isBaseExpr(operand))
		return false;
	else
	{
		RelogNodeType operand_type = operand->getType();

		if(operand_type == RelogNodeType::Type_RelogUnaryOperator)
		{
			auto op = as_node<RelogUnaryOperator>(operand);

			return needsWrapOperand(left, op_type_self, op->m_op_type);
		}
		else if(operand_type == RelogNodeType::Type_RelogBinaryOperator)
		{
			auto op = as_node<RelogBinaryOperator>(operand);

			return needsWrapOperand(left, op_type_self, op->m_op_type);
		}
		else if(operand_type == RelogNodeType::Type_RelogTernaryConditional)
		{
			auto op = as_node<RelogTernaryConditional>(operand);

			return needsWrapOperand(left, op_type_self, RELOG_OP_TYPE_TERNARY);
		}
	}

	return true;
}

void
VerilogWriter::visit(RelogModuleDeclaration& node)
{
	// clang-format off
	m_pl.m_dq.emplace(
		node.m_loc,
		m_domain,
		relog::service::logging::LogLevel::ICE,
		"module declaration made it to verilog writer",
		RELOG_EXIT_ERR_TIDY_NOVERILOG
	);
	// clang-format on
}

void
VerilogWriter::visit(RelogModuleDefinition& node)
{
	m_o << "module" << " ";
	node.m_identifier->admit(*this);

	if(!node.m_parameters.empty())
	{
		m_o << " #(\n";
		pushTab();

		auto&& last_parameter = std::prev(node.m_parameters.end());

		for(auto&& it = node.m_parameters.begin(); it != last_parameter; ++it)
		{
			(*it)->admit(*this);
			m_o << ",\n";
		}

		(*last_parameter)->admit(*this);
		m_o << '\n';

		popTab();

		printTabs();
		m_o << ')';
	}

	if(!node.m_connections.empty())
	{
		m_o << "(\n";
		pushTab();

		auto&& last_connection = std::prev(node.m_connections.end());

		for(auto&& it = node.m_connections.begin(); it != last_connection; ++it)
		{
			(*it)->admit(*this);
			m_o << ",\n";
		}

		(*last_connection)->admit(*this);
		m_o << '\n';

		popTab();

		printTabs();
		m_o << ");\n";
	}
	else
		m_o << "();\n";

	pushTab();

	node.m_body->admit(*this);

	popTab();

	printTabs();
	m_o << "endmodule";
}

void
VerilogWriter::visit(RelogModuleParameterDeclaration& node)
{
	printTabs();

	node.m_identifier->admit(*this);
	m_o << " = ";
	node.m_default_expr->admit(*this);
}

void
VerilogWriter::visit(RelogModuleConnectionDeclaration& node)
{
	using ConnectionDirection = librelog::ast::RelogModuleConnectionDeclaration::ConnectionDirection;

	printTabs();

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.m_direction)
	{
		case ConnectionDirection::IN:
			m_o << "input";
			break;
		case ConnectionDirection::OUT:
			m_o << "output";
			break;
		case ConnectionDirection::IO:
			m_o << "inout";
			break;
	}
#pragma GCC diagnostic pop
	m_o << ' ';

	node.m_type->admit(*this);

	m_o << ' ';

	if(node.m_range.has_value())
	{
		m_o << '[';
		node.m_range.value().first->admit(*this);
		m_o << ':';
		node.m_range.value().second->admit(*this);
		m_o << ']';

		m_o << ' ';
	}

	node.m_identifier->admit(*this);
}

void
VerilogWriter::visit(RelogModuleConnectionDeclarationAssignment& node)
{
	using ConnectionDirection = librelog::ast::RelogModuleConnectionDeclaration::ConnectionDirection;
	using AssignmentType = librelog::ast::RelogModuleConnectionDeclarationAssignment::AssignmentType;

	printTabs();

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.m_direction)
	{
		case ConnectionDirection::IN:
			m_o << "input";
			break;
		case ConnectionDirection::OUT:
			m_o << "output";
			break;
		case ConnectionDirection::IO:
			m_o << "inout";
			break;
	}
#pragma GCC diagnostic pop
	m_o << ' ';

	node.m_type->admit(*this);

	m_o << ' ';

	if(node.m_range.has_value())
	{
		m_o << '[';
		node.m_range.value().first->admit(*this);
		m_o << ':';
		node.m_range.value().second->admit(*this);
		m_o << ']';

		m_o << ' ';
	}

	node.m_identifier->admit(*this);

	m_o << ' ';

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.m_assignment_type)
	{
		case AssignmentType::CONTINOUS:
			// clang-format off
			m_pl.m_dq.emplace(
				node.m_loc,
				m_domain,
				relog::service::logging::LogLevel::ICE,
				"continous assignment in module declaration made it to verilog writer",
				RELOG_EXIT_ERR_TIDY_NOVERILOG
			);
			// clang-format on
			m_o << "<-";
			break;
		case AssignmentType::BLOCKING:
			m_o << '=';
			break;
		case AssignmentType::NON_BLOCKING:
			// clang-format off
			m_pl.m_dq.emplace(
				node.m_loc,
				m_domain,
				relog::service::logging::LogLevel::ICE,
				"non-blocking assignment in module declaration made it to verilog writer",
				RELOG_EXIT_ERR_TIDY_NOVERILOG
			);
			// clang-format on
			m_o << "<=";
			break;
	}
#pragma GCC diagnostic pop
	m_o << ' ';

	node.m_expr->admit(*this);
}

void
VerilogWriter::visit(RelogStatementList& node)
{
	for(auto&& statement : node.m_statements)
	{
		if(statement->getType() != RelogNodeType::Type_RelogStatementList)
		{
			printTabs();
			statement->admit(*this);
			m_o << '\n';
		}
		else
		{
			printTabs();
			m_o << "begin\n";

			pushTab();
			statement->admit(*this);
			popTab();

			printTabs();
			m_o << "end\n";
		}
	}
}

void
VerilogWriter::visit(RelogTopLevelStatementList& node)
{
	for(auto&& statement : node.m_statements)
	{
		printTabs();
		statement->admit(*this);
		m_o << '\n'
			<< '\n';
	}
}

void
VerilogWriter::visit(RelogIfConditional& node)
{
	m_o << "if";
	m_o << ' ';

	m_o << '(';
	node.m_condition->admit(*this);
	m_o << ')';

	m_o << ' ';

	m_o << "begin\n";

	pushTab();

	node.m_if_body->admit(*this);

	popTab();

	printTabs();
	m_o << "end else begin\n";

	pushTab();

	node.m_else_body->admit(*this);

	popTab();

	printTabs();
	m_o << "end";
}

void
VerilogWriter::visit(RelogSwitchConditional& node)
{
	using SwitchType = RelogSwitchConditional::SwitchType;

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.m_switch_type)
	{
		case SwitchType::SWITCH:
			m_o << "case";
			break;
		case SwitchType::ZSWITCH:
			m_o << "casez";
			break;
		case SwitchType::XSWITCH:
			m_o << "casex";
			break;
	}
#pragma GCC diagnostic pop
	m_o << ' ';

	m_o << '(';
	node.m_switch_expr->admit(*this);
	m_o << ')';

	m_o << '\n';

	pushTab();

	for(auto&& case_stmt : node.m_cases)
	{
		case_stmt->admit(*this);
		m_o << '\n';
	}

	popTab();

	printTabs();
	m_o << "endcase";
}

void
VerilogWriter::visit(RelogSwitchCase& node)
{
	printTabs();

	if(!node.m_conditions.empty())
	{
		auto&& last_condition = std::prev(node.m_conditions.end());

		for(auto&& it = node.m_conditions.begin(); it != last_condition; ++it)
		{
			(*it)->admit(*this);
			m_o << ", ";
		}

		(*last_condition)->admit(*this);
		m_o << ": ";
	}
	else
		m_o << "default: ";

	m_o << "begin\n";

	pushTab();

	node.m_body->admit(*this);

	popTab();

	printTabs();
	m_o << "end";
}

void
VerilogWriter::visit(RelogWhileLoop& node)
{
	if(!node.m_is_do_while)
	{
		m_o << "while";
		m_o << ' ';

		m_o << '(';
		node.m_condition->admit(*this);
		m_o << ')';

		m_o << ' ';
		m_o << "begin\n";

		pushTab();
		node.m_body->admit(*this);
		popTab();

		printTabs();
		m_o << "end";
	}
	else
	{
		m_o << "do";
		m_o << ' ';

		m_o << "begin\n";

		pushTab();
		node.m_body->admit(*this);
		popTab();

		printTabs();
		m_o << "end";

		m_o << ' ';

		m_o << "while";
		m_o << ' ';

		m_o << '(';
		node.m_condition->admit(*this);
		m_o << ')';

		m_o << ";\n";

		warning("do ... while loops are only supported on SystemVerilog");
	}
}

void
VerilogWriter::visit(RelogForLoop& node)
{
	m_o << "for";
	m_o << ' ';

	m_o << '(';
	node.m_intial_assingment->admit(*this);
	m_o << ';';
	m_o << ' ';
	node.m_condition->admit(*this);
	m_o << ';';
	m_o << ' ';
	node.m_repeating_assignment->admit(*this);
	m_o << ')';

	m_o << ' ';
	m_o << "begin\n";

	pushTab();
	node.m_body->admit(*this);
	popTab();

	printTabs();
	m_o << "end";
}

void
VerilogWriter::visit(RelogAtEvent& node)
{
	m_o << "@(";

	auto&& last_event = std::prev(node.m_events.end());

	for(auto&& it = node.m_events.begin(); it != last_event; ++it)
	{
		(*it)->admit(*this);
		m_o << ", ";
	}

	(*last_event)->admit(*this);

	m_o << ");";
}

void
VerilogWriter::visit(RelogAtEvery& node)
{
	bool initial = false;
	bool always = false;

	for(auto&& event : node.m_events)
	{
		if(event->getType() == RelogNodeType::Type_RelogAtEventSpecifierInit)
			initial = true;
		else
			always = true;
	}

	if(initial)
	{
		m_o << "initial";
		m_o << ' ';
		m_o << "begin";
		m_o << '\n';

		pushTab();

		node.m_body->admit(*this);

		popTab();

		printTabs();
		m_o << "end";
	}

	if(initial && always)
	{
		m_o << '\n';
		printTabs();
	}

	if(always)
	{
		m_o << "always";
		m_o << ' ';

		m_o << "@(";

		auto&& last_event = std::prev(node.m_events.end());

		while((*last_event)->getType() == RelogNodeType::Type_RelogAtEventSpecifierInit)
			--last_event;

		for(auto&& it = node.m_events.begin(); it != last_event; ++it)
		{
			if((*it)->getType() == RelogNodeType::Type_RelogAtEventSpecifierInit)
				continue;

			(*it)->admit(*this);
			m_o << ", ";
		}

		(*last_event)->admit(*this);

		m_o << ')';

		m_o << ' ';
		m_o << "begin";
		m_o << '\n';

		pushTab();

		node.m_body->admit(*this);

		popTab();

		printTabs();
		m_o << "end";
	}
}

void
VerilogWriter::visit(RelogAtEventSpecifier& node)
{
	// clang-format off
	m_pl.m_dq.emplace(
		node.m_loc,
		m_domain,
		relog::service::logging::LogLevel::ICE,
		"category-only node RelogAtEventSpecifier instantiated",
		RELOG_EXIT_ERR_TIDY_NONINSTNODE
	);
	// clang-format on
}

void
VerilogWriter::visit(RelogAtEventSpecifierSignal& node)
{
	node.m_signal->admit(*this);
}

void
VerilogWriter::visit(RelogAtEventSpecifierSignalEdge& node)
{
	using EdgeType = RelogAtEventSpecifierSignalEdge::EdgeType;

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.m_edge_type)
	{
		case EdgeType::RISE:
			m_o << "posedge";
			break;
		case EdgeType::FALL:
			m_o << "negedge";
			break;
		case EdgeType::EDGE_01:
			m_o << "edge 01";
			break;
		case EdgeType::EDGE_10:
			m_o << "edge 10";
			break;
		case EdgeType::EDGE_0x:
			m_o << "edge 0x";
			break;
		case EdgeType::EDGE_1x:
			m_o << "edge 1x";
			break;
		case EdgeType::EDGE_x1:
			m_o << "edge x1";
			break;
		case EdgeType::EDGE_x0:
			m_o << "edge x0";
			break;
		case EdgeType::EDGE_UNK:
			m_o << "edge ERR";
			break;
	}
#pragma GCC diagnostic pop
	m_o << ' ';

	node.m_signal->admit(*this);
}

void
VerilogWriter::visit(RelogAtEventSpecifierInit& node)
{
	// clang-format off
	m_pl.m_dq.emplace(
		node.m_loc,
		m_domain,
		relog::service::logging::LogLevel::ICE,
		"verilog writer came down to init event specifier",
		RELOG_EXIT_ERR_TIDY_NOVERILOG
	);
	// clang-format on
}

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
void
VerilogWriter::visit(RelogAtEventSpecifierAuto& node)
{
	m_o << '*';
}
#pragma GCC diagnostic pop

void
VerilogWriter::visit(RelogRepeat& node)
{
	m_o << "repeat";
	m_o << ' ';

	m_o << '(';
	node.m_repeat_expr->admit(*this);
	m_o << ')';

	m_o << ' ';
	m_o << "begin\n";

	pushTab();
	node.m_body->admit(*this);
	popTab();

	printTabs();
	m_o << "end";
}

void
VerilogWriter::visit(RelogGenerate& node)
{
	m_o << "genvar";
	m_o << ' ';
	node.m_genvar->admit(*this);
	m_o << ";\n";

	printTabs();
	m_o << "generate\n";

	pushTab();

	printTabs();
	node.m_body->admit(*this);
	m_o << '\n';

	popTab();

	printTabs();
	m_o << "endgenerate";
}

void
VerilogWriter::visit(RelogModuleInstantiation& node)
{
	node.m_module_identifier->admit(*this);
	m_o << ' ';

	if(!node.m_parameters.empty())
	{
		m_o << "#(\n";

		pushTab();

		auto&& last_parameter = std::prev(node.m_parameters.end());

		for(auto&& it = node.m_parameters.begin(); it != last_parameter; ++it)
		{
			printTabs();
			(*it)->admit(*this);
			m_o << ",\n";
		}

		printTabs();
		(*last_parameter)->admit(*this);
		m_o << '\n';

		popTab();

		printTabs();
		m_o << ')';
		m_o << ' ';
	}

	node.m_instance_identifier->admit(*this);

	if(!node.m_connections.empty())
	{
		m_o << " (\n";

		pushTab();

		auto&& last_connection = std::prev(node.m_connections.end());

		for(auto&& it = node.m_connections.begin(); it != last_connection; ++it)
		{
			printTabs();
			(*it)->admit(*this);
			m_o << ",\n";
		}

		printTabs();
		(*last_connection)->admit(*this);
		m_o << '\n';

		popTab();

		printTabs();
		m_o << ");";
	}
	else
		m_o << "();";
}

void
VerilogWriter::visit(RelogModuleParameterNamed& node)
{
	m_o << '.';
	node.m_identifier->admit(*this);
	m_o << '(';
	node.m_expr->admit(*this);
	m_o << ')';
}

void
VerilogWriter::visit(RelogModuleConnectionNamed& node)
{
	m_o << '.';
	node.m_identifier->admit(*this);
	m_o << '(';
	node.m_expr->admit(*this);
	m_o << ')';
}

void
VerilogWriter::visit(RelogDelayStatement& node)
{
	RelogNodeType delay_type = node.m_delay->getType();

	bool complex_delay;
	switch(delay_type)
	{
		case RelogNodeType::Type_RelogIdentifier:
		case RelogNodeType::Type_RelogNumberBased:
		case RelogNodeType::Type_RelogNumberReal:
		case RelogNodeType::Type_RelogNumberUnsigned:
			complex_delay = false;
			break;
		default:
			complex_delay = true;
			break;
	}

	m_o << '#';

	if(complex_delay)
		m_o << '(';

	node.m_delay->admit(*this);

	if(complex_delay)
		m_o << ')';

	bool is_stmt_list = node.m_body->getType() == RelogNodeType::Type_RelogStatementList;
	auto* stmts = is_stmt_list ? &as_node<RelogStatementList>(node.m_body)->m_statements : nullptr;

	if(is_stmt_list && stmts->empty())
		m_o << ';';
	else
	{
		bool wrap = is_stmt_list && stmts->size() > 1;

		m_o << ' ';

		if(wrap)
		{
			m_o << "begin\n";

			pushTab();
		}

		if(is_stmt_list && !wrap) // only true when there is exactly one statement in the list
		{
			as_node<RelogStatementList>(node.m_body)->m_statements.back()->admit(*this);
			m_o << '\n';
		}
		else
			node.m_body->admit(*this);

		if(wrap)
		{
			popTab();

			printTabs();
			m_o << "end";
		}
	}
}

void
VerilogWriter::visit(RelogDeclarationList& node)
{
	node.m_type->admit(*this);

	m_o << ' ';

	if(node.m_range.has_value())
	{
		m_o << '[';
		node.m_range.value().first->admit(*this);
		m_o << ':';
		node.m_range.value().second->admit(*this);
		m_o << ']';

		m_o << ' ';
	}

	auto&& last_declaration = std::prev(node.m_declarations.end());

	for(auto&& it = node.m_declarations.begin(); it != last_declaration; ++it)
	{
		(*it)->admit(*this);
		m_o << ", ";
	}

	(*last_declaration)->admit(*this);

	m_o << ';';
}

void
VerilogWriter::visit(RelogAssignment& node)
{
	using AssignmentType = RelogAssignment::AssignmentType;

	if(node.m_assignment_type == AssignmentType::CONTINOUS)
		m_o << "assign ";

	node.m_lvalue->admit(*this);

	m_o << ' ';
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.m_assignment_type)
	{
		case AssignmentType::CONTINOUS:
			m_o << '=';
			break;
		case AssignmentType::BLOCKING:
			m_o << '=';
			break;
		case AssignmentType::NON_BLOCKING:
			m_o << "<=";
			break;
	}
#pragma GCC diagnostic pop
	m_o << ' ';

	node.m_expr->admit(*this);

	m_o << ';';
}

void
VerilogWriter::visit(RelogLoopAssignment& node)
{
	node.m_lvalue->admit(*this);

	m_o << ' ';
	m_o << '=';
	m_o << ' ';

	node.m_expr->admit(*this);
}

void
VerilogWriter::visit(RelogDeclarationAssignment& node)
{
	using AssignmentType = RelogAssignment::AssignmentType;

	node.m_lvalue->admit(*this);

	m_o << ' ';
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.m_assignment_type)
	{
		case AssignmentType::CONTINOUS:
			m_o << '=';
			break;
		case AssignmentType::BLOCKING:
			m_o << '=';
			break;
		case AssignmentType::NON_BLOCKING:
			m_o << "<=";
			break;
	}
#pragma GCC diagnostic pop
	m_o << ' ';

	node.m_expr->admit(*this);
}

void
VerilogWriter::visit(RelogSelect& node)
{
	// clang-format off
	m_pl.m_dq.emplace(
		node.m_loc,
		m_domain,
		relog::service::logging::LogLevel::ICE,
		"category-only node RelogSelect instantiated",
		RELOG_EXIT_ERR_TIDY_NONINSTNODE
	);
	// clang-format on
}

void
VerilogWriter::visit(RelogBitSelect& node)
{
	node.m_target->admit(*this);
	m_o << '[';
	node.m_expr->admit(*this);
	m_o << ']';
}

void
VerilogWriter::visit(RelogPartSelect& node)
{
	using PartSelectType = RelogPartSelect::PartSelectType;

	node.m_target->admit(*this);
	m_o << '[';
	node.m_range.first->admit(*this);
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.m_type)
	{
		case PartSelectType::BASE_ASCENDING:
			m_o << ' ';
			m_o << '+';
			m_o << ':';
			m_o << ' ';
			break;
		case PartSelectType::BASE_DESCENDING:
			m_o << ' ';
			m_o << '-';
			m_o << ':';
			m_o << ' ';
			break;
		case PartSelectType::CONSTANT:
			m_o << ':';
			break;
	}
#pragma GCC diagnostic pop
	node.m_range.second->admit(*this);
	m_o << ']';
}

void
VerilogWriter::visit(RelogConcatenation& node)
{
	m_o << '{';

	auto&& last_target = std::prev(node.m_targets.end());

	for(auto&& it = node.m_targets.begin(); it != last_target; ++it)
	{
		(*it)->admit(*this);
		m_o << ',';
		m_o << ' ';
	}

	(*last_target)->admit(*this);

	m_o << '}';
}

void
VerilogWriter::visit(RelogReplication& node)
{
	m_o << '{';

	node.m_replication_expr->admit(*this);

	m_o << '{';

	auto&& last_target = std::prev(node.m_targets.end());

	for(auto&& it = node.m_targets.begin(); it != last_target; ++it)
	{
		(*it)->admit(*this);
		m_o << ',';
		m_o << ' ';
	}

	(*last_target)->admit(*this);

	m_o << '}';

	m_o << '}';
}

void
VerilogWriter::visit(RelogModifiedValue& node)
{
	node.m_modifier->admit(*this);
	m_o << ' ';
	node.m_value->admit(*this);
}

void
VerilogWriter::visit(RelogValueModifier& node)
{
	// clang-format off
	m_pl.m_dq.emplace(
		node.m_loc,
		m_domain,
		relog::service::logging::LogLevel::ICE,
		"category-only node RelogValueModifier instantiated",
		RELOG_EXIT_ERR_TIDY_NONINSTNODE
	);
	// clang-format on
}

void
VerilogWriter::visit(RelogValueModifierDelay& node)
{
	m_o << '#';
	m_o << '(';
	node.m_delay->admit(*this);
	m_o << ')';
}

void
VerilogWriter::visit(RelogValueModifierRepeated& node)
{
	m_o << "repeat";
	m_o << '(';
	node.m_repeat_expr->admit(*this);
	m_o << ')';

	m_o << ' ';

	node.m_modifier->admit(*this);
}

void
VerilogWriter::visit(RelogValueModifierAtEventSpecifierList& node)
{
	m_o << '@';
	m_o << '(';

	auto&& last_event = std::prev(node.m_events.end());

	for(auto&& it = node.m_events.begin(); it != last_event; ++it)
	{
		(*it)->admit(*this);
		m_o << ", ";
	}

	(*last_event)->admit(*this);

	m_o << ')';
}

void
VerilogWriter::visit(RelogUnaryOperator& node)
{
	using OperatorType = RelogUnaryOperator::OperatorType;

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.m_op_type)
	{
		case OperatorType::PLUS:
			m_o << '+';
			break;
		case OperatorType::MINUS:
			m_o << '-';
			break;
		case OperatorType::LOGICAL_NEGATION:
			m_o << '!';
			break;
		case OperatorType::BITWISE_NEGATION:
			m_o << '~';
			break;
		case OperatorType::REDUCTION_AND:
			m_o << '&';
			break;
		case OperatorType::REDUCTION_NAND:
			m_o << "~&";
			break;
		case OperatorType::REDUCTION_OR:
			m_o << '|';
			break;
		case OperatorType::REDUCTION_NOR:
			m_o << "~|";
			break;
		case OperatorType::REDUCTION_XOR:
			m_o << '^';
			break;
		case OperatorType::REDUCTION_XNOR:
			m_o << "^~";
			break;
	}
#pragma GCC diagnostic pop

	bool wrap_operand = needsWrapOperand(false, node.m_op_type, node.m_operand);

	if(wrap_operand)
		m_o << '(';

	node.m_operand->admit(*this);

	if(wrap_operand)
		m_o << ')';
}

void
VerilogWriter::visit(RelogBinaryOperator& node)
{
	using OperatorType = RelogBinaryOperator::OperatorType;

	bool wrap_operand1 = needsWrapOperand(true, node.m_op_type, node.m_operand1);
	bool wrap_operand2 = needsWrapOperand(false, node.m_op_type, node.m_operand2);

	if(wrap_operand1)
		m_o << '(';

	node.m_operand1->admit(*this);

	if(wrap_operand1)
		m_o << ')';

	m_o << ' ';
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.m_op_type)
	{
		case OperatorType::PLUS:
			m_o << '+';
			break;
		case OperatorType::MINUS:
			m_o << '-';
			break;
		case OperatorType::MULTIPLY:
			m_o << '*';
			break;
		case OperatorType::DIVIDE:
			m_o << '/';
			break;
		case OperatorType::MODULUS:
			m_o << '%';
			break;
		case OperatorType::EQUALS:
			m_o << "==";
			break;
		case OperatorType::NOT_EQUALS:
			m_o << "!=";
			break;
		case OperatorType::LOGICAL_AND:
			m_o << "&&";
			break;
		case OperatorType::LOGICAL_OR:
			m_o << "||";
			break;
		case OperatorType::LESS_THAN:
			m_o << '<';
			break;
		case OperatorType::LESS_THAN_OR_EQ:
			m_o << "<=";
			break;
		case OperatorType::GREATER_THAN:
			m_o << '>';
			break;
		case OperatorType::GREATER_THAN_OR_EQ:
			m_o << ">=";
			break;
		case OperatorType::BITWISE_AND:
			m_o << '&';
			break;
		case OperatorType::BITWISE_OR:
			m_o << '|';
			break;
		case OperatorType::BITWISE_XOR:
			m_o << '^';
			break;
		case OperatorType::BITWISE_XNOR:
			m_o << "^~";
			break;
		case OperatorType::LOGICAL_SHIFT_RIGHT:
			m_o << ">>";
			break;
		case OperatorType::LOGICAL_SHIFT_LEFT:
			m_o << "<<";
			break;
		case OperatorType::ARITHMETIC_SHIFT_RIGHT:
			m_o << ">>>";
			break;
		case OperatorType::ARITHMETIC_SHIFT_LEFT:
			m_o << "<<<";
			break;
	}
#pragma GCC diagnostic pop
	m_o << ' ';

	if(wrap_operand2)
		m_o << '(';

	node.m_operand2->admit(*this);

	if(wrap_operand2)
		m_o << ')';
}

void
VerilogWriter::visit(RelogTernaryConditional& node)
{
	bool wrap_condition = needsWrapOperand(false, RELOG_OP_TYPE_TERNARY, node.m_condition);
	bool wrap_if_expr = needsWrapOperand(true, RELOG_OP_TYPE_TERNARY, node.m_if_expr);
	bool wrap_else_expr = needsWrapOperand(true, RELOG_OP_TYPE_TERNARY, node.m_else_expr);

	if(wrap_condition)
		m_o << '(';

	node.m_condition->admit(*this);

	if(wrap_condition)
		m_o << ')';

	m_o << " ? ";

	if(wrap_if_expr)
		m_o << '(';

	node.m_if_expr->admit(*this);

	if(wrap_if_expr)
		m_o << ')';

	m_o << " : ";

	if(wrap_else_expr)
		m_o << '(';

	node.m_else_expr->admit(*this);

	if(wrap_else_expr)
		m_o << ')';
}

void
VerilogWriter::visit(RelogType& node)
{
	// clang-format off
	m_pl.m_dq.emplace(
		node.m_loc,
		m_domain,
		relog::service::logging::LogLevel::ICE,
		"category-only node RelogType instantiated",
		RELOG_EXIT_ERR_TIDY_NONINSTNODE
	);
	// clang-format on
}

void
VerilogWriter::visit(RelogLogicType& node)
{
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.m_type)
	{
		case RelogLogicType::LogicType::WIRE:
			m_o << "wire";
			break;
		case RelogLogicType::LogicType::WAND:
			m_o << "wand";
			break;
		case RelogLogicType::LogicType::WOR:
			m_o << "wor";
			break;
		case RelogLogicType::LogicType::TRI:
			m_o << "tri";
			break;
		case RelogLogicType::LogicType::TRIAND:
			m_o << "triand";
			break;
		case RelogLogicType::LogicType::TRIOR:
			m_o << "trior";
			break;
		case RelogLogicType::LogicType::TRI0:
			m_o << "tri0";
			break;
		case RelogLogicType::LogicType::TRI1:
			m_o << "tri1";
			break;
		case RelogLogicType::LogicType::SUPPLY0:
			m_o << "supply0";
			break;
		case RelogLogicType::LogicType::SUPPLY1:
			m_o << "supply1";
			break;
		case RelogLogicType::LogicType::REG:
			m_o << "reg";
			break;
	}
#pragma GCC diagnostic pop
}

void
VerilogWriter::visit(RelogNamedType& node)
{
	m_o << node.m_type_name;
}

void
VerilogWriter::visit(RelogIdentifier& node)
{
	m_o << node.m_identifier;
}

void
VerilogWriter::visit(RelogNumberUnsigned& node)
{
	m_o << node.m_number;
}

void
VerilogWriter::visit(RelogNumberBased& node)
{
	m_o << node.m_bit_count;
	m_o << '\'';
	m_o << node.m_base;
	m_o << node.m_number;
}

void
VerilogWriter::visit(RelogNumberReal& node)
{
	m_o << node.m_number;
}

void
VerilogWriter::visit(RelogString& node)
{
	std::string str = node.m_string;

	relogstd::sanitize_string(str);

	m_o << "\"" << str << "\"";
}

} // namespace relog::pipeline::tidy
