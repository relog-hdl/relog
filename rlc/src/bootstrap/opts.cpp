#include "opts.hpp"

#include <bootstrap/bootstrap.hpp>

#include <service/config/control_object.hpp>
#include <service/logging/log_domain.hpp>
#include <service/logging/loggerf.hpp>

#include <lib/io/include_dir.hpp>

#include <rlc/constants.h>
#include <rlc/strings.h>

#include <getopt.h>

#include <ranges>

#include "opts.cl.h"

namespace relog::bootstrap::opts
{

using relog::service::logging::LogLevel;

relog::service::logging::LogDomainProxy<std::string>& domain = logging::get_domain();
relog::service::logging::Loggerf& l = logging::get_logger();

// clang-format off
const_cstring optstring = "Eo:f:D:U:I:";
struct option longopts[] = {
#if RELOG_CONFIG_LOGGING_DYNAMIC
	{ RELOG_OPTS_LOG_NAME, required_argument, nullptr, 0 },
#endif
	{ RELOG_OPTS_PREPROCESS_NAME, no_argument, nullptr, 0 },
	{ RELOG_OPTS_OUTPUT_NAME, required_argument, nullptr, 0 },
	{ RELOG_OPTS_FLAG_NAME, required_argument, nullptr, 0 },
	{ RELOG_OPTS_DEFINE_MACRO_NAME, required_argument, nullptr, 0 },
	{ RELOG_OPTS_UNDEFINE_MACRO_NAME, required_argument, nullptr, 0 },
	{ RELOG_OPTS_IQUOTE_NAME, required_argument, nullptr, 0 },
	{ RELOG_OPTS_ISYSTEM_NAME, required_argument, nullptr, 0 },
	{ RELOG_OPTS_IDIRAFTER_NAME, required_argument, nullptr, 0 },
	{ RELOG_OPTS_INCLUDE_DIRECTORY_NAME, required_argument, nullptr, 0 },
	{ RELOG_OPTS_INCLUDE_DIRECTORY_AFTER_NAME, required_argument, nullptr, 0 },
	{ 0, 0, 0, 0 }
};
// clang-format on

ParseOptsResult
parse_opts(relog::service::config::ControlObject& co, int argc, char* argv[])
{
	using relog::lib::IncludeDir;

	int option, option_index;

	bool cont = false;

	std::string long_option_name;

	while(true)
	{
		while(true)
		{
			option_index = 0;
			opterr = 0;

			option = getopt_long(argc, argv, optstring, longopts, &option_index);

			if(option == -1)
				break;

			flow("Parsing option: %c (%d)", option, option);

			switch(option)
			{
				case 0:
					flow("Parsing long option: %s", longopts[option_index].name);
					if(longopts[option_index].flag != NULL)
					{
						cont = true;
						break;
					}

					long_option_name = longopts[option_index].name;

					break;
				case 'E':
					co.preprocess = true;
					cont = true;
					break;
				case 'o':
					long_option_name = RELOG_OPTS_OUTPUT_NAME;
					break;
				case 'f':
					long_option_name = RELOG_OPTS_FLAG_NAME;
					break;
				case 'D':
					long_option_name = RELOG_OPTS_DEFINE_MACRO_NAME;
					break;
				case 'U':
					long_option_name = RELOG_OPTS_UNDEFINE_MACRO_NAME;
					break;
				case 'I':
					long_option_name = RELOG_OPTS_INCLUDE_DIRECTORY_NAME;
					break;
				case '?':
					ice("unknown option: %s", argv[optind - 1]);
					return UNKNOWN_OPTION;
				default:
					ice("unknown error while parsing option: %d\n(option functionality likely not implemented)", option);
					return UNKNOWN_ERROR;
				case 1:
					goto parse_non_option_args;
			}

			if(cont)
			{
				cont = false;
				continue;
			}

#if RELOG_CONFIG_LOGGING_DYNAMIC
			if(long_option_name == RELOG_OPTS_LOG_NAME)
			{
				using relog::service::logging::LogDomainOwner;
				using relog::service::logging::LogDomainProxy;
				using relog::service::logging::LogLevel;

				std::string arg = optarg;

				std::vector<std::string> fields;

				for(auto field : std::views::split(arg, ','))
					fields.emplace_back(field.begin(), field.end());

				LogDomainOwner<std::string>& dom_owner = relog::bootstrap::domain_owner;
				LogDomainProxy<std::string> dom = relog::bootstrap::domain;

				for(auto&& field : fields)
				{
					size_t sep_pos = 0;

					if((sep_pos = field.find('=', 0)) != std::string::npos)
					{
						std::string field_domain = field.substr(0, sep_pos);
						std::string field_log_level = field.substr(sep_pos + 1);

						std::optional<LogLevel> field_log_level_parsed_ = parse_log_level(field_log_level);

						if(!field_log_level_parsed_.has_value())
						{
							warning("Ignoring unkown log level: %s", field_log_level.c_str());
							continue;
						}

						LogLevel field_log_level_parsed = field_log_level_parsed_.value();

						if(!field_domain.contains('/'))
						{
							dom = dom_owner.get(field_domain);
						}
						else
						{
							std::vector<std::string> field_subdomains;

							for(auto subdomain : std::views::split(field_domain, '/'))
								field_subdomains.emplace_back(subdomain.begin(), subdomain.end());

							auto&& it = field_subdomains.begin();
							dom = dom_owner.get((*it));
							++it;

							while(it != field_subdomains.end())
							{
								dom = dom / (*it);
								++it;
							}
						}

						dom.setThreshold(field_log_level_parsed);
					}
					else
					{
						std::string& field_log_level = field;

						std::optional<LogLevel> field_log_level_parsed_ = parse_log_level(field_log_level);

						if(!field_log_level_parsed_.has_value())
						{
							warning("Ignoring unkown log level: %s", field_log_level.c_str());
							continue;
						}

						LogLevel field_log_level_parsed = field_log_level_parsed_.value();

						dom_owner.get(RELOG_BOOTSTRAP_LOGGING_DOMAIN_NAME).setThreshold(field_log_level_parsed);
						dom_owner.get(RELOG_PIPELINE_LOGGING_DOMAIN_NAME).setThreshold(field_log_level_parsed);
					}
				}
			}
			else if(long_option_name == RELOG_OPTS_PREPROCESS_NAME)
#else
			if(long_option_name == RELOG_OPTS_PREPROCESS_NAME)
#endif
			{
				co.preprocess = true;
			}
			else if(long_option_name == RELOG_OPTS_OUTPUT_NAME)
			{
				co.output = optarg;
			}
			else if(long_option_name == RELOG_OPTS_FLAG_NAME)
			{
				std::string flag = optarg;

				if(flag == RELOG_OPTS_FDUMP_TREE_RAW_NAME)
				{
					co.dump_tree_raw = true;
				}
				else if(flag == RELOG_OPTS_FDUMP_SCOPES_RAW_NAME)
				{
					co.dump_scopes_raw = true;
				}
			}
			else if(long_option_name == RELOG_OPTS_DEFINE_MACRO_NAME)
			{
				std::string name;
				std::string define = optarg;

				std::size_t pos = define.find('=', 0);
				if(pos != std::string::npos)
					name = define.substr(0, pos);
				else
				{
					name = define;
					define.append("=");
					define.append(RELOG_OPTS_DEFINE_DEFAULT_VALUE);
				}

				if(co.define_opts.contains(name) && define != co.define_opts[name])
					warning("\"%s\" redefined", name.c_str());

				co.define_opts[name] = define;
			}
			else if(long_option_name == RELOG_OPTS_UNDEFINE_MACRO_NAME)
			{
				co.define_opts.erase(optarg);
			}
			else if(long_option_name == RELOG_OPTS_IQUOTE_NAME)
			{
				try
				{
					co.addIncludeDir(co.include_quote_dirs, optarg);
				}
				catch(std::runtime_error& e)
				{
					warning("%s", e.what());
				}
			}
			else if(long_option_name == RELOG_OPTS_ISYSTEM_NAME)
			{
				try
				{
					co.addIncludeDir(co.include_system_dirs, optarg);
				}
				catch(std::runtime_error& e)
				{
					warning("%s", e.what());
				}
			}
			else if(long_option_name == RELOG_OPTS_INCLUDE_DIRECTORY_NAME)
			{
				try
				{
					co.addIncludeDir(co.include_dirs, optarg);
				}
				catch(std::runtime_error& e)
				{
					warning("%s", e.what());
				}
			}
			else if(long_option_name == RELOG_OPTS_IDIRAFTER_NAME
					|| long_option_name == RELOG_OPTS_INCLUDE_DIRECTORY_AFTER_NAME)
			{
				try
				{
					co.addIncludeDir(co.include_after_dirs, optarg);
				}
				catch(std::runtime_error& e)
				{
					warning("%s", e.what());
				}
			}
		}

parse_non_option_args:
		if(optind >= argc)
			return OK;

		co.source_filenames.push_back(argv[optind]);

		argc -= optind;
		argv += optind;
	}
}

#if RELOG_CONFIG_LOGGING_DYNAMIC
std::optional<LogLevel>
parse_log_level(std::string log_level)
{
	// clang-format off
	std::transform(
		log_level.begin(),
		log_level.end(),
		log_level.begin(),
		[](unsigned char c)
		{
			return static_cast<char>(std::tolower(c));
		}
	);
	// clang-format on

	if(log_level == RELOG_LOGGING_LOG_LEVEL_DISABLED___NAME)
		return LogLevel::DISABLED__;
	else if(log_level == RELOG_LOGGING_LOG_LEVEL_ICE_NAME)
		return LogLevel::ICE;
	else if(log_level == RELOG_LOGGING_LOG_LEVEL_CRITICAL_NAME)
		return LogLevel::CRITICAL;
	else if(log_level == RELOG_LOGGING_LOG_LEVEL_ERROR_NAME)
		return LogLevel::ERROR;
	else if(log_level == RELOG_LOGGING_LOG_LEVEL_WARNING_NAME)
		return LogLevel::WARNING;
	else if(log_level == RELOG_LOGGING_LOG_LEVEL_NOTICE_NAME)
		return LogLevel::NOTICE;
	else if(log_level == RELOG_LOGGING_LOG_LEVEL_INFO_NAME)
		return LogLevel::INFO;
	else if(log_level == RELOG_LOGGING_LOG_LEVEL_DEBUG_NAME)
		return LogLevel::DEBUG;
	else if(log_level == RELOG_LOGGING_LOG_LEVEL_FLOW_NAME)
		return LogLevel::FLOW;
	else
		return std::nullopt;
}
#endif

} // namespace relog::bootstrap::opts
