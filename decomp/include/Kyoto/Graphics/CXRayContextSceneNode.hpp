#pragma once

#include "Kyoto/Graphics/CContextSceneNode.hpp"
#include "Kyoto/Graphics/CContextSceneNodeCreateData.hpp"
#include "types.h"

// How the X-Ray Visor shows a room. The names of the structure and the fields are guesses.
struct SXRayData {
  SXRayData();

  float mDepthHigh;
  float mDepthLow;
  float mBackgroundGamma;
  float mShadowMod;
  bool x10_;
};
CHECK_SIZEOF(SXRayData, 0x14);

class CXRayContextSceneNodeCreateData : public CContextSceneNodeCreateData {
public:
  CXRayContextSceneNodeCreateData(const CContextSceneNodeCreateData& other);
};

class CXRayContextSceneNodeData final : public CContextSceneNodeData {
public:
  CXRayContextSceneNodeData();

  SXRayData mData;
};
CHECK_SIZEOF(CXRayContextSceneNodeData, 0x20);

class CXRayContextSceneNode final : public CContextSceneNode {
public:
  static const ushort kListId = 16; // the name is a guess

  CXRayContextSceneNode(CScene& scene, TNodeId id, const CXRayContextSceneNodeCreateData& createData,
                        const rstl::ncrc_ptr< CXRayContextSceneNodeData >& data);
  ~CXRayContextSceneNode() override;
  void PullTransferData(CScene& scene) override;

  inline const SXRayData& GetXRayData() const { return mXRayData; } // the name is a guess

private:
  SXRayData mXRayData;
};
CHECK_SIZEOF(CXRayContextSceneNode, 0x48);
