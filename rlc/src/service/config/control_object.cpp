#include "control_object.hpp"

#include <lib/io/include_dir.hpp>

#include <rlc/constants.h>

namespace relog::service::config
{

void
ControlObject::prepare()
{
	if(preprocess)
	{
		if(isOutputDefault())
			output = RELOG_OPTS_OUTPUT_STDOUT_OPT;
	}
	else
	{
		if(dump_tree_raw)
		{
			if(isOutputDefault())
				output = RELOG_OPTS_OUTPUT_SYNTREE_DEFAULT_FILENAME;
		}
		else if(dump_scopes_raw)
		{
			if(isOutputDefault())
				output = RELOG_OPTS_OUTPUT_SYMTBL_DEFAULT_FILENAME;
		}
		else
		{
			if(isOutputDefault())
				output = RELOG_OPTS_OUTPUT_VERILOG_DEFAULT_FILENAME;
		}
	}
}

// clang-format off
void
ControlObject::addIncludeDir(
	std::vector<std::unique_ptr<relog::lib::IncludeDir>>& target,
	const char *path
)
// clang-format on
{
	using relog::lib::IncludeDir;

	std::unique_ptr<IncludeDir> inc_dir = std::make_unique<IncludeDir>(path);
	std::string inc_abs_path = inc_dir->getAbsoluteDirpath();

	bool add = true;
	for(auto&& dir : target)
	{
		if(dir->getAbsoluteDirpath() == inc_abs_path)
		{
			add = false;
			break;
		}
	}

	if(add)
		target.push_back(std::move(inc_dir));
	else
	{
		std::string str = "not using duplicate include directory: ";
		str.append(path);
		throw std::runtime_error{str};
	}
}

} // namespace relog::service::config
