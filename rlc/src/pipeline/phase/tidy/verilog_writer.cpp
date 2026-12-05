#include "verilog_writer.hpp"

#include <cstdlib>
#include <service/logging/loggerf.hpp>

#include <librelog/ast.hxx>

#include <iostream>
#include <iterator>

namespace relog::pipeline::tidy
{

USING_LIBRELOG_AST_AST;

// clang-format off
VerilogWriter::VerilogWriter(
	std::ostream& o_
) :
o(o_)
// clang-format on
{
}

inline void
VerilogWriter::push_tab()
{
	tabs.push_back('\t');
}

inline void
VerilogWriter::pop_tab()
{
	tabs.pop_back();
}

inline void
VerilogWriter::print_tabs()
{
	o << tabs;
}

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wsuggest-attribute=noreturn"
void
VerilogWriter::visit(RelogModuleDeclaration& node)
{
	l.critical("Module declaration made it to VerilogWriter, aborting");
	std::abort(); // Verilog has no module declaration syntax
}

void
VerilogWriter::visit(RelogModuleDefinition& node)
{
	o << "module" << " ";
	node.identifier->admit(*this);

	if(!node.parameters.empty())
	{
		o << " #(\n";
		push_tab();

		auto&& last_parameter = std::prev(node.parameters.end());

		for(auto&& it = node.parameters.begin(); it != last_parameter; ++it)
		{
			(*it)->admit(*this);
			o << ",\n";
		}

		(*last_parameter)->admit(*this);
		o << '\n';

		pop_tab();

		print_tabs();
		o << ')';
	}

	if(!node.connections.empty())
	{
		o << "(\n";
		push_tab();

		auto&& last_connection = std::prev(node.connections.end());

		for(auto&& it = node.connections.begin(); it != last_connection; ++it)
		{
			(*it)->admit(*this);
			o << ",\n";
		}

		(*last_connection)->admit(*this);
		o << '\n';

		pop_tab();

		print_tabs();
		o << ");\n";
	}
	else
		o << "();\n";

	push_tab();

	node.body->admit(*this);

	pop_tab();

	print_tabs();
	o << "endmodule";
}

void
VerilogWriter::visit(RelogModuleParameterDeclaration& node)
{
	print_tabs();

	node.identifier->admit(*this);
	o << " = ";
	node.default_expr->admit(*this);
}

void
VerilogWriter::visit(RelogModuleConnectionDeclaration& node)
{
	using ConnectionDirection = librelog::ast::RelogModuleConnectionDeclaration::ConnectionDirection;

	print_tabs();

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.direction)
	{
		case ConnectionDirection::INPUT:
			o << "input";
			break;
		case ConnectionDirection::OUTPUT:
			o << "output";
			break;
		case ConnectionDirection::INOUT:
			o << "inout";
			break;
	}
#pragma GCC diagnostic pop
	o << ' ';

	node.type->admit(*this);

	o << ' ';

	if(node.range.has_value())
	{
		o << '[';
		node.range.value().first->admit(*this);
		o << ':';
		node.range.value().second->admit(*this);
		o << ']';

		o << ' ';
	}

	node.identifier->admit(*this);
}

void
VerilogWriter::visit(RelogStatementList& node)
{
	for(auto&& statement : node.statements)
	{
		if(statement->get_type() != RelogNodeType::Type_RelogStatementList)
		{
			print_tabs();
			statement->admit(*this);
			o << '\n';
		}
		else
		{
			print_tabs();
			o << "begin\n";

			push_tab();
			statement->admit(*this);
			pop_tab();

			print_tabs();
			o << "end\n";
		}
	}
}

void
VerilogWriter::visit(RelogTopLevelStatementList& node)
{
	for(auto&& statement : node.statements)
	{
		print_tabs();
		statement->admit(*this);
		o << '\n'
		  << '\n';
	}
}

void
VerilogWriter::visit(RelogIfConditional& node)
{
	o << "if";
	o << ' ';

	o << '(';
	node.condition->admit(*this);
	o << ')';

	o << ' ';

	o << "begin\n";

	push_tab();

	node.if_body->admit(*this);

	pop_tab();

	print_tabs();
	o << "end else begin\n";

	push_tab();

	node.else_body->admit(*this);

	pop_tab();

	print_tabs();
	o << "end";
}

void
VerilogWriter::visit(RelogSwitchConditional& node)
{
	using SwitchType = RelogSwitchConditional::SwitchType;

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.switch_type)
	{
		case SwitchType::SWITCH:
			o << "case";
			break;
		case SwitchType::ZSWITCH:
			o << "casez";
			break;
		case SwitchType::XSWITCH:
			o << "casex";
			break;
	}
#pragma GCC diagnostic pop
	o << ' ';

	o << '(';
	node.switch_expr->admit(*this);
	o << ')';

	o << '\n';

	push_tab();

	for(auto&& case_stmt : node.cases)
	{
		case_stmt->admit(*this);
		o << '\n';
	}

	pop_tab();

	print_tabs();
	o << "endcase";
}

void
VerilogWriter::visit(RelogSwitchCase& node)
{
	print_tabs();

	if(!node.conditions.empty())
	{
		auto&& last_condition = std::prev(node.conditions.end());

		for(auto&& it = node.conditions.begin(); it != last_condition; ++it)
		{
			(*it)->admit(*this);
			o << ", ";
		}

		(*last_condition)->admit(*this);
		o << ": ";
	}
	else
		o << "default: ";

	o << "begin\n";

	push_tab();

	node.body->admit(*this);

	pop_tab();

	print_tabs();
	o << "end";
}

void
VerilogWriter::visit(RelogWhileLoop& node)
{
	if(!node.is_do_while)
	{
		o << "while";
		o << ' ';

		o << '(';
		node.condition->admit(*this);
		o << ')';

		o << ' ';
		o << "begin\n";

		push_tab();
		node.body->admit(*this);
		pop_tab();

		print_tabs();
		o << "end";
	}
	else
	{
		o << "do";
		o << ' ';

		o << "begin\n";

		push_tab();
		node.body->admit(*this);
		pop_tab();

		print_tabs();
		o << "end";

		o << ' ';

		o << "while";
		o << ' ';

		o << '(';
		node.condition->admit(*this);
		o << ')';

		o << ";\n";

		l.warning("do ... while loops are only supported on SystemVerilog");
	}
}

void
VerilogWriter::visit(RelogForLoop& node)
{
	o << "for";
	o << ' ';

	o << '(';
	node.intial_assingment->admit(*this);
	o << ';';
	o << ' ';
	node.condition->admit(*this);
	o << ';';
	o << ' ';
	node.repeating_assignment->admit(*this);
	o << ')';

	o << ' ';
	o << "begin\n";

	push_tab();
	node.body->admit(*this);
	pop_tab();

	print_tabs();
	o << "end";
}

void
VerilogWriter::visit(RelogAtEvent& node)
{
	o << "@(";

	auto&& last_event = std::prev(node.events.end());

	for(auto&& it = node.events.begin(); it != last_event; ++it)
	{
		(*it)->admit(*this);
		o << ", ";
	}

	(*last_event)->admit(*this);

	o << ");";
}

void
VerilogWriter::visit(RelogAtEvery& node)
{
	bool initial = false;
	bool always = false;

	for(auto&& event : node.events)
	{
		if(event->get_type() == RelogNodeType::Type_RelogAtEventSpecifierInit)
			initial = true;
		else
			always = true;
	}

	if(initial)
	{
		o << "initial";
		o << ' ';
		o << "begin";
		o << '\n';

		push_tab();

		node.body->admit(*this);

		pop_tab();

		print_tabs();
		o << "end";
	}

	if(initial && always)
	{
		o << '\n';
		print_tabs();
	}

	if(always)
	{
		o << "always";
		o << ' ';

		o << "@(";

		auto&& last_event = std::prev(node.events.end());

		while((*last_event)->get_type() == RelogNodeType::Type_RelogAtEventSpecifierInit)
			--last_event;

		for(auto&& it = node.events.begin(); it != last_event; ++it)
		{
			if((*it)->get_type() == RelogNodeType::Type_RelogAtEventSpecifierInit)
				continue;

			(*it)->admit(*this);
			o << ", ";
		}

		(*last_event)->admit(*this);

		o << ')';

		o << ' ';
		o << "begin";
		o << '\n';

		push_tab();

		node.body->admit(*this);

		pop_tab();

		print_tabs();
		o << "end";
	}
}

void
VerilogWriter::visit(RelogAtEventSpecifier& node)
{
	l.critical("Category-only node RelogAtEventSpecifier instantiated, aborting");
	std::abort(); // non-instantiable node type
}

void
VerilogWriter::visit(RelogAtEventSpecifierSignal& node)
{
	node.signal->admit(*this);
}

void
VerilogWriter::visit(RelogAtEventSpecifierSignalEdge& node)
{
	using EdgeType = RelogAtEventSpecifierSignalEdge::EdgeType;

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.edge_type)
	{
		case EdgeType::RISE:
			o << "posedge";
			break;
		case EdgeType::FALL:
			o << "negedge";
			break;
		case EdgeType::EDGE_01:
			o << "edge 01";
			break;
		case EdgeType::EDGE_10:
			o << "edge 10";
			break;
		case EdgeType::EDGE_0x:
			o << "edge 0x";
			break;
		case EdgeType::EDGE_1x:
			o << "edge 1x";
			break;
		case EdgeType::EDGE_x1:
			o << "edge x1";
			break;
		case EdgeType::EDGE_x0:
			o << "edge x0";
			break;
		case EdgeType::EDGE_UNK:
			o << "edge ERR";
			break;
	}
#pragma GCC diagnostic pop
	o << ' ';

	node.signal->admit(*this);
}

void
VerilogWriter::visit(RelogAtEventSpecifierInit& node)
{
	l.error("Visitor came down to init event specifier (not supposed to do that), aborting");
	std::abort(); // does not have a verilog equivalent
}

void
VerilogWriter::visit(RelogAtEventSpecifierAuto& node)
{
	o << '*';
}

void
VerilogWriter::visit(RelogRepeat& node)
{
	o << "repeat";
	o << ' ';

	o << '(';
	node.repeat_expr->admit(*this);
	o << ')';

	o << ' ';
	o << "begin\n";

	push_tab();
	node.body->admit(*this);
	pop_tab();

	print_tabs();
	o << "end";
}

void
VerilogWriter::visit(RelogGenerate& node)
{
	o << "genvar";
	o << ' ';
	node.genvar->admit(*this);
	o << ";\n";

	print_tabs();
	o << "generate\n";

	push_tab();

	print_tabs();
	node.body->admit(*this);
	o << '\n';

	pop_tab();

	print_tabs();
	o << "endgenerate";
}

void
VerilogWriter::visit(RelogModuleInstantiation& node)
{
	node.module_identifier->admit(*this);
	o << ' ';

	if(!node.parameters.empty())
	{
		o << "#(\n";

		push_tab();

		auto&& last_parameter = std::prev(node.parameters.end());

		for(auto&& it = node.parameters.begin(); it != last_parameter; ++it)
		{
			print_tabs();
			(*it)->admit(*this);
			o << ",\n";
		}

		print_tabs();
		(*last_parameter)->admit(*this);
		o << '\n';

		pop_tab();

		print_tabs();
		o << ')';
		o << ' ';
	}

	node.instance_identifier->admit(*this);

	if(!node.connections.empty())
	{
		o << " (\n";

		push_tab();

		auto&& last_connection = std::prev(node.connections.end());

		for(auto&& it = node.connections.begin(); it != last_connection; ++it)
		{
			print_tabs();
			(*it)->admit(*this);
			o << ",\n";
		}

		print_tabs();
		(*last_connection)->admit(*this);
		o << '\n';

		pop_tab();

		print_tabs();
		o << ");";
	}
	else
		o << "();";
}

void
VerilogWriter::visit(RelogModuleParameterNamed& node)
{
	o << '.';
	node.identifier->admit(*this);
	o << '(';
	node.expr->admit(*this);
	o << ')';
}

void
VerilogWriter::visit(RelogModuleConnectionNamed& node)
{
	o << '.';
	node.identifier->admit(*this);
	o << '(';
	node.expr->admit(*this);
	o << ')';
}

void
VerilogWriter::visit(RelogDelayStatement& node)
{
	o << '#';
	o << '(';
	node.delay->admit(*this);
	o << ')';

	if(node.body.has_value())
	{
		o << ' ';
		o << "begin\n";

		push_tab();

		print_tabs();
		node.body.value()->admit(*this);
		o << '\n';

		pop_tab();

		print_tabs();
		o << "end";
	}
	else
		o << ';';
}

void
VerilogWriter::visit(RelogDeclarationList& node)
{
	node.type->admit(*this);

	o << ' ';

	if(node.range.has_value())
	{
		o << '[';
		node.range.value().first->admit(*this);
		o << ':';
		node.range.value().second->admit(*this);
		o << ']';

		o << ' ';
	}

	auto&& last_declaration = std::prev(node.declarations.end());

	for(auto&& it = node.declarations.begin(); it != last_declaration; ++it)
	{
		(*it)->admit(*this);
		o << ", ";
	}

	(*last_declaration)->admit(*this);

	o << ';';
}

void
VerilogWriter::visit(RelogAssignment& node)
{
	using AssignmentType = RelogAssignment::AssignmentType;

	if(node.assignment_type == AssignmentType::CONTINOUS)
		o << "assign ";

	node.lvalue->admit(*this);

	o << ' ';
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.assignment_type)
	{
		case AssignmentType::CONTINOUS:
			o << '=';
			break;
		case AssignmentType::BLOCKING:
			o << '=';
			break;
		case AssignmentType::NON_BLOCKING:
			o << "<=";
			break;
	}
#pragma GCC diagnostic pop
	o << ' ';

	node.expr->admit(*this);

	o << ';';
}

void
VerilogWriter::visit(RelogLoopAssignment& node)
{
	node.lvalue->admit(*this);

	o << ' ';
	o << '=';
	o << ' ';

	node.expr->admit(*this);
}

void
VerilogWriter::visit(RelogDeclarationAssignment& node)
{
	using AssignmentType = RelogAssignment::AssignmentType;

	node.lvalue->admit(*this);

	o << ' ';
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.assignment_type)
	{
		case AssignmentType::CONTINOUS:
			o << '=';
			break;
		case AssignmentType::BLOCKING:
			o << '=';
			break;
		case AssignmentType::NON_BLOCKING:
			o << "<=";
			break;
	}
#pragma GCC diagnostic pop
	o << ' ';

	node.expr->admit(*this);
}

void
VerilogWriter::visit(RelogModifiedValue& node)
{
	node.modifier->admit(*this);
	o << ' ';
	node.value->admit(*this);
}

void
VerilogWriter::visit(RelogValueModifier& node)
{
	l.critical("Category-only node RelogValueModifier instantiated, aborting");
	std::abort();
}

void
VerilogWriter::visit(RelogValueModifierDelay& node)
{
	o << '#';
	o << '(';
	node.delay->admit(*this);
	o << ')';
}

void
VerilogWriter::visit(RelogValueModifierRepeated& node)
{
	o << "repeat";
	o << '(';
	node.repeat_expr->admit(*this);
	o << ')';

	o << ' ';

	node.modifier->admit(*this);
}

void
VerilogWriter::visit(RelogValueModifierAtEventSpecifierList& node)
{
	o << '@';
	o << '(';

	auto&& last_event = std::prev(node.events.end());

	for(auto&& it = node.events.begin(); it != last_event; ++it)
	{
		(*it)->admit(*this);
		o << ", ";
	}

	(*last_event)->admit(*this);

	o << ')';
}

void
VerilogWriter::visit(RelogUnaryOperator& node)
{
	using OperatorType = RelogUnaryOperator::OperatorType;

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.op_type)
	{
		case OperatorType::PLUS:
			o << '+';
			break;
		case OperatorType::MINUS:
			o << '-';
			break;
		case OperatorType::LOGICAL_NEGATION:
			o << '!';
			break;
		case OperatorType::BITWISE_NEGATION:
			o << '~';
			break;
		case OperatorType::REDUCTION_AND:
			o << '&';
			break;
		case OperatorType::REDUCTION_NAND:
			o << "~&";
			break;
		case OperatorType::REDUCTION_OR:
			o << '|';
			break;
		case OperatorType::REDUCTION_NOR:
			o << "~|";
			break;
		case OperatorType::REDUCTION_XOR:
			o << '^';
			break;
		case OperatorType::REDUCTION_XNOR:
			o << "^~";
			break;
	}
#pragma GCC diagnostic pop

	o << '(';
	node.operand->admit(*this);
	o << ')';
}

void
VerilogWriter::visit(RelogBinaryOperator& node)
{
	using OperatorType = RelogBinaryOperator::OperatorType;

	o << '(';
	node.operand1->admit(*this);
	o << ')';

	o << ' ';
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.op_type)
	{
		case OperatorType::PLUS:
			o << '+';
			break;
		case OperatorType::MINUS:
			o << '-';
			break;
		case OperatorType::MULTIPLY:
			o << '*';
			break;
		case OperatorType::DIVIDE:
			o << '/';
			break;
		case OperatorType::MODULUS:
			o << '%';
			break;
		case OperatorType::EQUALS:
			o << "==";
			break;
		case OperatorType::NOT_EQUALS:
			o << "!=";
			break;
		case OperatorType::LOGICAL_AND:
			o << "&&";
			break;
		case OperatorType::LOGICAL_OR:
			o << "||";
			break;
		case OperatorType::LESS_THAN:
			o << '<';
			break;
		case OperatorType::LESS_THAN_OR_EQ:
			o << "<=";
			break;
		case OperatorType::GREATER_THAN:
			o << '>';
			break;
		case OperatorType::GREATER_THAN_OR_EQ:
			o << ">=";
			break;
		case OperatorType::BITWISE_AND:
			o << '&';
			break;
		case OperatorType::BITWISE_OR:
			o << '|';
			break;
		case OperatorType::BITWISE_XOR:
			o << '^';
			break;
		case OperatorType::BITWISE_XNOR:
			o << "^~";
			break;
		case OperatorType::LOGICAL_SHIFT_RIGHT:
			o << ">>";
			break;
		case OperatorType::LOGICAL_SHIFT_LEFT:
			o << "<<";
			break;
		case OperatorType::ARITHMETIC_SHIFT_RIGHT:
			o << ">>>";
			break;
		case OperatorType::ARITHMETIC_SHIFT_LEFT:
			o << "<<<";
			break;
	}
#pragma GCC diagnostic pop
	o << ' ';

	o << '(';
	node.operand2->admit(*this);
	o << ')';
}

void
VerilogWriter::visit(RelogTernaryConditional& node)
{
	o << '(';
	node.condition->admit(*this);
	o << ") ? (";
	node.if_expr->admit(*this);
	o << ") : (";
	node.else_expr->admit(*this);
	o << ')';
}

void
VerilogWriter::visit(RelogIdentifier& node)
{
	o << node.identifier;
}

void
VerilogWriter::visit(RelogNumberUnsigned& node)
{
	o << node.number;
}

void
VerilogWriter::visit(RelogNumberBased& node)
{
	o << node.bit_count;
	o << '\'';
	o << node.base;
	o << node.number;
}

void
VerilogWriter::visit(RelogNumberReal& node)
{
	o << node.number;
}

void
VerilogWriter::visit(RelogString& node)
{
	// TODO(Gleb Salmanov): escape the symbols that need escaping
	o << "\"" << node.string << "\"";
}
#pragma GCC diagnostic pop

} // namespace relog::pipeline::tidy
