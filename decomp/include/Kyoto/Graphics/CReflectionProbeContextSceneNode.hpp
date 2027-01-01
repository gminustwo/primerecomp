#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CContextSceneNode.hpp"
#include "Kyoto/Graphics/CContextSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CReflectionProbe.hpp"
#include "Kyoto/Graphics/CReflectionProbeData.hpp"
#include "Kyoto/Graphics/CReflectionProbeManager.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

enum EReflectionProbeDebug { kRPD_Last = 3 }; // the name of the value is a guess
typedef rstl::enum_bit_field< EReflectionProbeDebug, uchar, kRPD_Last > TReflectionProbeDebugMask;

// The names of the fields are guesses.
class CReflectionProbeContextSceneNodeCreateData : public CContextSceneNodeCreateData {
public:
  CReflectionProbeContextSceneNodeCreateData(const char* name, int storeId, const CObjectId& areaId,
                                             const CObjectId& probeId, const CVector3f& capturePosition,
                                             const CAABox& bounds, float padding, int priority, float intensityMin,
                                             float intensityMax);

  int mStoreId;
  CObjectId mAreaId;
  CObjectId mProbeId;
  CVector3f mCapturePosition;
  CAABox mBounds;
  float mPadding; // around the bounds
  int mPriority;
  float mIntensityMin; // both times what the probe's file says
  float mIntensityMax;
};
CHECK_SIZEOF(CReflectionProbeContextSceneNodeCreateData, 0x60);

// The names of the fields are guesses.
struct SReflectionProbeTransferData {
  SReflectionProbeTransferData();
  explicit SReflectionProbeTransferData(const CVector3f& capturePosition);

  CVector3f mCapturePosition;
  TReflectionProbeDebugMask mDebugMask;
};
CHECK_SIZEOF(SReflectionProbeTransferData, 0x10);

class CReflectionProbeContextSceneNodeData final : public CContextSceneNodeData {
public:
  explicit CReflectionProbeContextSceneNodeData(const SReflectionProbeTransferData& data);

  SReflectionProbeTransferData mTransfer;
};
CHECK_SIZEOF(CReflectionProbeContextSceneNodeData, 0x20);

// A picture of the surroundings, for what reflects them inside a box. The names of the fields are guesses.
class CReflectionProbeContextSceneNode final : public CContextSceneNode {
public:
  CReflectionProbeContextSceneNode(CScene& scene, TNodeId id,
                                   const CReflectionProbeContextSceneNodeCreateData& createData,
                                   const rstl::ncrc_ptr< CReflectionProbeContextSceneNodeData >& data);
  ~CReflectionProbeContextSceneNode() override;
  void PullTransferData(CScene& scene) override;
  void RemovedFromScene(CScene& scene) override;
  void PostPullTransferData(CScene& scene) override;

  CReflectionProbe& ReflectionProbe();
  const CReflectionProbe& GetReflectionProbe() const;

private:
  // The name is a guess.
  struct SProbeData {
    inline explicit SProbeData(const TCachedToken< NBakedLighting::CReflectionProbeData >& token)
    : mReady(false)
    , mToken(token) {
      mToken.Lock();
    }

    bool mReady; // the probe has been told
    TCachedToken< NBakedLighting::CReflectionProbeData > mToken;
  };

  void UpdateTokenReadiness();
  void RegisterProbe(CScene& scene);
  void UnregisterProbe(CScene& scene);

  CReflectionProbe mProbe;
  TReflectionProbeHandle mHandle;
  bool mRegistered;
  SProbeData mProbeData;
  int mStoreId;
  CObjectId mAreaId;
  float mIntensityMin;
  float mIntensityMax;
};
CHECK_SIZEOF(CReflectionProbeContextSceneNode, 0x1f8);
