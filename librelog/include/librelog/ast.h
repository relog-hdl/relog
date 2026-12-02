#pragma once

namespace librelog::ast
{

struct IRelogNode;

struct IRelogVisitor;

class RelogPrintVisitor;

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

struct RelogDeclarationIdentifier;

struct RelogAssignment;

struct RelogDelayControl;

struct RelogUnaryOperator;

struct RelogBinaryOperator;

struct RelogTernaryConditional;

struct RelogIdentifier;

struct RelogNumberUnsigned;

struct RelogNumberBased;

struct RelogNumberReal;

struct RelogString;

} // namespace librelog::ast
