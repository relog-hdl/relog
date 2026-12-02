/*
 * Cpp structure & integration based on Flex & Bison LALR C++ Example
 * used under The MIT License (MIT)
 * Copyright (c) 2014 Krzysztof Narkiewicz <krzysztof.narkiewicz@ezaquarii.com>
 * (https://github.com/ezaquarii/bison-flex-cpp-example)
 */

#pragma once

#include <pipeline/phase/parse/parser.y.hpp>

#include <pipeline/pipeline.hpp>

#include <service/logging/log_domain.hxx>
#include <service/logging/loggerf.hpp>

#include <librelog/ast.hxx>

namespace relog::pipeline::parse
{

class Parser final : public Parser_BisonParser
{
	public:
		static relog::service::logging::LogDomainProxy<std::string>&
		get_domain()
		{
			static relog::service::logging::LogDomainProxy<std::string> domain_ = relog::pipeline::Pipeline::get_domain() / "parse";
			return domain_;
		}

		static relog::service::logging::Loggerf&
		get_logger()
		{
			static relog::service::logging::Loggerf _logger{get_domain(), relog::service::logging::LogLevel::INFO};
			return _logger;
		}

	protected:
		relog::service::logging::LogDomainProxy<std::string>& domain = get_domain();
		relog::service::logging::Loggerf& l = get_logger();

	protected:
		Pipeline& pl;

	protected:
		std::shared_ptr<librelog::ast::IRelogNode> ast_r;

	public:
		Parser(Pipeline& pipeline_, relog::pipeline::lex::Lexer& lexer_);

		int parse_and_link();

		std::shared_ptr<librelog::ast::IRelogNode>& getAstRoot();

		[[noreturn]] void error(const std::string& message);

		friend Parser_BisonParser;
};

} // namespace relog::pipeline::parse
