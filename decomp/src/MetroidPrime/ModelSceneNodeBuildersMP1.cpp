// The builders of the nodes that draw models.
#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CModelSceneNodeData.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "MetroidPrime/CModelSceneNodeMP1.hpp"
#include "MetroidPrime/CSkinnedModelSceneNodeDataMP1.hpp"
#include "MetroidPrime/CSkinnedModelSceneNodeMP1.hpp"
#include "MetroidPrime/CWorldModelSceneNodeMP1.hpp"

template class CTemplatedRenderSceneNodeBuilder< CModelSceneNodeMP1, CModelSceneNodeCreateData, CModelSceneNodeData >;
template class CTemplatedRenderSceneNodeBuilder< CSkinnedModelSceneNodeMP1, CModelSceneNodeCreateData, CSkinnedModelSceneNodeDataMP1 >;
template class CTemplatedRenderSceneNodeBuilder< CWorldModelSceneNodeMP1, CModelSceneNodeCreateData, CModelSceneNodeData >;
