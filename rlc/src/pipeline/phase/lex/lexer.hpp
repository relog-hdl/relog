/*
 * Cpp structure & integration based on Flex & Bison LALR C++ Example
 * used under The MIT License (MIT)
 * Copyright (c) 2014 Krzysztof Narkiewicz <krzysztof.narkiewicz@ezaquarii.com>
 * (https://github.com/ezaquarii/bison-flex-cpp-example)
 */

#pragma once

#include <pipeline/phase/inliner/inliner.hpp>
#include <pipeline/pipeline.hpp>

#include <service/logging/log_domain.hpp>
#include <service/logging/loggerf.hpp>

// clang-format off
#include <pipeline/phase/parse/parser.y.hpp> // this is needed for symbol_type
#include <pipeline/phase/parse/parser.hpp>

#include <rlc/strings.h>

#include <iostream>

/**
 * Generated Flex class name is yyFlexLexer by default. If we want to use more flex-generated
 * classes we should name them differently. See lexer.l prefix option.
 *
 * Unfortunately the implementation relies on this trick with redefining class name
 * with a preprocessor macro. See GNU Flex manual, "Generating C++ Scanners" section
 */
#if ! defined(yyFlexLexerOnce)
#undef yyFlexLexer
#define yyFlexLexer Lexer_FlexLexer // the trick with prefix; no namespace here :(
#include <FlexLexer.h>
#endif

// Scanner method signature is defined by this macro. Original yylex() returns int.
// Sinice Bison 3 uses symbol_type, we must change returned type. We also rename it
// to something sane, since you cannot overload return type.
#undef YY_DECL
#define YY_DECL relog::pipeline::parse::Parser::symbol_type relog::pipeline::lex::Lexer::getNextToken_()
// clang-format on

namespace relog::pipeline::lex
{

class Lexer final : public yyFlexLexer
{
	public:
		static relog::service::logging::LogDomainProxy<std::string>&
		getDomain()
		{
			static relog::service::logging::LogDomainProxy<std::string> domain = relog::pipeline::Pipeline::getDomain() / RELOG_PIPELINE_LEX_LOGGING_DOMAIN_NAME;
			return domain;
		}

		static relog::service::logging::Loggerf&
		getLogger()
		{
			static relog::service::logging::Loggerf logger{getDomain(), relog::service::logging::LogLevel::INFO};
			return logger;
		}

	protected:
		relog::service::logging::LogDomainProxy<std::string>& m_domain = getDomain();
		relog::service::logging::Loggerf& m_l = getLogger();

	protected:
		relog::pipeline::Pipeline& m_pl;
		relog::pipeline::inliner::Inliner& m_inliner;
		std::istream& m_is;
		std::stack<relog::pipeline::parse::Parser::symbol_type> m_queue;

	protected:
		std::shared_ptr<relog::lib::LocationReference> m_loc;
		int m_tab_size;

	public:
		Lexer(relog::pipeline::Pipeline& pipeline, relog::pipeline::inliner::Inliner& inliner, std::istream& in);

		relog::pipeline::parse::Parser::symbol_type getNextToken();

		relog::pipeline::parse::Parser::symbol_type getNextToken_();

		int yywrap();

		void queue(relog::pipeline::parse::Parser::symbol_type token);

		void LexerError(const char* msg);

		void LexerError(relog::service::logging::LogLevel level, const char* msg);
};

} // namespace relog::pipeline::lex
