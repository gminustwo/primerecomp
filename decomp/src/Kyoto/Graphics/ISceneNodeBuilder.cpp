#include "Kyoto/Graphics/ISceneNodeBuilder.hpp"

ISceneNodeBuilder::~ISceneNodeBuilder() {}

ISceneNode::EType CRenderSceneNodeBuilder::GetBuilderType() const { return ISceneNode::kT_Render; }

ISceneNode::EType CContextSceneNodeBuilder::GetBuilderType() const { return ISceneNode::kT_Context; }
