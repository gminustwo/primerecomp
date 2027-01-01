#pragma once

#include "Kyoto/Graphics/CContextSceneNode.hpp"
#include "Kyoto/Graphics/CContextSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CRenderPass_ChromaticAberration.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

// Colors that come apart towards the edges of the picture. The names of the fields are guesses.
class CChromaticAberrationContextSceneNodeCreateData : public CContextSceneNodeCreateData {
public:
  CChromaticAberrationContextSceneNodeCreateData(const char* name);
};
CHECK_SIZEOF(CChromaticAberrationContextSceneNodeCreateData, 0x8);

class CChromaticAberrationContextSceneNodeData final : public CContextSceneNodeData {
public:
  CChromaticAberrationContextSceneNodeData();
  ~CChromaticAberrationContextSceneNodeData() override;

  SChromaticAberrationParams mParams;
};
CHECK_SIZEOF(CChromaticAberrationContextSceneNodeData, 0x20);

class CChromaticAberrationContextSceneNode final : public CContextSceneNode {
public:
  CChromaticAberrationContextSceneNode(CScene& scene, TNodeId id,
                                       const CChromaticAberrationContextSceneNodeCreateData& createData,
                                       const rstl::ncrc_ptr< CChromaticAberrationContextSceneNodeData >& data);
  ~CChromaticAberrationContextSceneNode() override;
  void PullTransferData(CScene& scene) override;

  inline const SChromaticAberrationParams& GetParams() const { return mParams; }

private:
  SChromaticAberrationParams mParams;
};
CHECK_SIZEOF(CChromaticAberrationContextSceneNode, 0x48);
