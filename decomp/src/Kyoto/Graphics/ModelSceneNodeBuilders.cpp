// The builders of the nodes that draw models.
#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CModelSceneNodeData.hpp"
#include "Kyoto/Graphics/CModelSceneNodeInstanceData.hpp"
#include "Kyoto/Graphics/CSkinnedModelSceneNode.hpp"
#include "Kyoto/Graphics/CSkinnedModelSceneNodeData.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "Kyoto/Graphics/CWorldModelSceneNode.hpp"

template class CTemplatedRenderSceneNodeBuilder< CModelSceneNode, CModelSceneNodeCreateData, CModelSceneNodeData >;
template class CTemplatedRenderSceneNodeBuilder< CSkinnedModelSceneNode, CModelSceneNodeCreateData, CSkinnedModelSceneNodeData >;
template class CTemplatedRenderSceneNodeBuilder< CWorldModelSceneNode, CModelSceneNodeCreateData, CModelSceneNodeData >;
