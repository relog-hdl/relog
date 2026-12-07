#include "control_object.hpp"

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
		else
		{
			if(isOutputDefault())
				output = RELOG_OPTS_OUTPUT_VERILOG_DEFAULT_FILENAME;
		}
	}
}

} // namespace relog::service::config
