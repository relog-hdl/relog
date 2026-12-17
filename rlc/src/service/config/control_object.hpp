#pragma once

#include <lib/io/include_dir.hpp>

#include <rlc/constants.h>

#include <string>
#include <unordered_map>
#include <vector>

namespace relog::service::config
{

struct ControlObject final
{
	public:
		std::vector<char*> source_filenames;

		std::unordered_map<std::string, std::string> define_opts;

		std::vector<std::unique_ptr<relog::lib::IncludeDir>> include_dirs;
		std::vector<std::unique_ptr<relog::lib::IncludeDir>> include_quote_dirs;
		std::vector<std::unique_ptr<relog::lib::IncludeDir>> include_system_dirs;
		std::vector<std::unique_ptr<relog::lib::IncludeDir>> include_after_dirs;

		bool preprocess = RELOG_OPTS_PREPROCESS_DEFAULT_OPT;
		bool dump_tree_raw = RELOG_OPTS_FLAG_DUMP_TREE_RAW_DEFAULT_OPT;
		bool dump_scopes_raw = RELOG_OPTS_FLAG_DUMP_SCOPES_RAW_DEFAULT_OPT;

		std::string output = RELOG_OPTS_OUTPUT_DEFAULT_OPT;

		int tab_size = RELOG_DEFAULT_TAB_SIZE;

	public:
		void prepare();

		inline bool isOutputDefault();

		inline bool isOutputStdout();

		void addIncludeDir(std::vector<std::unique_ptr<relog::lib::IncludeDir>>& target, const char* path);
};

} // namespace relog::service::config

#include "control_object.hxx"
