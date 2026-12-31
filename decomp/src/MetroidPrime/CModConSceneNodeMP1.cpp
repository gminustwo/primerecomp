#include "MetroidPrime/CModConSceneNodeMP1.hpp"

#include "Kyoto/Graphics/CModConSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CModConSceneNodeData.hpp"
#include "Kyoto/Graphics/CSceneRenderQuery.hpp"

CModConSceneNodeMP1::CModConSceneNodeMP1(CScene& scene, TNodeId id, const CModConSceneNodeCreateData& createData,
                                         const rstl::ncrc_ptr< CModConSceneNodeData >& data)
: CModConSceneNode(scene, id, createData, data), mDrawFlags(data->mDrawFlags) {}

CModConSceneNodeMP1::~CModConSceneNodeMP1() {}

void CModConSceneNodeMP1::ProcessRenderQuery(const CSceneRenderQuery& query, CSceneRenderQueryResult& result) {
  if (mActive && CheckNodePassesQuery(query, mDrawFlags, CModConSceneNode::GetBounds())) {
    result.Add(this);
  }
}
