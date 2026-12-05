#pragma once

#include "ast.h"

#include <deque>
#include <memory>
#include <optional>
#include <vector>

// clang-format off
#define LIBRELOG_AST_VISITOR_VISIT_BOILERPLATE \
public: \
	void visit(librelog::ast::RelogModuleDeclaration& node) override; \
	\
	void visit(librelog::ast::RelogModuleDefinition& node) override; \
	\
	void visit(librelog::ast::RelogModuleParameterDeclaration& node) override; \
	\
	void visit(librelog::ast::RelogModuleConnectionDeclaration& node) override; \
	\
	void visit(librelog::ast::RelogStatementList& node) override; \
	\
	void visit(librelog::ast::RelogTopLevelStatementList& node) override; \
	\
	void visit(librelog::ast::RelogIfConditional& node) override; \
	\
	void visit(librelog::ast::RelogSwitchConditional& node) override; \
	\
	void visit(librelog::ast::RelogSwitchCase& node) override; \
	\
	void visit(librelog::ast::RelogWhileLoop& node) override; \
	\
	void visit(librelog::ast::RelogForLoop& node) override; \
	\
	void visit(librelog::ast::RelogAtEvent& node) override; \
	\
	void visit(librelog::ast::RelogAtEvery& node) override; \
	\
	void visit(librelog::ast::RelogAtEventSpecifier& node) override; \
	\
	void visit(librelog::ast::RelogAtEventSpecifierSignal& node) override; \
	\
	void visit(librelog::ast::RelogAtEventSpecifierSignalEdge& node) override; \
	\
	void visit(librelog::ast::RelogAtEventSpecifierInit& node) override; \
	\
	void visit(librelog::ast::RelogAtEventSpecifierAuto& node) override; \
	\
	void visit(librelog::ast::RelogRepeat& node) override; \
	\
	void visit(librelog::ast::RelogGenerate& node) override; \
	\
	void visit(librelog::ast::RelogModuleInstantiation& node) override; \
	\
	void visit(librelog::ast::RelogModuleParameterNamed& node) override; \
	\
	void visit(librelog::ast::RelogModuleConnectionNamed& node) override; \
	\
	void visit(librelog::ast::RelogDelayStatement& node) override; \
	\
	void visit(librelog::ast::RelogDeclarationList& node) override; \
	\
	void visit(librelog::ast::RelogAssignment& node) override; \
	\
	void visit(librelog::ast::RelogLoopAssignment& node) override; \
	\
	void visit(librelog::ast::RelogDeclarationAssignment& node) override; \
	\
	void visit(librelog::ast::RelogModifiedValue& node) override; \
	\
	void visit(librelog::ast::RelogValueModifier& node) override; \
	\
	void visit(librelog::ast::RelogValueModifierDelay& node) override; \
	\
	void visit(librelog::ast::RelogValueModifierRepeated& node) override; \
	\
	void visit(librelog::ast::RelogValueModifierAtEventSpecifierList& node) override; \
	\
	void visit(librelog::ast::RelogUnaryOperator& node) override; \
	\
	void visit(librelog::ast::RelogBinaryOperator& node) override; \
	\
	void visit(librelog::ast::RelogTernaryConditional& node) override; \
	\
	void visit(librelog::ast::RelogIdentifier& node) override; \
	\
	void visit(librelog::ast::RelogNumberUnsigned& node) override; \
	\
	void visit(librelog::ast::RelogNumberBased& node) override; \
	\
	void visit(librelog::ast::RelogNumberReal& node) override; \
	\
	void visit(librelog::ast::RelogString& node) override;

#define LIBRELOG_AST_NODE_ADMIT_BOILERPLATE \
public: \
	void admit(librelog::ast::IRelogVisitor& visitor) override;

#define LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE \
public: \
	librelog::ast::RelogNodeType get_type() const override;

#define LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(TYPE) \
void \
librelog::ast::TYPE::admit(librelog::ast::IRelogVisitor& visitor) \
{ \
	visitor.visit(*this); \
}

#define LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(TYPE) \
librelog::ast::RelogNodeType \
librelog::ast::TYPE::get_type() const \
{ \
	return librelog::ast::RelogNodeType::Type_##TYPE; \
}
// clang-format on

namespace librelog::ast
{

extern std::shared_ptr<IRelogNode> shared_nullptr;

template<typename T>
using temp_ptr = std::unique_ptr<T, decltype([](T*) {})>;

struct IRelogNode
{
	public:
		std::weak_ptr<IRelogNode> parent_ptr;
		std::weak_ptr<IRelogNode> self_ptr;

	public:
		virtual ~IRelogNode() = default;

		virtual void admit(IRelogVisitor& visitor) = 0;

		virtual RelogNodeType get_type() const;

	protected:
		IRelogNode() = default;
		// root node type, do not construct
};

struct IRelogVisitor
{
	public:
		virtual ~IRelogVisitor() = default;

		virtual void visit(RelogModuleDeclaration& node) = 0;

		virtual void visit(RelogModuleDefinition& node) = 0;

		virtual void visit(RelogModuleParameterDeclaration& node) = 0;

		virtual void visit(RelogModuleConnectionDeclaration& node) = 0;

		virtual void visit(RelogStatementList& node) = 0;

		virtual void visit(RelogTopLevelStatementList& node) = 0;

		virtual void visit(RelogIfConditional& node) = 0;

		virtual void visit(RelogSwitchConditional& node) = 0;

		virtual void visit(RelogSwitchCase& node) = 0;

		virtual void visit(RelogWhileLoop& node) = 0;

		virtual void visit(RelogForLoop& node) = 0;

		virtual void visit(RelogAtEvent& node) = 0;

		virtual void visit(RelogAtEvery& node) = 0;

		virtual void visit(RelogAtEventSpecifier& node) = 0;

		virtual void visit(RelogAtEventSpecifierSignal& node) = 0;

		virtual void visit(RelogAtEventSpecifierSignalEdge& node) = 0;

		virtual void visit(RelogAtEventSpecifierInit& node) = 0;

		virtual void visit(RelogAtEventSpecifierAuto& node) = 0;

		virtual void visit(RelogRepeat& node) = 0;

		virtual void visit(RelogGenerate& node) = 0;

		virtual void visit(RelogModuleInstantiation& node) = 0;

		virtual void visit(RelogModuleParameterNamed& node) = 0;

		virtual void visit(RelogModuleConnectionNamed& node) = 0;

		virtual void visit(RelogDelayStatement& node) = 0;

		virtual void visit(RelogDeclarationList& node) = 0;

		virtual void visit(RelogAssignment& node) = 0;

		virtual void visit(RelogLoopAssignment& node) = 0;

		virtual void visit(RelogDeclarationAssignment& node) = 0;

		virtual void visit(RelogModifiedValue& node) = 0;

		virtual void visit(RelogValueModifier& node) = 0;

		virtual void visit(RelogValueModifierDelay& node) = 0;

		virtual void visit(RelogValueModifierRepeated& node) = 0;

		virtual void visit(RelogValueModifierAtEventSpecifierList& node) = 0;

		virtual void visit(RelogUnaryOperator& node) = 0;

		virtual void visit(RelogBinaryOperator& node) = 0;

		virtual void visit(RelogTernaryConditional& node) = 0;

		virtual void visit(RelogIdentifier& node) = 0;

		virtual void visit(RelogNumberUnsigned& node) = 0;

		virtual void visit(RelogNumberBased& node) = 0;

		virtual void visit(RelogNumberReal& node) = 0;

		virtual void visit(RelogString& node) = 0;
};

class RelogPrintVisitor final : public IRelogVisitor
{
		LIBRELOG_AST_VISITOR_VISIT_BOILERPLATE;

	protected:
		std::ostream& o;
		std::string tabs;

	public:
		RelogPrintVisitor(std::ostream& o_);

	protected:
		inline void push_tab();

		inline void pop_tab();

		inline void print_tabs();
};

class RelogLinkVisitor final : public IRelogVisitor
{
		LIBRELOG_AST_VISITOR_VISIT_BOILERPLATE;

	protected:
		std::shared_ptr<IRelogNode> root;

	public:
		// clang-format off
		RelogLinkVisitor(
			std::shared_ptr<IRelogNode> root_
		);
		// clang-format on

	protected:
		std::deque<std::shared_ptr<IRelogNode>> link_stack;

		void link_root(IRelogNode& node);

		void link(IRelogNode& node);

		void push_stack_and_visit(std::shared_ptr<IRelogNode>& node);

		inline void pop_stack();
};

// TODO(Gleb Salmanov): Category types like, for example,
//                      IRelogStatement & IRelogExpression

// TODO(Gleb Salmanov): Switch over to more restrictive types
//                      than std::shared_ptr<IRelogNode>

// TODO(Gleb Salmanov): Improve signal type handling (probably
//                      with nodes such as RelogTypeReg,
//                      RelogTypeWire, etc.)

struct RelogModuleDeclaration final : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		std::shared_ptr<IRelogNode> identifier;
		std::vector<std::shared_ptr<IRelogNode>> parameters;
		std::vector<std::shared_ptr<IRelogNode>> connections;

		// clang-format off
		RelogModuleDeclaration(
			std::shared_ptr<IRelogNode> identifier_,
			std::vector<std::shared_ptr<IRelogNode>> parameters_,
			std::vector<std::shared_ptr<IRelogNode>> connections_
		);
		// clang-format on
};

struct RelogModuleDefinition final : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		std::shared_ptr<IRelogNode> identifier;
		std::vector<std::shared_ptr<IRelogNode>> parameters;
		std::vector<std::shared_ptr<IRelogNode>> connections;
		std::shared_ptr<IRelogNode> body;

		// clang-format off
		RelogModuleDefinition(
			std::shared_ptr<IRelogNode> identifier_,
			std::vector<std::shared_ptr<IRelogNode>> parameters_,
			std::vector<std::shared_ptr<IRelogNode>> connections_,
			std::shared_ptr<IRelogNode> body_
		);
		// clang-format on
};

struct RelogModuleParameterDeclaration final : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		std::shared_ptr<IRelogNode> identifier;
		std::shared_ptr<IRelogNode> default_expr;

		// clang-format off
		RelogModuleParameterDeclaration(
			std::shared_ptr<IRelogNode> identifier_,
			std::shared_ptr<IRelogNode> default_expr_
		);
		// clang-format on
};

struct RelogModuleConnectionDeclaration final : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		enum ConnectionDirection
		{
			INPUT,
			OUTPUT,
			INOUT
		};

	public:
		ConnectionDirection direction;
		std::shared_ptr<IRelogNode> type;
		std::optional<std::pair<std::shared_ptr<IRelogNode>, std::shared_ptr<IRelogNode>>> range;
		std::shared_ptr<IRelogNode> identifier;

		// clang-format off
		RelogModuleConnectionDeclaration(
			ConnectionDirection direction_,
			std::shared_ptr<IRelogNode> type_,
			std::optional<std::pair<std::shared_ptr<IRelogNode>, std::shared_ptr<IRelogNode>>> range_,
			std::shared_ptr<IRelogNode> identifier_
		);
		// clang-format on
};

struct RelogStatementList : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		virtual ~RelogStatementList() = default;

	public:
		std::vector<std::shared_ptr<IRelogNode>> statements;
};

struct RelogTopLevelStatementList final : public RelogStatementList
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
};

struct RelogIfConditional final : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		std::shared_ptr<IRelogNode> condition;
		std::shared_ptr<IRelogNode> if_body;
		std::shared_ptr<IRelogNode> else_body;

		// clang-format off
		RelogIfConditional(
			std::shared_ptr<IRelogNode> condition_
		);
		// clang-format on
};

struct RelogSwitchConditional final : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		enum SwitchType
		{
			SWITCH,
			ZSWITCH,
			XSWITCH
		};

	public:
		SwitchType switch_type;
		std::shared_ptr<IRelogNode> switch_expr;
		std::vector<std::shared_ptr<IRelogNode>> cases;

		// clang-format off
		RelogSwitchConditional(
			SwitchType switch_type_,
			std::shared_ptr<IRelogNode> switch_expr_
		);
		// clang-format on
};

struct RelogSwitchCase final : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		std::vector<std::shared_ptr<IRelogNode>> conditions;
		std::shared_ptr<IRelogNode> body;

		// clang-format off
		RelogSwitchCase(
			std::vector<std::shared_ptr<IRelogNode>> conditions_
		);

		RelogSwitchCase();
		// clang-format on
};

struct RelogWhileLoop final : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		bool is_do_while = false;
		std::shared_ptr<IRelogNode> condition;
		std::shared_ptr<IRelogNode> body;

		// clang-format off
		RelogWhileLoop(
			std::shared_ptr<IRelogNode> condition_
		);
		// clang-format on
};

struct RelogForLoop final : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		std::shared_ptr<IRelogNode> intial_assingment;
		std::shared_ptr<IRelogNode> condition;
		std::shared_ptr<IRelogNode> repeating_assignment;
		std::shared_ptr<IRelogNode> body;

		// clang-format off
		RelogForLoop(
			std::shared_ptr<IRelogNode> intial_assingment_,
			std::shared_ptr<IRelogNode> condition_,
			std::shared_ptr<IRelogNode> repeating_assignment_
		);
		// clang-format on
};

struct RelogAtEvent final : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		std::vector<std::shared_ptr<IRelogNode>> events;

		// clang-format off
		RelogAtEvent(std::vector<std::shared_ptr<IRelogNode>> events_);
		// clang-format on
};

struct RelogAtEvery final : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		std::vector<std::shared_ptr<IRelogNode>> events;
		std::shared_ptr<IRelogNode> body;

		// clang-format off
		RelogAtEvery(
			std::vector<std::shared_ptr<IRelogNode>> events_,
			std::shared_ptr<IRelogNode> body_
		);
		// clang-format on
};

struct RelogAtEventSpecifier : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		virtual ~RelogAtEventSpecifier() = default;

	protected:
		RelogAtEventSpecifier() = default;
		// category node, do not construct
};

struct RelogAtEventSpecifierSignal : public RelogAtEventSpecifier
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		virtual ~RelogAtEventSpecifierSignal() = default;

	public:
		std::shared_ptr<IRelogNode> signal;

		// clang-format off
		RelogAtEventSpecifierSignal(
			std::shared_ptr<IRelogNode> signal_
		);
		// clang-format on
};

struct RelogAtEventSpecifierSignalEdge final : public RelogAtEventSpecifierSignal
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		enum EdgeType
		{
			RISE,
			FALL,
			EDGE_01,
			EDGE_10,
			EDGE_0x,
			EDGE_1x,
			EDGE_x1,
			EDGE_x0,
			EDGE_UNK
		};

	public:
		EdgeType edge_type;

		// clang-format off
		RelogAtEventSpecifierSignalEdge(
			EdgeType edge_type_,
			std::shared_ptr<IRelogNode> signal_
		);
		// clang-format on
};

struct RelogAtEventSpecifierInit final : public RelogAtEventSpecifier
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
};

struct RelogAtEventSpecifierAuto final : public RelogAtEventSpecifier
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
};

struct RelogRepeat final : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		std::shared_ptr<IRelogNode> repeat_expr;
		std::shared_ptr<IRelogNode> body;

		// clang-format off
		RelogRepeat(
			std::shared_ptr<IRelogNode> repeat_expr_
		);
		// clang-format on
};

struct RelogGenerate final : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		std::shared_ptr<IRelogNode> genvar;
		std::shared_ptr<IRelogNode> body;

		// clang-format off
		RelogGenerate(
			std::shared_ptr<IRelogNode> genvar_
		);
		// clang-format on
};

struct RelogModuleInstantiation final : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		std::shared_ptr<IRelogNode> module_identifier;
		std::shared_ptr<IRelogNode> instance_identifier;
		std::vector<std::shared_ptr<IRelogNode>> parameters;
		std::vector<std::shared_ptr<IRelogNode>> connections;

		// clang-format off
		RelogModuleInstantiation(
			std::shared_ptr<IRelogNode> module_identifier_,
			std::shared_ptr<IRelogNode> instance_identifier_,
			std::vector<std::shared_ptr<IRelogNode>> parameters_,
			std::vector<std::shared_ptr<IRelogNode>> connections_
		);
		// clang-format on
};

struct RelogModuleParameterNamed final : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		std::shared_ptr<IRelogNode> identifier;
		std::shared_ptr<IRelogNode> expr;

		// clang-format off
		RelogModuleParameterNamed(
			std::shared_ptr<IRelogNode> identifier_,
			std::shared_ptr<IRelogNode> expr_
		);
		// clang-format on
};

struct RelogModuleConnectionNamed final : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		std::shared_ptr<IRelogNode> identifier;
		std::shared_ptr<IRelogNode> expr;

		// clang-format off
		RelogModuleConnectionNamed(
			std::shared_ptr<IRelogNode> identifier_,
			std::shared_ptr<IRelogNode> expr_
		);
		// clang-format on
};

struct RelogDelayStatement final : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		std::shared_ptr<IRelogNode> delay;
		std::optional<std::shared_ptr<IRelogNode>> body;

		// clang-format off
		RelogDelayStatement(
			std::shared_ptr<IRelogNode> delay_,
			std::optional<std::shared_ptr<IRelogNode>> body_
		);
		// clang-format on
};

struct RelogDeclarationList final : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		std::shared_ptr<IRelogNode> type;
		std::optional<std::pair<std::shared_ptr<IRelogNode>, std::shared_ptr<IRelogNode>>> range;
		std::vector<std::shared_ptr<IRelogNode>> declarations;

		// clang-format off
		RelogDeclarationList(
			std::shared_ptr<IRelogNode> type_,
			std::optional<
				std::pair<
					std::shared_ptr<IRelogNode>,
					std::shared_ptr<IRelogNode>
				>
			> range_,
			std::vector<std::shared_ptr<IRelogNode>> declarations_
		);
		// clang-format on
};

struct RelogAssignment : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		virtual ~RelogAssignment() = default;

	public:
		enum AssignmentType
		{
			CONTINOUS,
			BLOCKING,
			NON_BLOCKING
		};

	public:
		AssignmentType assignment_type;
		std::shared_ptr<IRelogNode> lvalue;
		std::shared_ptr<IRelogNode> expr;

		// clang-format off
		RelogAssignment(
			AssignmentType assignment_type_,
			std::shared_ptr<IRelogNode> lvalue_,
			std::shared_ptr<IRelogNode> expr_
		);
		// clang-format on
};

struct RelogLoopAssignment final : public RelogAssignment
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		// clang-format off
		RelogLoopAssignment(
			std::shared_ptr<IRelogNode> lvalue_,
			std::shared_ptr<IRelogNode> expr_
		);
		// clang-format on
};

struct RelogDeclarationAssignment final : public RelogAssignment
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		using RelogAssignment::RelogAssignment;
};

struct RelogModifiedValue : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		std::shared_ptr<IRelogNode> modifier;
		std::shared_ptr<IRelogNode> value;

		// clang-format off
		RelogModifiedValue(
			std::shared_ptr<IRelogNode> modifier_,
			std::shared_ptr<IRelogNode> value_
		);
		// clang-format on
};

struct RelogValueModifier : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		virtual ~RelogValueModifier() = default;

	protected:
		RelogValueModifier() = default;
		// category node, do not construct
};

struct RelogValueModifierDelay final : public RelogValueModifier
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		std::shared_ptr<IRelogNode> delay;

		// clang-format off
		RelogValueModifierDelay(
			std::shared_ptr<IRelogNode> delay_
		);
		// clang-format on
};

struct RelogValueModifierRepeated final : public RelogValueModifier
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		std::shared_ptr<IRelogNode> repeat_expr;
		std::shared_ptr<IRelogNode> modifier;

		// clang-format off
		RelogValueModifierRepeated(
			std::shared_ptr<IRelogNode> repeat_expr_,
			std::shared_ptr<IRelogNode> modifier_
		);
		// clang-format on
};

struct RelogValueModifierAtEventSpecifierList final : public RelogValueModifier
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		std::vector<std::shared_ptr<IRelogNode>> events;

		// clang-format off
		RelogValueModifierAtEventSpecifierList(
			std::vector<std::shared_ptr<IRelogNode>> events_
		);
		// clang-format on
};

struct RelogUnaryOperator final : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		enum OperatorType
		{
			PLUS,
			MINUS,
			LOGICAL_NEGATION,
			BITWISE_NEGATION,
			REDUCTION_AND,
			REDUCTION_NAND,
			REDUCTION_OR,
			REDUCTION_NOR,
			REDUCTION_XOR,
			REDUCTION_XNOR
		};

	public:
		OperatorType op_type;
		std::shared_ptr<IRelogNode> operand;

		// clang-format off
		RelogUnaryOperator(
			OperatorType op_type_,
			std::shared_ptr<IRelogNode> operand_
		);
		// clang-format on
};

struct RelogBinaryOperator final : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		enum OperatorType
		{
			PLUS,
			MINUS,
			MULTIPLY,
			DIVIDE,
			MODULUS,
			EQUALS,
			NOT_EQUALS,
			LOGICAL_AND,
			LOGICAL_OR,
			LESS_THAN,
			LESS_THAN_OR_EQ,
			GREATER_THAN,
			GREATER_THAN_OR_EQ,
			BITWISE_AND,
			BITWISE_OR,
			BITWISE_XOR,
			BITWISE_XNOR,
			LOGICAL_SHIFT_RIGHT,
			LOGICAL_SHIFT_LEFT,
			ARITHMETIC_SHIFT_RIGHT,
			ARITHMETIC_SHIFT_LEFT
		};

	public:
		OperatorType op_type;
		std::shared_ptr<IRelogNode> operand1;
		std::shared_ptr<IRelogNode> operand2;

		// clang-format off
		RelogBinaryOperator(
			OperatorType op_type_,
			std::shared_ptr<IRelogNode> operand1_,
			std::shared_ptr<IRelogNode> operand2_
		);
		// clang-format on
};

struct RelogTernaryConditional final : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		std::shared_ptr<IRelogNode> condition;
		std::shared_ptr<IRelogNode> if_expr;
		std::shared_ptr<IRelogNode> else_expr;

		// clang-format off
		RelogTernaryConditional(
			std::shared_ptr<IRelogNode> condition_,
			std::shared_ptr<IRelogNode> if_expr_,
			std::shared_ptr<IRelogNode> else_expr_
		);
		// clang-format on
};

struct RelogIdentifier final : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		std::string identifier;

		// clang-format off
		RelogIdentifier(
			std::string identifier_
		);
		// clang-format on
};

struct RelogNumberUnsigned final : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		unsigned int number;

		// clang-format off
		RelogNumberUnsigned(
			unsigned int number_
		);
		// clang-format on
};

struct RelogNumberBased final : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		unsigned int bit_count;
		char base;
		std::string number;

		// clang-format off
		RelogNumberBased(
			unsigned int bit_count_,
			char base_,
			std::string number_
		);
		// clang-format on
};

struct RelogNumberReal final : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		double number;

		// clang-format off
		RelogNumberReal(double number_);
		// clang-format on
};

struct RelogString final : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		std::string string;

		// clang-format off
		RelogString(
			std::string string_
		);
		// clang-format on
};

} // namespace librelog::ast
