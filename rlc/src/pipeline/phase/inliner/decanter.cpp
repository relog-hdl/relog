#include "decanter.hpp"

#include <rlc/constants.h>
#include <rlc/exit_codes.h>

#include "decanter.cl.h"

namespace relog::pipeline::inliner
{

using librelog::LocationReference;

// clang-format off
Decanter::Decanter(
	Pipeline& pipeline
) :
	m_pl(pipeline)
// clang-format on
{
	m_tab_size = m_pl.m_co.tab_size;
}

int
Decanter::getNextToken()
{
	if(m_mark_eof)
	{
		m_mark_eof = false;
		return RELOG_DECANTER_END;
	}

	return getNextToken_();
}

void
Decanter::LexerError(const char* msg)
{
	// clang-format off
	m_pl.m_dq.emplace(
		m_loc_head,
		m_domain,
		relog::service::logging::LogLevel::ERROR,
		msg
	);
	// clang-format on
}

void
Decanter::setLocation(std::shared_ptr<LocationReference>& head, std::shared_ptr<LocationReference>& body)
{
	m_loc_head = head;
	m_loc_body = body;
}

void
Decanter::syncBody()
{
	m_loc_body->sync(m_loc_head);
}

} // namespace relog::pipeline::inliner
