#pragma once

#include "Kyoto/Graphics/CContextSceneNode.hpp"
#include "Kyoto/Graphics/CContextSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/NDynamicResolution.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

// A smaller picture when drawing takes too long. The names of the fields are guesses.
class CDynamicResolutionContextSceneNodeCreateData : public CContextSceneNodeCreateData {
public:
  CDynamicResolutionContextSceneNodeCreateData(const char* name);
};
CHECK_SIZEOF(CDynamicResolutionContextSceneNodeCreateData, 0x8);

class CDynamicResolutionContextSceneNodeData final : public CContextSceneNodeData {
public:
  CDynamicResolutionContextSceneNodeData();

  NDynamicResolution::SDesc mDesc;
};
CHECK_SIZEOF(CDynamicResolutionContextSceneNodeData, 0x30);

class CDynamicResolutionContextSceneNode final : public CContextSceneNode {
public:
  CDynamicResolutionContextSceneNode(CScene& scene, TNodeId id,
                                     const CDynamicResolutionContextSceneNodeCreateData& createData,
                                     const rstl::ncrc_ptr< CDynamicResolutionContextSceneNodeData >& data);
  ~CDynamicResolutionContextSceneNode() override;
  void PullTransferData(CScene& scene) override;

  inline const NDynamicResolution::SDesc& GetDesc() const { return mDesc; }

private:
  NDynamicResolution::SDesc mDesc;
};
CHECK_SIZEOF(CDynamicResolutionContextSceneNode, 0x58);
