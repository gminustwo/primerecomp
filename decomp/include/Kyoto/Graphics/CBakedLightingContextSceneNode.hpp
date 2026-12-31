#pragma once

#include "Kyoto/Graphics/CBakedLightingDataStorage.hpp"
#include "Kyoto/Graphics/CBakedLightingManager.hpp"
#include "Kyoto/Graphics/CContextSceneNode.hpp"
#include "Kyoto/Graphics/CContextSceneNodeCreateData.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

// The names of all fields here are guesses.
class CBakedLightingContextSceneNodeCreateData : public CContextSceneNodeCreateData {
public:
  CBakedLightingContextSceneNodeCreateData(const char* name, const rstl::ncrc_ptr< CBakedLightingDataStorage >& storage,
                                           bool wholeZone, const CAABox& zoneBounds, const CColor4f& modulation,
                                           int priority);
  ~CBakedLightingContextSceneNodeCreateData() override;

  rstl::ncrc_ptr< CBakedLightingDataStorage > mStorage;
  bool mWholeZone;
  CAABox mZoneBounds;
  CColor4f mModulationColor;
  int mPriority;
};
CHECK_SIZEOF(CBakedLightingContextSceneNodeCreateData, 0x48);

class CBakedLightingContextSceneNodeData : public CContextSceneNodeData {
public:
  CBakedLightingContextSceneNodeData();

  CColor4f mModulationColor;
  int mPriority;
};
CHECK_SIZEOF(CBakedLightingContextSceneNodeData, 0x20);

// Where a part of the scene gets its precomputed light from. While it is active the scene's manager knows it.
class CBakedLightingContextSceneNode : public CContextSceneNode {
public:
  CBakedLightingContextSceneNode(CScene& scene, TNodeId id, const CBakedLightingContextSceneNodeCreateData& createData,
                                 const rstl::ncrc_ptr< CBakedLightingContextSceneNodeData >& data);
  ~CBakedLightingContextSceneNode() override;
  void PullTransferData(CScene& scene) override;
  void RemovedFromScene(CScene& scene) override;

  const CBakedLightingDataStorage* GetStorage() const;
  const CAABox& GetLightProbeZoneBounds() const;
  const CAABox& GetLightProbeStorageBounds() const;
  const CColor4f& GetBakedLightingModulationColor() const;

  inline bool IsWholeZone() const { return mWholeZone; }
  inline int GetPriority() const { return mPriority; }

private:
  void RegisterContextNode(CScene& scene);
  void UnRegisterContextNode(CScene& scene);

  rstl::ncrc_ptr< CBakedLightingDataStorage > mStorage;
  rstl::optional_object< TBakedLightingContextSceneNodeHandle > mHandle;
  bool mWholeZone;
  CAABox mZoneBounds;
  CAABox mStorageBounds;
  CColor4f mModulationColor;
  int mPriority;
};
CHECK_SIZEOF(CBakedLightingContextSceneNode, 0x98);
