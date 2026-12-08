#include "source_stack.hpp"

#include <lib/io/source_file.hpp>

#include <fstream>
#include <memory>

namespace relog::service::source
{

SourceStackController::SourceStackController(std::vector<char*>& filenames)
{
	using relog::lib::SourceFile;

	std::shared_ptr<SourceFile> file;
	for(char* filename : filenames)
	{
		file = std::make_shared<SourceFile>(filename);
		m_stack.push(std::move(file));
	}
}

std::shared_ptr<relog::lib::SourceFile>
SourceStackController::openPush(const char* filename)
{
	using relog::lib::SourceFile;

	std::shared_ptr<SourceFile> file = std::make_shared<SourceFile>(filename);
	m_stack.push(file);

	return file;
}

std::shared_ptr<relog::lib::SourceFile>
SourceStackController::top()
{
	using relog::lib::SourceFile;

	std::shared_ptr<SourceFile> file = m_stack.top();

	return file;
}

void
SourceStackController::pop()
{
	m_stack.pop();
}

bool
SourceStackController::empty()
{
	return m_stack.empty();
}

} // namespace relog::service::source
