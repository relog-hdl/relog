#pragma once

#include "ast.hpp"

#include <cassert>

namespace librelog::ast
{

template<typename NodeType, typename... Args>
std::shared_ptr<IRelogNode>
make_node(Args&&... args)
{
	NodeType* node_ptr = new NodeType(std::forward<Args>(args)...);
	std::shared_ptr<IRelogNode> node = std::shared_ptr<IRelogNode>(reinterpret_cast<IRelogNode*>(node_ptr));
	return node;
}

template<typename NodeType>
temp_ptr<NodeType>
as_node(std::shared_ptr<IRelogNode> node)
{
	assert(CompileTypeToRelogNodeType<NodeType> == node->get_type());
	IRelogNode* node_ptr_int = node.get();
	NodeType* node_ptr_cast = reinterpret_cast<NodeType*>(node_ptr_int);
	temp_ptr<NodeType> node_ptr = temp_ptr<NodeType>{node_ptr_cast};
	return node_ptr;
}

} // namespace librelog::ast
