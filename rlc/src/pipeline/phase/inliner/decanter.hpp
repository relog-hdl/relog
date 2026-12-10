/*
 * Cpp structure & integration based on Flex & Bison LALR C++ Example
 * used under The MIT License (MIT)
 * Copyright (c) 2014 Krzysztof Narkiewicz <krzysztof.narkiewicz@ezaquarii.com>
 * (https://github.com/ezaquarii/bison-flex-cpp-example)
 */

#pragma once

#include <pipeline/pipeline.hpp>

#include <service/logging/log_domain.hpp>
#include <service/logging/loggerf.hpp>

#include <lib/io/location_reference.hpp>

#include <rlc/constants.h>
#include <rlc/strings.h>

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
#define YY_DECL int relog::pipeline::inliner::Decanter::getNextToken_()
// clang-format on

namespace relog::pipeline::inliner
{

class Decanter final : public yyFlexLexer
{
	public:
		static relog::service::logging::LogDomainProxy<std::string>&
		getDomain()
		{
			static relog::service::logging::LogDomainProxy<std::string> domain = relog::pipeline::Pipeline::getDomain() / RELOG_PIPELINE_INLINER_LOGGING_DOMAIN_NAME / RELOG_PIPELINE_INLINER_DECANTER_LOGGING_DOMAIN_NAME;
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

	protected:
		bool m_mark_eof = false;
		int m_tab_size;

	public:
		Decanter(relog::pipeline::Pipeline& pipeline);

		int getNextToken();

		int getNextToken_();

		[[noreturn]] void LexerError(const char* msg);

	protected:
		std::shared_ptr<relog::lib::LocationReference> m_loc_head;
		std::shared_ptr<relog::lib::LocationReference> m_loc_body;

	public:
		void setLocation(std::shared_ptr<relog::lib::LocationReference>& head, std::shared_ptr<relog::lib::LocationReference>& body);

		void syncBody();
};

} // namespace relog::pipeline::inliner
