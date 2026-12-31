#pragma once

#include "Kyoto/Graphics/CContextSceneNode.hpp"
#include "Kyoto/Graphics/CContextSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CRenderPass_Bloom.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

// The glow around what is bright. The names of the fields are guesses.
class CBloomContextSceneNodeData : public CContextSceneNodeData {
public:
  CBloomContextSceneNodeData();

  SBloomData mBloom;
};
CHECK_SIZEOF(CBloomContextSceneNodeData, 0x68);

class CBloomContextSceneNode : public CContextSceneNode {
public:
  CBloomContextSceneNode(CScene& scene, TNodeId id, const CContextSceneNodeCreateData& createData,
                         const rstl::ncrc_ptr< CBloomContextSceneNodeData >& data);
  ~CBloomContextSceneNode() override;
  void PullTransferData(CScene& scene) override;

  inline const SBloomData& GetBloomData() const { return mBloom; }

private:
  SBloomData mBloom;
};
CHECK_SIZEOF(CBloomContextSceneNode, 0x90);
