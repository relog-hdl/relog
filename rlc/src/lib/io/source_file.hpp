#pragma once

#include "source_file.h"

#include "include_dir.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>

namespace relog::lib
{

class SourceFile
{
	protected:
		std::stringbuf m_buffer;

		std::ostream m_writestream;
		std::istream m_readstream;

		std::ifstream m_filestream;

		std::filesystem::path m_filepath;
		std::string m_filename;

		std::unique_ptr<IncludeDir> m_include_dir;

	public:
		SourceFile(const char* filename);

		SourceFile(std::string filename);

		virtual ~SourceFile() = default;

		std::string getFilename();

		std::ostream& getWritestream();

		std::istream& getReadstream();

		bool bufferEmpty();

		std::ifstream& getFilestream();

		std::unique_ptr<IncludeDir>& getIncludeDir();
};

} // namespace relog::lib
