#include "opts.hpp"

#include <bootstrap/bootstrap.hpp>

#include <service/config/control_object.hpp>
#include <service/logging/log_domain.hpp>
#include <service/logging/loggerf.hpp>

#include <lib/io/include_dir.hpp>

#include <rlc/constants.h>
#include <rlc/strings.h>

#include <getopt.h>

#include "opts.cl.h"

namespace relog::bootstrap::opts
{

relog::service::logging::LogDomainProxy<std::string>& domain = logging::get_domain();
relog::service::logging::Loggerf& l = logging::get_logger();

// clang-format off
const_cstring optstring = "Eo:f:D:U:I:";
struct option longopts[] = {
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
					error("Argument error while parsing option: %d", option);
					return ARGUMENT_ERROR;
				default:
					error("Unknown error while parsing option: %d\n(Option functionality likely not implemented)", option);
					return UNKNOWN_ERROR;
				case 1:
					goto parse_non_option_args;
			}

			if(cont)
			{
				cont = false;
				continue;
			}

			if(long_option_name == RELOG_OPTS_PREPROCESS_NAME)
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

} // namespace relog::bootstrap::opts
