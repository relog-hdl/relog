/*
 * Cpp structure & integration based on Flex & Bison LALR C++ Example
 * used under The MIT License (MIT)
 * Copyright (c) 2014 Krzysztof Narkiewicz <krzysztof.narkiewicz@ezaquarii.com>
 * (https://github.com/ezaquarii/bison-flex-cpp-example)
 */

#pragma once

#include <pipeline/pipeline.hpp>

#include <service/logging/log_domain.hxx>
#include <service/logging/loggerf.hpp>

#include <iostream>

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
#define yyFlexLexer Decanter_FlexLexer // the trick with prefix; no namespace here :(
#include <FlexLexer.h>
#endif

#undef YY_DECL
#define YY_DECL int relog::pipeline::inliner::Decanter::getNextToken()
// clang-format on

#define DECANTER_END 0

namespace relog::pipeline::inliner
{

class Decanter final : public yyFlexLexer
{
	public:
		static relog::service::logging::LogDomainProxy<std::string>&
		getDomain()
		{
			static relog::service::logging::LogDomainProxy<std::string> domain = relog::pipeline::Pipeline::getDomain() / "inliner" / "decanter";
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

	public:
		Decanter(relog::pipeline::Pipeline& pipeline);

		int getNextToken();

		void run();

		[[noreturn]] void LexerError(const char* msg);
};

} // namespace relog::pipeline::inliner
