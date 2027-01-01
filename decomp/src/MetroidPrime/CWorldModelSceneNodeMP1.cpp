#include "MetroidPrime/CWorldModelSceneNodeMP1.hpp"

#include "Kyoto/Graphics/CSceneRenderQuery.hpp"

CWorldModelSceneNodeMP1::CWorldModelSceneNodeMP1(CScene& scene, TNodeId id,
                                                 const CModelSceneNodeCreateData& createData,
                                                 const rstl::ncrc_ptr< CModelSceneNodeData >& data)
: CWorldModelSceneNode(scene, id, createData, data), mDrawFlags(data->mDrawFlags) {}

CWorldModelSceneNodeMP1::~CWorldModelSceneNodeMP1() {}

void CWorldModelSceneNodeMP1::ProcessRenderQuery(const CSceneRenderQuery& query, CSceneRenderQueryResult& result) {
  if (mActive && CheckNodePassesQuery(query, mDrawFlags, CWorldModelSceneNode::GetBounds())) {
    result.Add(this);
  }
}
