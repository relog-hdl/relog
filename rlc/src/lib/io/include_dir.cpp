#include "include_dir.hpp"

#include "source_file.hpp"

namespace relog::lib
{

// clang-format off
IncludeDir::IncludeDir(
	const char* dirname
) :
	IncludeDir(std::string{dirname})
// clang-format on
{
}

// clang-format off
IncludeDir::IncludeDir(
	std::string dirname
) :
	m_dirpath(std::filesystem::weakly_canonical(std::filesystem::path{dirname})),
	m_dirname(dirname)
// clang-format on
{
	if(!std::filesystem::exists(m_dirpath))
	{
		std::string str = "directory does not exist: ";
		str.append(m_dirname);
		throw std::runtime_error{str};
	}

	if(!std::filesystem::is_directory(m_dirpath))
	{
		std::string str = "not a directory: ";
		str.append(m_dirname);
		throw std::runtime_error{str};
	}
}

std::string&
IncludeDir::getDirname()
{
	return m_dirname;
}

std::string
IncludeDir::getAbsoluteDirpath()
{
	if(m_is_cached_dirpath)
		return m_cached_dirpath;
	else
	{
		m_cached_dirpath = m_dirpath.string();
		m_is_cached_dirpath = true;
		return m_cached_dirpath;
	}
}

std::filesystem::path
IncludeDir::getRelativePath(std::string& path)
{
	return m_dirpath / path;
}

bool
IncludeDir::existsRelativeFile(std::string& path)
{
	std::filesystem::path res_path = getRelativePath(path);

	if(!std::filesystem::exists(res_path))
		return false;

	if(!std::filesystem::is_regular_file(res_path))
		return false;

	return true;
}

} // namespace relog::lib
