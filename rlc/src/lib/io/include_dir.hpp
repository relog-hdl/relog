#pragma once

#include "include_dir.h"

#include "source_file.h"

#include <filesystem>
#include <string>

namespace relog::lib
{

class IncludeDir
{
	protected:
		std::filesystem::path m_dirpath;
		std::string m_dirname;

		bool m_is_cached_dirpath = false;
		std::string m_cached_dirpath;

	public:
		IncludeDir(const char* dirname);

		IncludeDir(std::string dirname);

		virtual ~IncludeDir() = default;

		std::string& getDirname();

		std::string getAbsoluteDirpath();

		std::filesystem::path getRelativePath(std::string& path);

		bool existsRelativeFile(std::string& path);
};

} // namespace relog::lib
