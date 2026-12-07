#include "opts.hpp"

#include <bootstrap/bootstrap.hpp>

#include <service/config/control_object.hpp>
#include <service/logging/log_domain.hpp>
#include <service/logging/loggerf.hpp>

#include <rlc/constants.h>
#include <rlc/strings.h>

#include <getopt.h>

namespace relog::bootstrap::opts
{

relog::service::logging::LogDomainProxy<std::string>& domain = logging::get_domain();
relog::service::logging::Loggerf& l = logging::get_logger();

// clang-format off
const_cstring optstring = "Eo:f:D:U:";
struct option longopts[] = {
	{ RELOG_OPTS_PREPROCESS_NAME, no_argument, nullptr, 0 },
	{ RELOG_OPTS_OUTPUT_NAME, required_argument, nullptr, 0 },
	{ RELOG_OPTS_FLAG_NAME, required_argument, nullptr, 0 },
	{ RELOG_OPTS_DEFINE_MACRO_NAME, required_argument, nullptr, 0 },
	{ RELOG_OPTS_UNDEFINE_MACRO_NAME, required_argument, nullptr, 0 },
	{ 0, 0, 0, 0 }
};
// clang-format on

ParseOptsResult
parse_opts(relog::service::config::ControlObject& co, int argc, char* argv[])
{
	int option, option_index;

	bool cont = false;
	bool arg_reparse = false;

	char** optarg_override = NULL;
	unsigned int optarg_override_length = 0;
	int last = 0;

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

			l.info("Parsing option: %c (%d)", option, option);

			switch(option)
			{
				case 0:
					l.info("Parsing long option: %s", longopts[option_index].name);
					if(longopts[option_index].has_arg != no_argument)
						arg_reparse = true;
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
				case '?':
					l.error("Argument error while parsing option: %d", option);
					return ARGUMENT_ERROR;
				default:
					l.error("Unknown error while parsing option: %d\n(Option functionality likely not implemented)", option);
					return UNKNOWN_ERROR;
				case 1:
					goto parse_non_option_args;
			}

			if(cont)
			{
				cont = false;
				continue;
			}

			if(arg_reparse)
			{
				if(optarg == NULL)
				{
					last = optind - 1;
					for(int i = optind; i < argc; i++)
						if(argv[i][0] == '-')
							break;
						else
							last = i;
					optarg_override_length = last - optind + 1;
					optarg_override = reinterpret_cast<char**>(malloc(sizeof(char*) * optarg_override_length));
					for(int i = optind; i <= last; i++)
						optarg_override[i - optind] = argv[i];
				}
				else
				{
					last = optind - 1;
					for(int i = optind; i < argc; i++)
						if(argv[i][0] == '-')
							break;
						else
							last = i;
					optarg_override_length = last - optind + 2;
					optarg_override = reinterpret_cast<char**>(malloc(sizeof(char*) * optarg_override_length));
					optarg_override[0] = optarg;
					for(int i = optind; i <= last; i++)
						optarg_override[i - optind + 1] = argv[i];
				}

				for(unsigned int i = 0; i < optarg_override_length; i++)
					l.info("Parsed argument %u: '%s'", i + 1, optarg_override[i]);
			}

			if(long_option_name == RELOG_OPTS_OUTPUT_NAME)
			{
				co.output = optarg;
			}
			else if(long_option_name == RELOG_OPTS_FLAG_NAME)
			{
				std::string flag = optarg;

				if(flag == "dump-tree-raw")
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
					l.warning("\"%s\" redefined", name.c_str());

				co.define_opts[name] = define;
			}
			else if(long_option_name == RELOG_OPTS_UNDEFINE_MACRO_NAME)
			{
				co.define_opts.erase(optarg);
			}

			free(optarg_override);
			optarg_override = NULL;
			optarg_override_length = 0;

			arg_reparse = false;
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
