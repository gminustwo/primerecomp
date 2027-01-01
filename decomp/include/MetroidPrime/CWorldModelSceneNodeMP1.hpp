#pragma once

#include "Kyoto/Graphics/CWorldModelSceneNode.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

// A room's own model in Prime 1.
class CWorldModelSceneNodeMP1 final : public CWorldModelSceneNode {
public:
  CWorldModelSceneNodeMP1(CScene& scene, TNodeId id, const CModelSceneNodeCreateData& createData,
                          const rstl::ncrc_ptr< CModelSceneNodeData >& data);
  ~CWorldModelSceneNodeMP1() override;
  void ProcessRenderQuery(const CSceneRenderQuery& query, CSceneRenderQueryResult& result) override;

private:
  TDrawFlags mDrawFlags; // the data's when it was made
};
CHECK_SIZEOF(CWorldModelSceneNodeMP1, 0x210);
