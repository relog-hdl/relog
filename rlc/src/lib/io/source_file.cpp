#include "source_file.hpp"

#include <fstream>
#include <iostream>
#include <stdexcept>

namespace relog::lib
{

// clang-format off
SourceFile::SourceFile(
	char* filename
) :
	m_buffer(std::ios::in | std::ios::out),
	m_writestream(&m_buffer),
	m_readstream(&m_buffer),
	m_filestream(filename, std::ios::in),
	m_filename(filename)
// clang-format on
{
	if(!m_filestream)
	{
		std::string str = "error opening file: ";
		str.append(m_filename);
		throw new std::runtime_error{str.c_str()};
	}
}

std::string
SourceFile::getFilename()
{
	return m_filename;
}

std::ostream&
SourceFile::getWritestream()
{
	return m_writestream;
}

std::istream&
SourceFile::getReadstream()
{
	return m_readstream;
}

bool
SourceFile::bufferEmpty()
{
	return m_buffer.view().empty();
}

std::ifstream&
SourceFile::getFilestream()
{
	return m_filestream;
}

} // namespace relog::lib
