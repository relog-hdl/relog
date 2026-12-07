#pragma once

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

		bool preprocess = RELOG_OPTS_PREPROCESS_DEFAULT_OPT;
		bool dump_tree_raw = RELOG_OPTS_FLAG_DUMP_TREE_RAW_DEFAULT_OPT;

		std::string output = RELOG_OPTS_OUTPUT_DEFAULT_OPT;

	public:
		void prepare();

		inline bool isOutputDefault();

		inline bool isOutputStdout();
};

} // namespace relog::service::config

#include "control_object.hxx"
