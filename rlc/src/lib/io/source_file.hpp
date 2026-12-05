#pragma once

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
		std::string m_filename;

	public:
		SourceFile(char* filename);

		virtual ~SourceFile() = default;

		std::string getFilename();

		std::ostream& getWritestream();

		std::istream& getReadstream();

		bool bufferEmpty();

		std::ifstream& getFilestream();
};

} // namespace relog::lib
