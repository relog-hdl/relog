/*
 * The `location_reference.*` files explicilty implement the LocationReference
 * type that would otherwise be bison-generated. This is done intentionally so
 * that project structure makes sense.
 */

#include "location_reference.hpp"

namespace relog::lib
{

// clang-format off
PositionReference::PositionReference(
	std::string filename_,
	int line_,
	int column_
) :
	filename(filename_),
	line(line_),
	column(column_)
// clang-format on
{
}

// clang-format off
void
PositionReference::initialize(
	std::string filename_,
	int line_,
	int column_
)
// clang-format on
{
	filename = filename_;
	line = line_;
	column = column_;
}

void
PositionReference::lines(int count)
{
	if(count)
	{
		column = 1;
		line = add_(line, count, 1);
	}
}

void
PositionReference::columns(int count)
{
	column = add_(column, count, 1);
}

std::string
PositionReference::string() const
{
	return std::format("{}:{}.{}", filename, line, column);
}

// clang-format off
LocationReference::LocationReference(
	const PositionReference& begin_,
	const PositionReference& end_
) :
	begin(begin_),
	end(end_)
// clang-format on
{
}

// clang-format off
LocationReference::LocationReference(
	const PositionReference& pos_ref
) :
	begin(pos_ref),
	end(pos_ref)
// clang-format on
{
}

// clang-format off
LocationReference::LocationReference(
	std::string filename,
	int line,
	int column
) :
	begin(filename, line, column),
	end(filename, line, column)
// clang-format on
{
}

// clang-format off
LocationReference::LocationReference(
	std::shared_ptr<LocationReference>& ref
) :
	begin(ref->begin),
	end(ref->end)
// clang-format on
{
}

// clang-format off
void
LocationReference::initialize(
	std::string filename,
	int line,
	int column
)
// clang-format on
{
	begin.initialize(filename, line, column);
	end = begin;
	advance_lock = false;
}

void
LocationReference::sync(LocationReference& ref)
{
	begin = ref.begin;
	end = ref.end;
}

void
LocationReference::sync(std::shared_ptr<LocationReference>& ref)
{
	begin = ref->begin;
	end = ref->end;
}

void
LocationReference::step()
{
	if(advance_lock)
		return;
	begin = end;
}

void
LocationReference::step_back()
{
	if(advance_lock)
		return;
	end = begin;
}

void
LocationReference::columns(int count)
{
	if(advance_lock)
		return;
	end += count;
}

void
LocationReference::lines(int count)
{
	if(advance_lock)
		return;
	end.lines(count);
}

void
LocationReference::newline()
{
	lines();
	step();
}

std::shared_ptr<LocationReference>
LocationReference::separate_columns(int count)
{
	if(count < 1)
		return nullptr;

	if(!(begin.line != end.line || end.column - begin.column + 1 >= count))
		return nullptr;

	std::shared_ptr<LocationReference> ref = std::make_shared<LocationReference>(begin, begin);

	ref->end.columns(count - 1);
	begin.columns(count);

	return ref;
}

std::string
LocationReference::string() const
{
	std::string str;

	int end_col = 0 < end.column ? end.column - 1 : 0;

	str = begin.string();
	if(begin.filename != end.filename)
		str.append(std::format("-{}:{}.{}", end.filename, end.line, end.column));
	else if(begin.line < end.line)
		str.append(std::format("-{}.{}", end.line, end.column));
	else if(begin.column < end_col)
		str.append(std::format("-{}", end.column));

#if RELOG_CONFIG_LOCATIONS_DEBUG_ADVANCE_LOCK
	if(loc.advance_lock)
		str.append(" (frozen)");
#endif

	return str;
}

} // namespace relog::lib
