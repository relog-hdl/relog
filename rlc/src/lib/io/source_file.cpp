#include "source_file.hpp"

#include "include_dir.hpp"

#include <fstream>
#include <iostream>
#include <stdexcept>

namespace relog::lib
{

// clang-format off
SourceFile::SourceFile(
	const char* filename
) :
	SourceFile(std::string{filename})
// clang-format on
{
}

// clang-format off
SourceFile::SourceFile(
	std::string filename
) :
	m_buffer(std::ios::in | std::ios::out),
	m_writestream(&m_buffer),
	m_readstream(&m_buffer),
	m_filestream(filename, std::ios::in),
	m_filepath(std::filesystem::weakly_canonical(std::filesystem::path{filename})),
	m_filename(filename)
// clang-format on
{
	if(!std::filesystem::exists(m_filepath))
	{
		std::string str = "file does not exist: ";
		str.append(m_filename);
		throw std::runtime_error{str};
	}

	if(!std::filesystem::is_regular_file(m_filepath))
	{
		std::string str = "not a regular file: ";
		str.append(m_filename);
		throw std::runtime_error{str};
	}

	if(!m_filestream)
	{
		std::string str = "error opening file: ";
		str.append(m_filename);
		throw std::runtime_error{str};
	}

	m_include_dir = std::make_unique<IncludeDir>(m_filepath.parent_path().string());

	using librelog::LocationReference;

	m_loc_decanter_head = std::make_shared<LocationReference>(m_filepath.string());
	m_loc_decanter_body = std::make_shared<LocationReference>(m_filepath.string());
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

std::unique_ptr<IncludeDir>&
SourceFile::getIncludeDir()
{
	return m_include_dir;
}

} // namespace relog::lib
