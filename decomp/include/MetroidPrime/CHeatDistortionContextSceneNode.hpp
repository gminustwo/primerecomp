#pragma once

#include "Kyoto/Graphics/CContextSceneNode.hpp"
#include "Kyoto/Graphics/CContextSceneNodeCreateData.hpp"
#include "MetroidPrime/SHeatDistortionData.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

// Hot air that bends the picture. The names of the fields are guesses.
class CHeatDistortionContextSceneNodeCreateData : public CContextSceneNodeCreateData {
public:
  CHeatDistortionContextSceneNodeCreateData(const CContextSceneNodeCreateData& other);
};
CHECK_SIZEOF(CHeatDistortionContextSceneNodeCreateData, 0x8);

class CHeatDistortionContextSceneNodeData final : public CContextSceneNodeData {
public:
  CHeatDistortionContextSceneNodeData();

  SHeatDistortionData mDistortion;
};
CHECK_SIZEOF(CHeatDistortionContextSceneNodeData, 0x38);

class CHeatDistortionContextSceneNode final : public CContextSceneNode {
public:
  CHeatDistortionContextSceneNode(CScene& scene, TNodeId id,
                                  const CHeatDistortionContextSceneNodeCreateData& createData,
                                  const rstl::ncrc_ptr< CHeatDistortionContextSceneNodeData >& data);
  ~CHeatDistortionContextSceneNode() override;
  void PullTransferData(CScene& scene) override;

  inline const SHeatDistortionData& GetHeatDistortionData() const { return mDistortion; }

private:
  SHeatDistortionData mDistortion;
};
CHECK_SIZEOF(CHeatDistortionContextSceneNode, 0x60);
