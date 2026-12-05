#include "decanter.hpp"

#include <iostream>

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
		if(ret == DECANTER_END)
			break;
	}
}

void
Decanter::LexerError(const char* msg)
{
	m_l.error("%s", msg);
	exit(2);
}

} // namespace relog::pipeline::inliner
