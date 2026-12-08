#pragma once

#include <lib/io/source_file.hpp>

#include <memory>
#include <stack>
#include <vector>

namespace relog::service::source
{

class SourceStackController
{
	protected:
		std::stack<std::shared_ptr<relog::lib::SourceFile>> m_stack;

	public:
		SourceStackController(std::vector<char*>& filenames);

		virtual ~SourceStackController() = default;

		std::shared_ptr<relog::lib::SourceFile> openPush(const char* filename);

		std::shared_ptr<relog::lib::SourceFile> top();

		void pop();

		bool empty();
};

} // namespace relog::service::source
