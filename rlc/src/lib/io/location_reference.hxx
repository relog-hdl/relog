/*
 * The `location_reference.*` files explicilty implement the LocationReference
 * type that would otherwise be bison-generated. This is done intentionally so
 * that project structure makes sense.
 */

#pragma once

#include "location_reference.hpp"

#include <rlc/config.h>

namespace relog::lib
{

inline int
PositionReference::add_(int lhs, int rhs, int min)
{
	return lhs + rhs < min ? min : lhs + rhs;
}

inline PositionReference&
operator+=(PositionReference& res, int width)
{
	res.columns(width);
	return res;
}

inline PositionReference
operator+(PositionReference res, int width)
{
	return res += width;
}

inline PositionReference&
operator-=(PositionReference& res, int width)
{
	return res += -width;
}

inline PositionReference
operator-(PositionReference res, int width)
{
	return res -= width;
}

template<typename CharType>
std::basic_ostream<CharType>&
operator<<(std::basic_ostream<CharType>& ostr, const PositionReference& pos)
{
	return ostr << pos.filename << ':' << pos.line << '.' << pos.column;
}

inline LocationReference&
operator+=(LocationReference& res, const LocationReference& end)
{
	if(res.advance_lock)
		return res;
	res.end = end.end;
	return res;
}

inline LocationReference
operator+(LocationReference res, const LocationReference& end)
{
	return res += end;
}

inline LocationReference&
operator+=(LocationReference& res, int width)
{
	if(res.advance_lock)
		return res;
	res.columns(width);
	return res;
}

inline LocationReference
operator+(LocationReference res, int width)
{
	return res += width;
}

inline LocationReference&
operator-=(LocationReference& res, int width)
{
	return res += -width;
}

inline LocationReference
operator-(LocationReference res, int width)
{
	return res -= width;
}

template<typename CharType>
std::basic_ostream<CharType>&
operator<<(std::basic_ostream<CharType>& ostr, const LocationReference& loc)
{
	int end_col = 0 < loc.end.column ? loc.end.column - 1 : 0;

	ostr << loc.begin;
	if(loc.begin.filename != loc.end.filename)
		ostr << '-' << loc.end.filename << ':' << loc.end.line << '.' << end_col;
	else if(loc.begin.line < loc.end.line)
		ostr << '-' << loc.end.line << '.' << end_col;
	else if(loc.begin.column < end_col)
		ostr << '-' << end_col;

#if RELOG_CONFIG_LOCATIONS_DEBUG_ADVANCE_LOCK
	if(loc.advance_lock)
		ostr << " (frozen)";
#endif

	return ostr;
}

template<typename CharType>
void
LocationReference::printout(std::basic_ostream<CharType>& ostr, const char* preamble)
{
	ostr << preamble << *this << std::endl;
}

} // namespace relog::lib
