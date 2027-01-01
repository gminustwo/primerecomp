#pragma once

#include "Kyoto/Graphics/CContextSceneNode.hpp"
#include "Kyoto/Graphics/CContextSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/SWindExternalData.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CWindContextSceneNodeData : public CContextSceneNodeData {
public:
  CWindContextSceneNodeData();

  SWindExternalData mWind; // the name is a guess
};
CHECK_SIZEOF(CWindContextSceneNodeData, 0x70);

// The scene's wind. The names of the fields are guesses.
class CWindContextSceneNode final : public CContextSceneNode {
public:
  CWindContextSceneNode(CScene& scene, TNodeId id, const CContextSceneNodeCreateData& createData,
                        const rstl::ncrc_ptr< CWindContextSceneNodeData >& data);
  ~CWindContextSceneNode() override;
  void PullTransferData(CScene& scene) override;
  void Simulate(CScene& scene, float dt) override;

private:
  SWindExternalData mWind;
  float mGlobalTime;
};
CHECK_SIZEOF(CWindContextSceneNode, 0x98);
