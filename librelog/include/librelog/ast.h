#pragma once

// clang-format off
#define USING_LIBRELOG_AST_AST \
using librelog::ast::IRelogNode; \
using librelog::ast::IRelogVisitor; \
using librelog::ast::RelogModuleDeclaration; \
using librelog::ast::RelogModuleDefinition; \
using librelog::ast::RelogModuleParameterDeclaration; \
using librelog::ast::RelogModuleConnectionDeclaration; \
using librelog::ast::RelogStatementList; \
using librelog::ast::RelogTopLevelStatementList; \
using librelog::ast::RelogIfConditional; \
using librelog::ast::RelogSwitchConditional; \
using librelog::ast::RelogSwitchCase; \
using librelog::ast::RelogWhileLoop; \
using librelog::ast::RelogForLoop; \
using librelog::ast::RelogAtEvent; \
using librelog::ast::RelogAtEvery; \
using librelog::ast::RelogAtEventSpecifier; \
using librelog::ast::RelogAtEventSpecifierSignal; \
using librelog::ast::RelogAtEventSpecifierSignalEdge; \
using librelog::ast::RelogAtEventSpecifierInit; \
using librelog::ast::RelogAtEventSpecifierAuto; \
using librelog::ast::RelogRepeat; \
using librelog::ast::RelogGenerate; \
using librelog::ast::RelogModuleInstantiation; \
using librelog::ast::RelogModuleParameterNamed; \
using librelog::ast::RelogModuleConnectionNamed; \
using librelog::ast::RelogDelayStatement; \
using librelog::ast::RelogDeclarationList; \
using librelog::ast::RelogModifiedValue; \
using librelog::ast::RelogValueModifier; \
using librelog::ast::RelogValueModifierDelay; \
using librelog::ast::RelogValueModifierRepeated; \
using librelog::ast::RelogValueModifierAtEventSpecifierList; \
using librelog::ast::RelogAssignment; \
using librelog::ast::RelogLoopAssignment; \
using librelog::ast::RelogDeclarationAssignment; \
using librelog::ast::RelogUnaryOperator; \
using librelog::ast::RelogBinaryOperator; \
using librelog::ast::RelogTernaryConditional; \
using librelog::ast::RelogIdentifier; \
using librelog::ast::RelogNumberUnsigned; \
using librelog::ast::RelogNumberBased; \
using librelog::ast::RelogNumberReal; \
using librelog::ast::RelogString; \
using librelog::ast::RelogNodeType;
// clang-format on

namespace librelog::ast
{

struct IRelogNode;

struct IRelogVisitor;

class RelogPrintVisitor;

class RelogLinkVisitor;

struct RelogModuleDeclaration;

struct RelogModuleDefinition;

struct RelogModuleParameterDeclaration;

struct RelogModuleConnectionDeclaration;

struct RelogStatementList;

struct RelogTopLevelStatementList;

struct RelogIfConditional;

struct RelogSwitchConditional;

struct RelogSwitchCase;

struct RelogWhileLoop;

struct RelogForLoop;

struct RelogAtEvent;

struct RelogAtEvery;

struct RelogAtEventSpecifier;

struct RelogAtEventSpecifierSignal;

struct RelogAtEventSpecifierSignalEdge;

struct RelogAtEventSpecifierInit;

struct RelogAtEventSpecifierAuto;

struct RelogRepeat;

struct RelogGenerate;

struct RelogModuleInstantiation;

struct RelogModuleParameterNamed;

struct RelogModuleConnectionNamed;

struct RelogDelayStatement;

struct RelogDeclarationList;

struct RelogModifiedValue;

struct RelogValueModifier;

struct RelogValueModifierDelay;

struct RelogValueModifierRepeated;

struct RelogValueModifierAtEventSpecifierList;

struct RelogAssignment;

struct RelogLoopAssignment;

struct RelogDeclarationAssignment;

struct RelogUnaryOperator;

struct RelogBinaryOperator;

struct RelogTernaryConditional;

struct RelogIdentifier;

struct RelogNumberUnsigned;

struct RelogNumberBased;

struct RelogNumberReal;

struct RelogString;

enum RelogNodeType
{
	Type_IRelogNode,
	Type_RelogModuleDeclaration,
	Type_RelogModuleDefinition,
	Type_RelogModuleParameterDeclaration,
	Type_RelogModuleConnectionDeclaration,
	Type_RelogStatementList,
	Type_RelogTopLevelStatementList,
	Type_RelogIfConditional,
	Type_RelogSwitchConditional,
	Type_RelogSwitchCase,
	Type_RelogWhileLoop,
	Type_RelogForLoop,
	Type_RelogAtEvent,
	Type_RelogAtEvery,
	Type_RelogAtEventSpecifier,
	Type_RelogAtEventSpecifierSignal,
	Type_RelogAtEventSpecifierSignalEdge,
	Type_RelogAtEventSpecifierInit,
	Type_RelogAtEventSpecifierAuto,
	Type_RelogRepeat,
	Type_RelogGenerate,
	Type_RelogModuleInstantiation,
	Type_RelogModuleParameterNamed,
	Type_RelogModuleConnectionNamed,
	Type_RelogDelayStatement,
	Type_RelogDeclarationList,
	Type_RelogModifiedValue,
	Type_RelogValueModifier,
	Type_RelogValueModifierDelay,
	Type_RelogValueModifierRepeated,
	Type_RelogValueModifierAtEventSpecifierList,
	Type_RelogAssignment,
	Type_RelogLoopAssignment,
	Type_RelogDeclarationAssignment,
	Type_RelogUnaryOperator,
	Type_RelogBinaryOperator,
	Type_RelogTernaryConditional,
	Type_RelogIdentifier,
	Type_RelogNumberUnsigned,
	Type_RelogNumberBased,
	Type_RelogNumberReal,
	Type_RelogString
};

// Intentional catch-all for unknown node types
template<typename T>
struct CompileTypeToRelogNodeType_;

template<>
struct CompileTypeToRelogNodeType_<IRelogNode>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_IRelogNode;
};

template<>
struct CompileTypeToRelogNodeType_<RelogModuleDeclaration>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogModuleDeclaration;
};

template<>
struct CompileTypeToRelogNodeType_<RelogModuleDefinition>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogModuleDefinition;
};

template<>
struct CompileTypeToRelogNodeType_<RelogModuleParameterDeclaration>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogModuleParameterDeclaration;
};

template<>
struct CompileTypeToRelogNodeType_<RelogModuleConnectionDeclaration>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogModuleConnectionDeclaration;
};

template<>
struct CompileTypeToRelogNodeType_<RelogStatementList>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogStatementList;
};

template<>
struct CompileTypeToRelogNodeType_<RelogTopLevelStatementList>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogTopLevelStatementList;
};

template<>
struct CompileTypeToRelogNodeType_<RelogIfConditional>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogIfConditional;
};

template<>
struct CompileTypeToRelogNodeType_<RelogSwitchConditional>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogSwitchConditional;
};

template<>
struct CompileTypeToRelogNodeType_<RelogSwitchCase>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogSwitchCase;
};

template<>
struct CompileTypeToRelogNodeType_<RelogWhileLoop>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogWhileLoop;
};

template<>
struct CompileTypeToRelogNodeType_<RelogForLoop>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogForLoop;
};

template<>
struct CompileTypeToRelogNodeType_<RelogAtEvent>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogAtEvent;
};

template<>
struct CompileTypeToRelogNodeType_<RelogAtEvery>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogAtEvery;
};

template<>
struct CompileTypeToRelogNodeType_<RelogAtEventSpecifier>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogAtEventSpecifier;
};

template<>
struct CompileTypeToRelogNodeType_<RelogAtEventSpecifierSignal>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogAtEventSpecifierSignal;
};

template<>
struct CompileTypeToRelogNodeType_<RelogAtEventSpecifierSignalEdge>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogAtEventSpecifierSignalEdge;
};

template<>
struct CompileTypeToRelogNodeType_<RelogAtEventSpecifierInit>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogAtEventSpecifierInit;
};

template<>
struct CompileTypeToRelogNodeType_<RelogAtEventSpecifierAuto>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogAtEventSpecifierAuto;
};

template<>
struct CompileTypeToRelogNodeType_<RelogRepeat>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogRepeat;
};

template<>
struct CompileTypeToRelogNodeType_<RelogGenerate>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogGenerate;
};

template<>
struct CompileTypeToRelogNodeType_<RelogModuleInstantiation>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogModuleInstantiation;
};

template<>
struct CompileTypeToRelogNodeType_<RelogModuleParameterNamed>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogModuleParameterNamed;
};

template<>
struct CompileTypeToRelogNodeType_<RelogModuleConnectionNamed>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogModuleConnectionNamed;
};

template<>
struct CompileTypeToRelogNodeType_<RelogDelayStatement>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogDelayStatement;
};

template<>
struct CompileTypeToRelogNodeType_<RelogDeclarationList>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogDeclarationList;
};

template<>
struct CompileTypeToRelogNodeType_<RelogModifiedValue>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogModifiedValue;
};

template<>
struct CompileTypeToRelogNodeType_<RelogValueModifier>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogValueModifier;
};

template<>
struct CompileTypeToRelogNodeType_<RelogValueModifierDelay>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogValueModifierDelay;
};

template<>
struct CompileTypeToRelogNodeType_<RelogValueModifierRepeated>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogValueModifierRepeated;
};

template<>
struct CompileTypeToRelogNodeType_<RelogValueModifierAtEventSpecifierList>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogValueModifierAtEventSpecifierList;
};

template<>
struct CompileTypeToRelogNodeType_<RelogAssignment>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogAssignment;
};

template<>
struct CompileTypeToRelogNodeType_<RelogLoopAssignment>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogLoopAssignment;
};

template<>
struct CompileTypeToRelogNodeType_<RelogDeclarationAssignment>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogDeclarationAssignment;
};

template<>
struct CompileTypeToRelogNodeType_<RelogUnaryOperator>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogUnaryOperator;
};

template<>
struct CompileTypeToRelogNodeType_<RelogBinaryOperator>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogBinaryOperator;
};

template<>
struct CompileTypeToRelogNodeType_<RelogTernaryConditional>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogTernaryConditional;
};

template<>
struct CompileTypeToRelogNodeType_<RelogIdentifier>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogIdentifier;
};

template<>
struct CompileTypeToRelogNodeType_<RelogNumberUnsigned>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogNumberUnsigned;
};

template<>
struct CompileTypeToRelogNodeType_<RelogNumberBased>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogNumberBased;
};

template<>
struct CompileTypeToRelogNodeType_<RelogNumberReal>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogNumberReal;
};

template<>
struct CompileTypeToRelogNodeType_<RelogString>
{
		static constexpr RelogNodeType value = RelogNodeType::Type_RelogString;
};

template<typename T>
inline constexpr RelogNodeType CompileTypeToRelogNodeType = CompileTypeToRelogNodeType_<T>::value;

} // namespace librelog::ast
