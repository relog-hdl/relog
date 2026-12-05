/*
 * Cpp structure & integration based on Flex & Bison LALR C++ Example
 * used under The MIT License (MIT)
 * Copyright (c) 2014 Krzysztof Narkiewicz <krzysztof.narkiewicz@ezaquarii.com>
 * (https://github.com/ezaquarii/bison-flex-cpp-example)
 */

#pragma once

#include <pipeline/phase/inliner/decanter.hpp>
#include <pipeline/pipeline.hpp>

#include <service/logging/log_domain.hxx>
#include <service/logging/loggerf.hpp>

#include <iostream>
#include <sstream>

#include <unordered_map>
#include <vector>

#include <memory>

// clang-format off
/**
 * Generated Flex class name is yyFlexLexer by default. If we want to use more flex-generated
 * classes we should name them differently. See lexer.l prefix option.
 *
 * Unfortunately the implementation relies on this trick with redefining class name
 * with a preprocessor macro. See GNU Flex manual, "Generating C++ Scanners" section
 */
#if ! defined(yyFlexLexerOnce)
#undef yyFlexLexer
#define yyFlexLexer Inliner_FlexLexer // the trick with prefix; no namespace here :(
#include <FlexLexer.h>
#endif

#undef YY_DECL
#define YY_DECL int relog::pipeline::inliner::Inliner::getNextToken()

#ifndef YY_BUF_SIZE
#ifdef __ia64__
/* On IA-64, the buffer size is 16k, not 8k.
 * Moreover, YY_BUF_SIZE is 2*YY_READ_BUF_SIZE in the general case.
 * Ditto for the __ia64__ case accordingly.
 */
#define YY_BUF_SIZE 32768
#else
#define YY_BUF_SIZE 16384
#endif /* __ia64__ */
#endif
// clang-format on

#define RELOG_INLINER_MAX_BUFFER_STACK_SIZE 1024

#define RELOG_INLINER_BUFFER_STACK_SIZE_GUARD_INTERVAL 10

#define RELOG_INLINER_WARN_BUFFER_STACK_SIZE (RELOG_INLINER_MAX_BUFFER_STACK_SIZE - RELOG_INLINER_BUFFER_STACK_SIZE_GUARD_INTERVAL)

#define INLINER_END 0

namespace relog::pipeline::inliner
{

class Inliner final : public yyFlexLexer
{
	public:
		static relog::service::logging::LogDomainProxy<std::string>&
		getDomain()
		{
			static relog::service::logging::LogDomainProxy<std::string> domain_ = relog::pipeline::Pipeline::getDomain() / "inliner";
			return domain_;
		}

		static relog::service::logging::Loggerf&
		getLogger()
		{
			static relog::service::logging::Loggerf _logger{getDomain(), relog::service::logging::LogLevel::INFO};
			return _logger;
		}

	protected:
		relog::service::logging::LogDomainProxy<std::string>& m_domain = getDomain();
		relog::service::logging::Loggerf& m_l = getLogger();

	protected:
		relog::pipeline::Pipeline& m_pl;
		relog::pipeline::inliner::Decanter& m_dctr;
		std::ostream& m_os;

	public:
		Inliner(relog::pipeline::Pipeline& pipeline, relog::pipeline::inliner::Decanter& decanter, std::ostream& out);

		int getNextToken();

		void run();

		int yywrap();

		[[noreturn]] void LexerError(const char* msg);

	protected:
		void runDecanter();

	protected:
		void handleInclude(char* inc_str);

		void include(bool external, std::string& path);

	protected:
		struct FunctionLikeMacro final
		{
				std::vector<std::string> m_arg_names;
				std::string m_repl;

			public:
				FunctionLikeMacro(std::vector<std::string> arg_names, std::string repl);
		};

		std::unordered_map<std::string, std::string> m_object_like_macros;
		std::unordered_map<std::string, std::unique_ptr<FunctionLikeMacro>> m_function_like_macros;

		void checkMacroExists(std::string& name);

		bool macroExists(std::string& name);

	protected:
		struct ConstructMacroStatus final
		{
				std::string m_name, m_repl;
				std::vector<std::string> m_args;
		};

		std::unique_ptr<ConstructMacroStatus> m_construct_macro = nullptr;

		void handleDefineObjectLike();

		void handleDefineFunctionLike();

		void define(std::string& name, std::string& replacement);

		void define(std::string& name, std::vector<std::string>& arguments, std::string& replacement);

		void handleUndefine(char* name_str);

		bool undefine(std::string& name);

	protected:
		struct IExpandMacroArgVisitor;

		struct ExpandMacroArg
		{
				std::string m_value;
				std::string m_replacement;

			public:
				ExpandMacroArg(std::string& value);

				virtual ~ExpandMacroArg() = default;

				virtual void admit(IExpandMacroArgVisitor& visitor) = 0;
		};

		struct ExpandMacroArgPlain final : public ExpandMacroArg
		{
			public:
				using ExpandMacroArg::ExpandMacroArg;

				void admit(IExpandMacroArgVisitor& visitor);
		};

		struct ExpandMacroArgCall final : public ExpandMacroArg
		{
				std::vector<std::unique_ptr<ExpandMacroArg>> m_args;

			public:
				using ExpandMacroArg::ExpandMacroArg;

				void admit(IExpandMacroArgVisitor& visitor);
		};

		struct IExpandMacroArgVisitor
		{
			public:
				virtual ~IExpandMacroArgVisitor() = default;

				virtual void visit(ExpandMacroArgPlain& arg) = 0;

				virtual void visit(ExpandMacroArgCall& arg) = 0;
		};

		struct ExpandMacroArgPrintVisitor final : public IExpandMacroArgVisitor
		{
				relog::service::logging::Loggerf& m_l;

			public:
				ExpandMacroArgPrintVisitor(relog::service::logging::Loggerf& l);

				void visit(ExpandMacroArgPlain& arg);

				void visit(ExpandMacroArgCall& arg);
		};

		struct ExpandMacroArgExpandVisitor final : public IExpandMacroArgVisitor
		{
				relog::pipeline::inliner::Inliner& m_i;
				relog::service::logging::Loggerf& m_l;

			public:
				ExpandMacroArgExpandVisitor(relog::pipeline::inliner::Inliner& i, relog::service::logging::Loggerf& l);

				void visit(ExpandMacroArgPlain& arg);

				void visit(ExpandMacroArgCall& arg);
		};

	protected:
		struct ExpandMacroStatus final
		{
				std::string m_name;
				std::stack<std::unique_ptr<ExpandMacroArg>> m_arg_stack;
				std::unique_ptr<ExpandMacroArgCall> m_arg_root = nullptr;

			public:
				void pushArgPlain(const char* val);

				void pushArgCall(const char* val);

				void popPushBack();
		};

		std::unique_ptr<ExpandMacroStatus> m_expand_macro = nullptr;

		void handleExpandObjectLike();

		void handleExpandFunctionLike();

	public:
		std::string expand(std::string& name);

		std::string expand(std::string& name, std::unique_ptr<ExpandMacroArgCall>& arg_root);

		bool expandObjectLikeOnce(std::string& str, std::unordered_map<std::string, int>& expanded);

		inline bool replaceAllIdOccurences(std::string& in, std::string& of, std::string& with);

	protected:
		struct ConditionalCompilationStatus final
		{
				bool m_matched = false;
				bool m_inside_match = false;
		};

		std::stack<std::unique_ptr<ConditionalCompilationStatus>> m_ccs_stack;

		void handleIfDefined(char* name_str, bool inverse);

		void handleElifDefined(char* name_str, bool inverse);

		void handleElseDirective();

		void handleEndif();

		void ifDefined(std::string& name, bool inverse);

		void elifDefined(std::string& name, bool inverse);

		void elseDirective();

		void endif();

		void matchUpdateCcs(std::unique_ptr<ConditionalCompilationStatus>& status, std::string& name, bool inverse);

		bool ccAllowsComp();

	protected:
		std::stack<std::unique_ptr<std::istringstream>> m_streams;

		void pushString(std::string& str);
};

} // namespace relog::pipeline::inliner
