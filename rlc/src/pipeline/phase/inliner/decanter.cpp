#include "decanter.hpp"

#include <rlc/constants.h>
#include <rlc/exit_codes.h>

#include "decanter.cl.h"

namespace relog::pipeline::inliner
{

// clang-format off
Decanter::Decanter(
	Pipeline& pipeline
) :
	m_pl(pipeline)
// clang-format on
{
}

void
Decanter::run()
{
	int ret;

	while(true)
	{
		ret = getNextToken();
		if(ret == RELOG_DECANTER_END)
			break;
	}
}

void
Decanter::LexerError(const char* msg)
{
	error("%s", msg);
	exit(RELOG_EXIT_ERR_DECANTER_UNK);
}

} // namespace relog::pipeline::inliner
