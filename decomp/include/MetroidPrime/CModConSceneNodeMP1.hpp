#pragma once

#include "Kyoto/Graphics/CModConSceneNode.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

// Prime 1's: it knows what kind of thing it is drawn as.
class CModConSceneNodeMP1 final : public CModConSceneNode {
public:
  CModConSceneNodeMP1(CScene& scene, TNodeId id, const CModConSceneNodeCreateData& createData,
                      const rstl::ncrc_ptr< CModConSceneNodeData >& data);
  ~CModConSceneNodeMP1() override;
  void ProcessRenderQuery(const CSceneRenderQuery& query, CSceneRenderQueryResult& result) override;

private:
  TDrawFlags mDrawFlags; // the data's when it was made
};
CHECK_SIZEOF(CModConSceneNodeMP1, 0x1d8);
