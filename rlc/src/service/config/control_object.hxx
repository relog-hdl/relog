#pragma once

#include "control_object.hpp"

namespace relog::service::config
{

inline bool
ControlObject::isOutputDefault()
{
	return output == RELOG_OPTS_OUTPUT_DEFAULT_OPT;
}

inline bool
ControlObject::isOutputStdout()
{
	return output == RELOG_OPTS_OUTPUT_STDOUT_OPT;
}

} // namespace relog::service::config
