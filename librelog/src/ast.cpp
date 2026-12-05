#include "librelog/ast.hxx"

#include <cassert>

namespace librelog::ast
{

std::shared_ptr<IRelogNode> shared_nullptr = nullptr;

void
RelogPrintVisitor::print_tabs()
{
	for(unsigned int i = 0; i < tab_level; i++)
		printf("\t");
}

void
RelogPrintVisitor::visit(RelogModuleDeclaration& node)
{
	print_tabs();
	printf("RelogModuleDeclaration\n");

	tab_level++;

	node.identifier->admit(*this);
	for(auto&& parameter : node.parameters)
		parameter->admit(*this);
	for(auto&& connection : node.connections)
		connection->admit(*this);

	tab_level--;
}

void
RelogPrintVisitor::visit(RelogModuleDefinition& node)
{
	print_tabs();
	printf("RelogModuleDefinition\n");

	tab_level++;

	node.identifier->admit(*this);
	for(auto&& parameter : node.parameters)
		parameter->admit(*this);
	for(auto&& connection : node.connections)
		connection->admit(*this);
	node.body->admit(*this);

	tab_level--;
}

void
RelogPrintVisitor::visit(RelogModuleParameterDeclaration& node)
{
	print_tabs();
	printf("RelogModuleParameterDeclaration\n");

	tab_level++;

	node.identifier->admit(*this);
	node.default_expr->admit(*this);

	tab_level--;
}

void
RelogPrintVisitor::visit(RelogModuleConnectionDeclaration& node)
{
	print_tabs();
	printf("RelogModuleConnectionDeclaration\n");

	tab_level++;

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.direction)
	{
		case RelogModuleConnectionDeclaration::ConnectionDirection::INPUT:
			print_tabs();
			printf("INPUT\n");
			break;
		case RelogModuleConnectionDeclaration::ConnectionDirection::OUTPUT:
			print_tabs();
			printf("OUTPUT\n");
			break;
		case RelogModuleConnectionDeclaration::ConnectionDirection::INOUT:
			print_tabs();
			printf("INOUT\n");
			break;
	}
#pragma GCC diagnostic pop
	node.type->admit(*this);
	if(node.range.has_value())
	{
		node.range.value().first->admit(*this);
		node.range.value().second->admit(*this);
	}
	node.identifier->admit(*this);

	tab_level--;
}

void
RelogPrintVisitor::visit(RelogStatementList& node)
{
	print_tabs();
	printf("RelogStatementList\n");

	tab_level++;

	for(auto&& statement : node.statements)
		statement->admit(*this);

	tab_level--;
}

void
RelogPrintVisitor::visit(RelogTopLevelStatementList& node)
{
	print_tabs();
	printf("RelogTopLevelStatementList\n");

	tab_level++;

	for(auto&& statement : node.statements)
		statement->admit(*this);

	tab_level--;
}

void
RelogPrintVisitor::visit(RelogIfConditional& node)
{
	print_tabs();
	printf("RelogIfConditional\n");

	tab_level++;

	node.condition->admit(*this);
	node.if_body->admit(*this);
	node.else_body->admit(*this);

	tab_level--;
}

void
RelogPrintVisitor::visit(RelogSwitchConditional& node)
{
	print_tabs();
	printf("RelogSwitchConditional\n");

	tab_level++;

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.switch_type)
	{
		case RelogSwitchConditional::SwitchType::SWITCH:
			print_tabs();
			printf("SWITCH\n");
			break;
		case RelogSwitchConditional::SwitchType::ZSWITCH:
			print_tabs();
			printf("ZSWITCH\n");
			break;
		case RelogSwitchConditional::SwitchType::XSWITCH:
			print_tabs();
			printf("XSWITCH\n");
			break;
	}
#pragma GCC diagnostic pop
	node.switch_expr->admit(*this);
	for(auto&& case_st : node.cases)
		case_st->admit(*this);

	tab_level--;
}

void
RelogPrintVisitor::visit(RelogSwitchCase& node)
{
	print_tabs();
	printf("RelogSwitchCase\n");

	tab_level++;

	for(auto&& condition : node.conditions)
		condition->admit(*this);
	node.body->admit(*this);

	tab_level--;
}

void
RelogPrintVisitor::visit(RelogWhileLoop& node)
{
	print_tabs();
	printf("RelogWhileLoop\n");

	tab_level++;

	print_tabs();
	printf("is_do_while: %s\n", node.is_do_while ? "TRUE" : "FALSE");
	node.condition->admit(*this);
	node.body->admit(*this);

	tab_level--;
}

void
RelogPrintVisitor::visit(RelogForLoop& node)
{
	print_tabs();
	printf("RelogForLoop\n");

	tab_level++;

	node.intial_assingment->admit(*this);
	node.condition->admit(*this);
	node.repeating_assignment->admit(*this);
	node.body->admit(*this);

	tab_level--;
}

void
RelogPrintVisitor::visit(RelogAtEvent& node)
{
	print_tabs();
	printf("RelogAtEvent\n");

	tab_level++;

	for(auto&& event : node.events)
		event->admit(*this);

	tab_level--;
}

void
RelogPrintVisitor::visit(RelogAtEvery& node)
{
	print_tabs();
	printf("RelogAtEvery\n");

	tab_level++;

	for(auto&& event : node.events)
		event->admit(*this);
	node.body->admit(*this);

	tab_level--;
}

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
void
RelogPrintVisitor::visit(RelogAtEventSpecifier& node)
{
	print_tabs();
	printf("RelogAtEventSpecifier\n");
}
#pragma GCC diagnostic pop

void
RelogPrintVisitor::visit(RelogAtEventSpecifierSignal& node)
{
	print_tabs();
	printf("RelogAtEventSpecifierSignal\n");

	tab_level++;

	node.signal->admit(*this);

	tab_level--;
}

void
RelogPrintVisitor::visit(RelogAtEventSpecifierSignalEdge& node)
{
	print_tabs();
	printf("RelogAtEventSpecifierSignalEdge\n");

	tab_level++;

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.edge_type)
	{
		case RelogAtEventSpecifierSignalEdge::EdgeType::RISE:
			print_tabs();
			printf("RISE\n");
			break;
		case RelogAtEventSpecifierSignalEdge::EdgeType::FALL:
			print_tabs();
			printf("FALL\n");
			break;
		case RelogAtEventSpecifierSignalEdge::EdgeType::EDGE_01:
			print_tabs();
			printf("EDGE_01\n");
			break;
		case RelogAtEventSpecifierSignalEdge::EdgeType::EDGE_10:
			print_tabs();
			printf("EDGE_10\n");
			break;
		case RelogAtEventSpecifierSignalEdge::EdgeType::EDGE_0x:
			print_tabs();
			printf("EDGE_0x\n");
			break;
		case RelogAtEventSpecifierSignalEdge::EdgeType::EDGE_1x:
			print_tabs();
			printf("EDGE_1x\n");
			break;
		case RelogAtEventSpecifierSignalEdge::EdgeType::EDGE_x1:
			print_tabs();
			printf("EDGE_x1\n");
			break;
		case RelogAtEventSpecifierSignalEdge::EdgeType::EDGE_x0:
			print_tabs();
			printf("EDGE_x0\n");
			break;
		case RelogAtEventSpecifierSignalEdge::EdgeType::EDGE_UNK:
			print_tabs();
			printf("EDGE_UNK\n");
			break;
	}
#pragma GCC diagnostic pop
	node.signal->admit(*this);

	tab_level--;
}

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
void
RelogPrintVisitor::visit(RelogAtEventSpecifierInit& node)
{
	print_tabs();
	printf("RelogAtEventSpecifierInit\n");
}
#pragma GCC diagnostic pop

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
void
RelogPrintVisitor::visit(RelogAtEventSpecifierAuto& node)
{
	print_tabs();
	printf("RelogAtEventSpecifierAuto\n");
}
#pragma GCC diagnostic pop

void
RelogPrintVisitor::visit(RelogRepeat& node)
{
	print_tabs();
	printf("RelogRepeat\n");

	tab_level++;

	node.repeat_expr->admit(*this);
	node.body->admit(*this);

	tab_level--;
}

void
RelogPrintVisitor::visit(RelogGenerate& node)
{
	print_tabs();
	printf("RelogGenerate\n");

	tab_level++;

	node.genvar->admit(*this);
	node.body->admit(*this);

	tab_level--;
}

void
RelogPrintVisitor::visit(RelogModuleInstantiation& node)
{
	print_tabs();
	printf("RelogModuleInstantiation\n");

	tab_level++;

	node.module_identifier->admit(*this);
	node.instance_identifier->admit(*this);
	for(auto&& parameter : node.parameters)
		parameter->admit(*this);
	for(auto&& connection : node.connections)
		connection->admit(*this);

	tab_level--;
}

void
RelogPrintVisitor::visit(RelogModuleParameterNamed& node)
{
	print_tabs();
	printf("RelogModuleParameterNamed\n");

	tab_level++;

	node.identifier->admit(*this);
	node.expr->admit(*this);

	tab_level--;
}

void
RelogPrintVisitor::visit(RelogModuleConnectionNamed& node)
{
	print_tabs();
	printf("RelogModuleConnectionNamed\n");

	tab_level++;

	node.identifier->admit(*this);
	node.expr->admit(*this);

	tab_level--;
}

void
RelogPrintVisitor::visit(RelogDelayStatement& node)
{
	print_tabs();
	printf("RelogDelayStatement\n");

	tab_level++;

	node.delay->admit(*this);
	if(node.body.has_value())
		node.body.value()->admit(*this);

	tab_level--;
}

void
RelogPrintVisitor::visit(RelogDeclarationList& node)
{
	print_tabs();
	printf("RelogDeclarationList\n");

	tab_level++;

	node.type->admit(*this);
	if(node.range.has_value())
	{
		node.range.value().first->admit(*this);
		node.range.value().second->admit(*this);
	}
	for(auto&& declaration : node.declarations)
		declaration->admit(*this);

	tab_level--;
}

void
RelogPrintVisitor::visit(RelogAssignment& node)
{
	print_tabs();
	printf("RelogAssignment\n");

	tab_level++;

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.assignment_type)
	{
		case RelogAssignment::AssignmentType::CONTINOUS:
			print_tabs();
			printf("CONTINOUS\n");
			break;
		case RelogAssignment::AssignmentType::BLOCKING:
			print_tabs();
			printf("BLOCKING\n");
			break;
		case RelogAssignment::AssignmentType::NON_BLOCKING:
			print_tabs();
			printf("NON_BLOCKING\n");
			break;
	}
#pragma GCC diagnostic pop
	node.lvalue->admit(*this);
	node.expr->admit(*this);

	tab_level--;
}

void
RelogPrintVisitor::visit(RelogLoopAssignment& node)
{
	print_tabs();
	printf("RelogLoopAssignment\n");

	tab_level++;

	node.lvalue->admit(*this);
	node.expr->admit(*this);

	tab_level--;
}

void
RelogPrintVisitor::visit(RelogDeclarationAssignment& node)
{
	print_tabs();
	printf("RelogDeclarationAssignment\n");

	tab_level++;

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.assignment_type)
	{
		case RelogAssignment::AssignmentType::CONTINOUS:
			print_tabs();
			printf("CONTINOUS\n");
			break;
		case RelogAssignment::AssignmentType::BLOCKING:
			print_tabs();
			printf("BLOCKING\n");
			break;
		case RelogAssignment::AssignmentType::NON_BLOCKING:
			print_tabs();
			printf("NON_BLOCKING\n");
			break;
	}
#pragma GCC diagnostic pop
	node.lvalue->admit(*this);
	node.expr->admit(*this);

	tab_level--;
}

void
RelogPrintVisitor::visit(RelogModifiedValue& node)
{
	print_tabs();
	printf("RelogModifiedValue\n");

	tab_level++;

	node.modifier->admit(*this);
	node.value->admit(*this);

	tab_level--;
}

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
void
RelogPrintVisitor::visit(RelogValueModifier& node)
{
	print_tabs();
	printf("RelogValueModifier\n");
}
#pragma GCC diagnostic pop

void
RelogPrintVisitor::visit(RelogValueModifierDelay& node)
{
	print_tabs();
	printf("RelogValueModifierDelay\n");

	tab_level++;

	node.delay->admit(*this);

	tab_level--;
}

void
RelogPrintVisitor::visit(RelogValueModifierRepeated& node)
{
	print_tabs();
	printf("RelogValueModifierRepeated\n");

	tab_level++;

	node.repeat_expr->admit(*this);
	node.modifier->admit(*this);

	tab_level--;
}

void
RelogPrintVisitor::visit(RelogValueModifierAtEventSpecifierList& node)
{
	print_tabs();
	printf("RelogValueModifierAtEventSpecifierList\n");

	tab_level++;

	for(auto&& event : node.events)
		event->admit(*this);

	tab_level--;
}

void
RelogPrintVisitor::visit(RelogUnaryOperator& node)
{
	print_tabs();
	printf("RelogUnaryOperator\n");

	tab_level++;

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.op_type)
	{
		case RelogUnaryOperator::OperatorType::PLUS:
			print_tabs();
			printf("PLUS\n");
			break;
		case RelogUnaryOperator::OperatorType::MINUS:
			print_tabs();
			printf("MINUS\n");
			break;
		case RelogUnaryOperator::OperatorType::LOGICAL_NEGATION:
			print_tabs();
			printf("LOGICAL_NEGATION\n");
			break;
		case RelogUnaryOperator::OperatorType::BITWISE_NEGATION:
			print_tabs();
			printf("BITWISE_NEGATION\n");
			break;
		case RelogUnaryOperator::OperatorType::REDUCTION_AND:
			print_tabs();
			printf("REDUCTION_AND\n");
			break;
		case RelogUnaryOperator::OperatorType::REDUCTION_NAND:
			print_tabs();
			printf("REDUCTION_NAND\n");
			break;
		case RelogUnaryOperator::OperatorType::REDUCTION_OR:
			print_tabs();
			printf("REDUCTION_OR\n");
			break;
		case RelogUnaryOperator::OperatorType::REDUCTION_NOR:
			print_tabs();
			printf("REDUCTION_NOR\n");
			break;
		case RelogUnaryOperator::OperatorType::REDUCTION_XOR:
			print_tabs();
			printf("REDUCTION_XOR\n");
			break;
		case RelogUnaryOperator::OperatorType::REDUCTION_XNOR:
			print_tabs();
			printf("REDUCTION_XNOR\n");
			break;
	}
#pragma GCC diagnostic pop
	node.operand->admit(*this);

	tab_level--;
}

void
RelogPrintVisitor::visit(RelogBinaryOperator& node)
{
	print_tabs();
	printf("RelogBinaryOperator\n");

	tab_level++;

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.op_type)
	{
		case RelogBinaryOperator::OperatorType::PLUS:
			print_tabs();
			printf("PLUS\n");
			break;
		case RelogBinaryOperator::OperatorType::MINUS:
			print_tabs();
			printf("MINUS\n");
			break;
		case RelogBinaryOperator::OperatorType::MULTIPLY:
			print_tabs();
			printf("MULTIPLY\n");
			break;
		case RelogBinaryOperator::OperatorType::DIVIDE:
			print_tabs();
			printf("DIVIDE\n");
			break;
		case RelogBinaryOperator::OperatorType::MODULUS:
			print_tabs();
			printf("MODULUS\n");
			break;
		case RelogBinaryOperator::OperatorType::EQUALS:
			print_tabs();
			printf("EQUALS\n");
			break;
		case RelogBinaryOperator::OperatorType::NOT_EQUALS:
			print_tabs();
			printf("NOT_EQUALS\n");
			break;
		case RelogBinaryOperator::OperatorType::LOGICAL_AND:
			print_tabs();
			printf("LOGICAL_AND\n");
			break;
		case RelogBinaryOperator::OperatorType::LOGICAL_OR:
			print_tabs();
			printf("LOGICAL_OR\n");
			break;
		case RelogBinaryOperator::OperatorType::LESS_THAN:
			print_tabs();
			printf("LESS_THAN\n");
			break;
		case RelogBinaryOperator::OperatorType::LESS_THAN_OR_EQ:
			print_tabs();
			printf("LESS_THAN_OR_EQ\n");
			break;
		case RelogBinaryOperator::OperatorType::GREATER_THAN:
			print_tabs();
			printf("GREATER_THAN\n");
			break;
		case RelogBinaryOperator::OperatorType::GREATER_THAN_OR_EQ:
			print_tabs();
			printf("GREATER_THAN_OR_EQ\n");
			break;
		case RelogBinaryOperator::OperatorType::BITWISE_AND:
			print_tabs();
			printf("BITWISE_AND\n");
			break;
		case RelogBinaryOperator::OperatorType::BITWISE_OR:
			print_tabs();
			printf("BITWISE_OR\n");
			break;
		case RelogBinaryOperator::OperatorType::BITWISE_XOR:
			print_tabs();
			printf("BITWISE_XOR\n");
			break;
		case RelogBinaryOperator::OperatorType::BITWISE_XNOR:
			print_tabs();
			printf("BITWISE_XNOR\n");
			break;
		case RelogBinaryOperator::OperatorType::LOGICAL_SHIFT_RIGHT:
			print_tabs();
			printf("LOGICAL_SHIFT_RIGHT\n");
			break;
		case RelogBinaryOperator::OperatorType::LOGICAL_SHIFT_LEFT:
			print_tabs();
			printf("LOGICAL_SHIFT_LEFT\n");
			break;
		case RelogBinaryOperator::OperatorType::ARITHMETIC_SHIFT_RIGHT:
			print_tabs();
			printf("ARITHMETIC_SHIFT_RIGHT\n");
			break;
		case RelogBinaryOperator::OperatorType::ARITHMETIC_SHIFT_LEFT:
			print_tabs();
			printf("ARITHMETIC_SHIFT_LEFT\n");
			break;
	}
#pragma GCC diagnostic pop
	node.operand1->admit(*this);
	node.operand2->admit(*this);

	tab_level--;
}

void
RelogPrintVisitor::visit(RelogTernaryConditional& node)
{
	print_tabs();
	printf("RelogTernaryConditional\n");

	tab_level++;

	node.condition->admit(*this);
	node.if_expr->admit(*this);
	node.else_expr->admit(*this);

	tab_level--;
}

void
RelogPrintVisitor::visit(RelogIdentifier& node)
{
	print_tabs();
	printf("RelogIdentifier\n");

	tab_level++;

	print_tabs();
	printf("%s\n", node.identifier.c_str());

	tab_level--;
}

void
RelogPrintVisitor::visit(RelogNumberUnsigned& node)
{
	print_tabs();
	printf("RelogNumberUnsigned\n");

	tab_level++;

	print_tabs();
	printf("%u\n", node.number);

	tab_level--;
}

void
RelogPrintVisitor::visit(RelogNumberBased& node)
{
	print_tabs();
	printf("RelogNumberBased\n");

	tab_level++;

	print_tabs();
	printf("%u'%c%s\n", node.bit_count, node.base, node.number.c_str());

	tab_level--;
}

void
RelogPrintVisitor::visit(RelogNumberReal& node)
{
	print_tabs();
	printf("RelogNumberReal\n");

	tab_level++;

	print_tabs();
	printf("%lf\n", node.number);

	tab_level--;
}

void
RelogPrintVisitor::visit(RelogString& node)
{
	print_tabs();
	printf("RelogString\n");

	tab_level++;

	print_tabs();
	printf("%s\n", node.string.c_str());

	tab_level--;
}

// clang-format off
RelogLinkVisitor::RelogLinkVisitor(
	std::shared_ptr<IRelogNode> root_
) :
	root(root_)
// clang-format on
{
	link_stack.push_front(root);
}

void
RelogLinkVisitor::link_root(IRelogNode& node)
{
	assert(link_stack.size() == 1);

	node.parent_ptr = shared_nullptr;
	node.self_ptr = root;
}

void
RelogLinkVisitor::link(IRelogNode& node)
{
	assert(link_stack.size() >= 2);

	node.parent_ptr = link_stack.at(1);
	node.self_ptr = link_stack.at(0);
}

void
RelogLinkVisitor::push_stack_and_visit(std::shared_ptr<IRelogNode>& node)
{
	link_stack.push_front(std::shared_ptr{node});
	node->admit(*this);
}

inline void
RelogLinkVisitor::pop_stack()
{
	link_stack.pop_front();
}

void
RelogLinkVisitor::visit(RelogModuleDeclaration& node)
{
	link(node);

	push_stack_and_visit(node.identifier);
	for(auto&& parameter : node.parameters)
		push_stack_and_visit(parameter);
	for(auto&& connection : node.connections)
		push_stack_and_visit(connection);

	pop_stack();
}

void
RelogLinkVisitor::visit(RelogModuleDefinition& node)
{
	link(node);

	push_stack_and_visit(node.identifier);
	for(auto&& parameter : node.parameters)
		push_stack_and_visit(parameter);
	for(auto&& connection : node.connections)
		push_stack_and_visit(connection);
	push_stack_and_visit(node.body);

	pop_stack();
}

void
RelogLinkVisitor::visit(RelogModuleParameterDeclaration& node)
{
	link(node);

	push_stack_and_visit(node.identifier);
	push_stack_and_visit(node.default_expr);

	pop_stack();
}

void
RelogLinkVisitor::visit(RelogModuleConnectionDeclaration& node)
{
	link(node);

	push_stack_and_visit(node.type);
	if(node.range.has_value())
	{
		push_stack_and_visit(node.range.value().first);
		push_stack_and_visit(node.range.value().second);
	}
	push_stack_and_visit(node.identifier);

	pop_stack();
}

void
RelogLinkVisitor::visit(RelogStatementList& node)
{
	link(node);

	for(auto&& statement : node.statements)
		push_stack_and_visit(statement);

	pop_stack();
}

void
RelogLinkVisitor::visit(RelogTopLevelStatementList& node)
{
	link_root(node);

	for(auto&& statement : node.statements)
		push_stack_and_visit(statement);
}

void
RelogLinkVisitor::visit(RelogIfConditional& node)
{
	link(node);

	push_stack_and_visit(node.condition);
	push_stack_and_visit(node.if_body);
	push_stack_and_visit(node.else_body);

	pop_stack();
}

void
RelogLinkVisitor::visit(RelogSwitchConditional& node)
{
	link(node);

	push_stack_and_visit(node.switch_expr);
	for(auto&& case_stmt : node.cases)
		push_stack_and_visit(case_stmt);

	pop_stack();
}

void
RelogLinkVisitor::visit(RelogSwitchCase& node)
{
	link(node);

	for(auto&& condition : node.conditions)
		push_stack_and_visit(condition);
	push_stack_and_visit(node.body);

	pop_stack();
}

void
RelogLinkVisitor::visit(RelogWhileLoop& node)
{
	link(node);

	push_stack_and_visit(node.condition);
	push_stack_and_visit(node.body);

	pop_stack();
}

void
RelogLinkVisitor::visit(RelogForLoop& node)
{
	link(node);

	push_stack_and_visit(node.intial_assingment);
	push_stack_and_visit(node.condition);
	push_stack_and_visit(node.repeating_assignment);
	push_stack_and_visit(node.body);

	pop_stack();
}

void
RelogLinkVisitor::visit(RelogAtEvent& node)
{
	link(node);

	for(auto&& event : node.events)
		push_stack_and_visit(event);

	pop_stack();
}

void
RelogLinkVisitor::visit(RelogAtEvery& node)
{
	link(node);

	for(auto&& event : node.events)
		push_stack_and_visit(event);
	push_stack_and_visit(node.body);

	pop_stack();
}

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wsuggest-attribute=noreturn"
void
RelogLinkVisitor::visit(RelogAtEventSpecifier& node)
{
	std::abort(); // Nodes of this type will not be instanced

	link(node);

	pop_stack();
}
#pragma GCC diagnostic pop

void
RelogLinkVisitor::visit(RelogAtEventSpecifierSignal& node)
{
	link(node);

	push_stack_and_visit(node.signal);

	pop_stack();
}

void
RelogLinkVisitor::visit(RelogAtEventSpecifierSignalEdge& node)
{
	link(node);

	push_stack_and_visit(node.signal);

	pop_stack();
}

void
RelogLinkVisitor::visit(RelogAtEventSpecifierInit& node)
{
	link(node);

	pop_stack();
}

void
RelogLinkVisitor::visit(RelogAtEventSpecifierAuto& node)
{
	link(node);

	pop_stack();
}

void
RelogLinkVisitor::visit(RelogRepeat& node)
{
	link(node);

	push_stack_and_visit(node.repeat_expr);
	push_stack_and_visit(node.body);

	pop_stack();
}

void
RelogLinkVisitor::visit(RelogGenerate& node)
{
	link(node);

	push_stack_and_visit(node.genvar);
	push_stack_and_visit(node.body);

	pop_stack();
}

void
RelogLinkVisitor::visit(RelogModuleInstantiation& node)
{
	link(node);

	push_stack_and_visit(node.module_identifier);
	push_stack_and_visit(node.instance_identifier);
	for(auto&& parameter : node.parameters)
		push_stack_and_visit(parameter);
	for(auto&& connection : node.connections)
		push_stack_and_visit(connection);

	pop_stack();
}

void
RelogLinkVisitor::visit(RelogModuleParameterNamed& node)
{
	link(node);

	push_stack_and_visit(node.identifier);
	push_stack_and_visit(node.expr);

	pop_stack();
}

void
RelogLinkVisitor::visit(RelogModuleConnectionNamed& node)
{
	link(node);

	push_stack_and_visit(node.identifier);
	push_stack_and_visit(node.expr);

	pop_stack();
}

void
RelogLinkVisitor::visit(RelogDelayStatement& node)
{
	link(node);

	push_stack_and_visit(node.delay);
	if(node.body.has_value())
		push_stack_and_visit(node.body.value());

	pop_stack();
}

void
RelogLinkVisitor::visit(RelogDeclarationList& node)
{
	link(node);

	push_stack_and_visit(node.type);
	if(node.range.has_value())
	{
		push_stack_and_visit(node.range.value().first);
		push_stack_and_visit(node.range.value().second);
	}
	for(auto&& declaration : node.declarations)
		push_stack_and_visit(declaration);

	pop_stack();
}

void
RelogLinkVisitor::visit(RelogAssignment& node)
{
	link(node);

	push_stack_and_visit(node.lvalue);
	push_stack_and_visit(node.expr);

	pop_stack();
}

void
RelogLinkVisitor::visit(RelogLoopAssignment& node)
{
	link(node);

	push_stack_and_visit(node.lvalue);
	push_stack_and_visit(node.expr);

	pop_stack();
}

void
RelogLinkVisitor::visit(RelogDeclarationAssignment& node)
{
	link(node);

	push_stack_and_visit(node.lvalue);
	push_stack_and_visit(node.expr);

	pop_stack();
}

void
RelogLinkVisitor::visit(RelogModifiedValue& node)
{
	link(node);

	push_stack_and_visit(node.modifier);
	push_stack_and_visit(node.value);

	pop_stack();
}

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wsuggest-attribute=noreturn"
void
RelogLinkVisitor::visit(RelogValueModifier& node)
{
	std::abort(); // Nodes of this type will not be instanced

	link(node);

	pop_stack();
}
#pragma GCC diagnostic pop

void
RelogLinkVisitor::visit(RelogValueModifierDelay& node)
{
	link(node);

	push_stack_and_visit(node.delay);

	pop_stack();
}

void
RelogLinkVisitor::visit(RelogValueModifierRepeated& node)
{
	link(node);

	push_stack_and_visit(node.repeat_expr);
	push_stack_and_visit(node.modifier);

	pop_stack();
}

void
RelogLinkVisitor::visit(RelogValueModifierAtEventSpecifierList& node)
{
	link(node);

	for(auto&& event : node.events)
		push_stack_and_visit(event);

	pop_stack();
}

void
RelogLinkVisitor::visit(RelogUnaryOperator& node)
{
	link(node);

	push_stack_and_visit(node.operand);

	pop_stack();
}

void
RelogLinkVisitor::visit(RelogBinaryOperator& node)
{
	link(node);

	push_stack_and_visit(node.operand1);
	push_stack_and_visit(node.operand2);

	pop_stack();
}

void
RelogLinkVisitor::visit(RelogTernaryConditional& node)
{
	link(node);

	push_stack_and_visit(node.condition);
	push_stack_and_visit(node.if_expr);
	push_stack_and_visit(node.else_expr);

	pop_stack();
}

void
RelogLinkVisitor::visit(RelogIdentifier& node)
{
	link(node);

	pop_stack();
}

void
RelogLinkVisitor::visit(RelogNumberUnsigned& node)
{
	link(node);

	pop_stack();
}

void
RelogLinkVisitor::visit(RelogNumberBased& node)
{
	link(node);

	pop_stack();
}

void
RelogLinkVisitor::visit(RelogNumberReal& node)
{
	link(node);

	pop_stack();
}

void
RelogLinkVisitor::visit(RelogString& node)
{
	link(node);

	pop_stack();
}

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(IRelogNode);

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogModuleDeclaration);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogModuleDeclaration);

// clang-format off
RelogModuleDeclaration::RelogModuleDeclaration(
	std::shared_ptr<IRelogNode> identifier_,
	std::vector<std::shared_ptr<IRelogNode>> parameters_,
	std::vector<std::shared_ptr<IRelogNode>> connections_
) :
	identifier(identifier_),
	parameters(parameters_),
	connections(connections_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogModuleDefinition);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogModuleDefinition);

// clang-format off
RelogModuleDefinition::RelogModuleDefinition(
	std::shared_ptr<IRelogNode> identifier_,
	std::vector<std::shared_ptr<IRelogNode>> parameters_,
	std::vector<std::shared_ptr<IRelogNode>> connections_,
	std::shared_ptr<IRelogNode> body_
) :
	identifier(identifier_),
	parameters(parameters_),
	connections(connections_),
	body(body_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogModuleParameterDeclaration);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogModuleParameterDeclaration);

// clang-format off
RelogModuleParameterDeclaration::RelogModuleParameterDeclaration(
	std::shared_ptr<IRelogNode> identifier_,
	std::shared_ptr<IRelogNode> default_expr_
) :
	identifier(identifier_),
	default_expr(default_expr_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogModuleConnectionDeclaration);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogModuleConnectionDeclaration);

// clang-format off
RelogModuleConnectionDeclaration::RelogModuleConnectionDeclaration(
	ConnectionDirection direction_,
	std::shared_ptr<IRelogNode> type_,
	std::optional<std::pair<std::shared_ptr<IRelogNode>, std::shared_ptr<IRelogNode>>> range_,
	std::shared_ptr<IRelogNode> identifier_
) :
	direction(direction_),
	type(type_),
	range(range_),
	identifier(identifier_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogStatementList);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogStatementList);

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogTopLevelStatementList);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogTopLevelStatementList);

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogIfConditional);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogIfConditional);

// clang-format off
RelogIfConditional::RelogIfConditional(
	std::shared_ptr<IRelogNode> condition_
) :
	condition(condition_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogSwitchConditional);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogSwitchConditional);

// clang-format off
RelogSwitchConditional::RelogSwitchConditional(
	SwitchType switch_type_,
	std::shared_ptr<IRelogNode> switch_expr_
) :
	switch_type(switch_type_),
	switch_expr(switch_expr_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogSwitchCase);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogSwitchCase);

// clang-format off
RelogSwitchCase::RelogSwitchCase(
	std::vector<std::shared_ptr<IRelogNode>> conditions_
) :
	conditions(conditions_)
// clang-format on
{
}

RelogSwitchCase::RelogSwitchCase() {}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogWhileLoop);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogWhileLoop);

// clang-format off
RelogWhileLoop::RelogWhileLoop(
	std::shared_ptr<IRelogNode> condition_
) :
	condition(condition_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogForLoop);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogForLoop);

// clang-format off
RelogForLoop::RelogForLoop(
	std::shared_ptr<IRelogNode> intial_assingment_,
	std::shared_ptr<IRelogNode> condition_,
	std::shared_ptr<IRelogNode> repeating_assignment_
) :
	intial_assingment(intial_assingment_),
	condition(condition_),
	repeating_assignment(repeating_assignment_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogAtEvent);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogAtEvent);

// clang-format off
RelogAtEvent::RelogAtEvent(
	std::vector<std::shared_ptr<IRelogNode>> events_
) :
	events(events_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogAtEvery);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogAtEvery);

// clang-format off
RelogAtEvery::RelogAtEvery(
	std::vector<std::shared_ptr<IRelogNode>> events_,
	std::shared_ptr<IRelogNode> body_
) :
	events(events_),
	body(body_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogAtEventSpecifier);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogAtEventSpecifier);

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogAtEventSpecifierSignal);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogAtEventSpecifierSignal);

// clang-format off
RelogAtEventSpecifierSignal::RelogAtEventSpecifierSignal(
	std::shared_ptr<IRelogNode> signal_
) :
	signal(signal_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogAtEventSpecifierSignalEdge);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogAtEventSpecifierSignalEdge);

// clang-format off
RelogAtEventSpecifierSignalEdge::RelogAtEventSpecifierSignalEdge(
	EdgeType edge_type_,
	std::shared_ptr<IRelogNode> signal_
) :
	RelogAtEventSpecifierSignal(signal_),
	edge_type(edge_type_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogAtEventSpecifierInit);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogAtEventSpecifierInit);

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogAtEventSpecifierAuto);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogAtEventSpecifierAuto);

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogRepeat);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogRepeat);

// clang-format off
RelogRepeat::RelogRepeat(
	std::shared_ptr<IRelogNode> repeat_expr_
) :
	repeat_expr(repeat_expr_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogGenerate);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogGenerate);

// clang-format off
RelogGenerate::RelogGenerate(
	std::shared_ptr<IRelogNode> genvar_
) :
	genvar(genvar_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogModuleInstantiation);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogModuleInstantiation);

// clang-format off
RelogModuleInstantiation::RelogModuleInstantiation(
	std::shared_ptr<IRelogNode> module_identifier_,
	std::shared_ptr<IRelogNode> instance_identifier_,
	std::vector<std::shared_ptr<IRelogNode>> parameters_,
	std::vector<std::shared_ptr<IRelogNode>> connections_
) :
	module_identifier(module_identifier_),
	instance_identifier(instance_identifier_),
	parameters(parameters_),
	connections(connections_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogModuleParameterNamed);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogModuleParameterNamed);

// clang-format off
RelogModuleParameterNamed::RelogModuleParameterNamed(
	std::shared_ptr<IRelogNode> identifier_,
	std::shared_ptr<IRelogNode> expr_
) :
	identifier(identifier_),
	expr(expr_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogModuleConnectionNamed);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogModuleConnectionNamed);

// clang-format off
RelogModuleConnectionNamed::RelogModuleConnectionNamed(
	std::shared_ptr<IRelogNode> identifier_,
	std::shared_ptr<IRelogNode> expr_
) :
	identifier(identifier_),
	expr(expr_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogDelayStatement);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogDelayStatement);

// clang-format off
RelogDelayStatement::RelogDelayStatement(
	std::shared_ptr<IRelogNode> delay_,
	std::optional<std::shared_ptr<IRelogNode>> body_
) :
	delay(delay_),
	body(body_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogDeclarationList);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogDeclarationList);

// clang-format off
RelogDeclarationList::RelogDeclarationList(
	std::shared_ptr<IRelogNode> type_,
	std::optional<
		std::pair<
			std::shared_ptr<IRelogNode>,
			std::shared_ptr<IRelogNode>
		>
	> range_,
	std::vector<std::shared_ptr<IRelogNode>> declarations_
) :
	type(type_),
	range(range_),
	declarations(declarations_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogAssignment);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogAssignment);

// clang-format off
RelogAssignment::RelogAssignment(
	AssignmentType assignment_type_,
	std::shared_ptr<IRelogNode> lvalue_,
	std::shared_ptr<IRelogNode> expr_
) :
	assignment_type(assignment_type_),
	lvalue(lvalue_),
	expr(expr_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogLoopAssignment);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogLoopAssignment);

// clang-format off
RelogLoopAssignment::RelogLoopAssignment(
	std::shared_ptr<IRelogNode> lvalue_,
	std::shared_ptr<IRelogNode> expr_
) :
	RelogAssignment(
		AssignmentType::BLOCKING,
		lvalue_,
		expr_
	)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogDeclarationAssignment);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogDeclarationAssignment);

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogModifiedValue);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogModifiedValue);

// clang-format off
RelogModifiedValue::RelogModifiedValue(
	std::shared_ptr<IRelogNode> modifier_,
	std::shared_ptr<IRelogNode> value_
) :
	modifier(modifier_),
	value(value_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogValueModifier);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogValueModifier);

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogValueModifierDelay);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogValueModifierDelay);

// clang-format off
RelogValueModifierDelay::RelogValueModifierDelay(
	std::shared_ptr<IRelogNode> delay_
) :
	delay(delay_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogValueModifierRepeated);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogValueModifierRepeated);

// clang-format off
RelogValueModifierRepeated::RelogValueModifierRepeated(
	std::shared_ptr<IRelogNode> repeat_expr_,
	std::shared_ptr<IRelogNode> modifier_
) :
	repeat_expr(repeat_expr_),
	modifier(modifier_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogValueModifierAtEventSpecifierList);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogValueModifierAtEventSpecifierList);

// clang-format off
RelogValueModifierAtEventSpecifierList::RelogValueModifierAtEventSpecifierList(
	std::vector<std::shared_ptr<IRelogNode>> events_
) :
	events(events_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogUnaryOperator);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogUnaryOperator);

// clang-format off
RelogUnaryOperator::RelogUnaryOperator(
	OperatorType op_type_,
	std::shared_ptr<IRelogNode> operand_
) :
	op_type(op_type_),
	operand(operand_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogBinaryOperator);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogBinaryOperator);

// clang-format off
RelogBinaryOperator::RelogBinaryOperator(
	OperatorType op_type_,
	std::shared_ptr<IRelogNode> operand1_,
	std::shared_ptr<IRelogNode> operand2_
) :
	op_type(op_type_),
	operand1(operand1_),
	operand2(operand2_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogTernaryConditional);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogTernaryConditional);

// clang-format off
RelogTernaryConditional::RelogTernaryConditional(
	std::shared_ptr<IRelogNode> condition_,
	std::shared_ptr<IRelogNode> if_expr_,
	std::shared_ptr<IRelogNode> else_expr_
) :
	condition(condition_),
	if_expr(if_expr_),
	else_expr(else_expr_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogIdentifier);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogIdentifier);

// clang-format off
RelogIdentifier::RelogIdentifier(
	std::string identifier_
) :
	identifier(identifier_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogNumberUnsigned);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogNumberUnsigned);

// clang-format off
RelogNumberUnsigned::RelogNumberUnsigned(
	unsigned int number_
) :
	number(number_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogNumberBased);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogNumberBased);

// clang-format off
RelogNumberBased::RelogNumberBased(
	unsigned int bit_count_,
	char base_,
	std::string number_
) :
	bit_count(bit_count_),
	base(base_),
	number(number_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogNumberReal);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogNumberReal);

// clang-format off
RelogNumberReal::RelogNumberReal(
	double number_
) :
	number(number_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogString);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogString);

// clang-format off
RelogString::RelogString(
	std::string string_
) :
	string(string_)
// clang-format on
{
}

} // namespace librelog::ast
