/*
 * Cpp structure & integration based on Flex & Bison LALR C++ Example
 * used under The MIT License (MIT)
 * Copyright (c) 2014 Krzysztof Narkiewicz <krzysztof.narkiewicz@ezaquarii.com>
 * (https://github.com/ezaquarii/bison-flex-cpp-example)
 */

#pragma once

#include <pipeline/phase/parse/parser.y.hpp>

#include <pipeline/pipeline.hpp>

#include <service/logging/log_domain.hpp>
#include <service/logging/loggerf.hpp>

#include <rlc/strings.h>

#include <librelog/ast.hpp>
#include <librelog/synced_ptr.hpp>

namespace relog::pipeline::parse
{

class Parser final : public Parser_BisonParser
{
	public:
		static relog::service::logging::LogDomainProxy<std::string>&
		getDomain()
		{
			static relog::service::logging::LogDomainProxy<std::string> domain = relog::pipeline::Pipeline::getDomain() / RELOG_PIPELINE_PARSE_LOGGING_DOMAIN_NAME;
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
		Pipeline& m_pl;

	protected:
		librelogstd::synced_ptr<librelog::ast::IRelogNode> m_ast_r;

	public:
		Parser(Pipeline& pipeline, relog::pipeline::lex::Lexer& lexer);

		void parseCheckErr();

		void link();

		librelogstd::synced_ptr<librelog::ast::IRelogNode>& getAstRoot();

		void ParserError(const librelog::LocationReference& loc, const std::string& message);

		friend Parser_BisonParser;
};

} // namespace relog::pipeline::parse
