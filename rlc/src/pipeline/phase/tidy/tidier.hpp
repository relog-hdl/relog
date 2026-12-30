#pragma once

#include <pipeline/pipeline.hpp>

#include <service/logging/log_domain.hpp>
#include <service/logging/loggerf.hpp>

#include <rlc/strings.h>

#include <librelog/ast/ast.hpp>

#include <librelogstd/synced_ptr.hpp>

namespace relog::pipeline::tidy
{

class Tidier final
{
	public:
		static relog::service::logging::LogDomainProxy<std::string>&
		getDomain()
		{
			static relog::service::logging::LogDomainProxy<std::string> domain = relog::pipeline::Pipeline::getDomain() / RELOG_PIPELINE_REFORM_LOGGING_DOMAIN_NAME;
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
		librelogstd::synced_ptr<librelog::ast::IRelogNode> m_ast;
		std::ostream& m_output;

	public:
		Tidier(Pipeline& pipeline, librelogstd::synced_ptr<librelog::ast::IRelogNode> ast, std::ostream& output);

		void tidy();
};

} // namespace relog::pipeline::tidy
