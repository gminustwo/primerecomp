#pragma once

#include "Kyoto/Graphics/AmbientLighting.hpp"
#include "Kyoto/Graphics/CContextSceneNode.hpp"
#include "Kyoto/Graphics/CContextSceneNodeCreateData.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

// Light from everywhere, from one color below to another above. The names of the fields are guesses.
class CGradientAmbientContextSceneNodeCreateData : public CContextSceneNodeCreateData {
public:
  CGradientAmbientContextSceneNodeCreateData(const char* name, const NAmbientLighting::SGradientAmbientData& gradient);

  NAmbientLighting::SGradientAmbientData mGradient;
};
CHECK_SIZEOF(CGradientAmbientContextSceneNodeCreateData, 0x38);

class CGradientAmbientContextSceneNodeData : public CContextSceneNodeData {
public:
  CGradientAmbientContextSceneNodeData();

  NAmbientLighting::SGradientAmbientData mGradient;
};
CHECK_SIZEOF(CGradientAmbientContextSceneNodeData, 0x38);

class CGradientAmbientContextSceneNode : public CContextSceneNode {
public:
  CGradientAmbientContextSceneNode(CScene& scene, TNodeId id,
                                   const CGradientAmbientContextSceneNodeCreateData& createData,
                                   const rstl::ncrc_ptr< CGradientAmbientContextSceneNodeData >& data);
  ~CGradientAmbientContextSceneNode() override;
  void PullTransferData(CScene& scene) override;

  inline const NAmbientLighting::SGradientAmbientData& GetGradient() const { return mGradient; } // the name is a guess

private:
  NAmbientLighting::SGradientAmbientData mGradient;
};
CHECK_SIZEOF(CGradientAmbientContextSceneNode, 0x60);
