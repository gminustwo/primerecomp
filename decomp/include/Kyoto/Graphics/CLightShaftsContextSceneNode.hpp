#pragma once

#include "Kyoto/Graphics/CContextSceneNode.hpp"
#include "Kyoto/Graphics/CLightShaftsContextSceneNodeProxy.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CMaterialInstanceData;

// What the game's side leaves for the rays: nothing of their own.
class CLightShaftsContextSceneNodeData final : public CContextSceneNodeData {
public:
  CLightShaftsContextSceneNodeData();
};
CHECK_SIZEOF(CLightShaftsContextSceneNodeData, 0x10);

// Rays of light from something bright. The names of the fields are guesses.
class CLightShaftsContextSceneNode final : public CContextSceneNode {
public:
  CLightShaftsContextSceneNode(CScene& scene, TNodeId id, const CLightShaftsContextSceneNodeCreateData& createData,
                               const rstl::ncrc_ptr< CLightShaftsContextSceneNodeData >& data);
  ~CLightShaftsContextSceneNode() override;
  void PullTransferData(CScene& scene) override;

  // Null until it is loaded.
  const CMaterialInstanceData* GetLightMaskMaterialData() const;

  inline const CLightShaftsContextSceneNodeCreateData& GetParams() const { return mParams; } // the name is a guess

private:
  CLightShaftsContextSceneNodeCreateData mParams;
  rstl::single_ptr< CMaterialInstanceData > mLightMaskMaterial;
};
CHECK_SIZEOF(CLightShaftsContextSceneNode, 0xa8);
