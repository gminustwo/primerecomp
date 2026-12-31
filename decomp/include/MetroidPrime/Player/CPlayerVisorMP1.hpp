#pragma once

#include "GuiSys/CGuiModelSceneNodeProxy.hpp"
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "MetroidPrime/Cameras/CCameraFilterMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"

class CObjectId;
class CSceneProxy;
class CStateManager;
class CTargetingManagerMP1;
class CTexture;
class IObjectStore;

// What the visors put over the picture: the scan window, the icons on what can be scanned, filters. The names are the
// GameCube game's.
class CPlayerVisorMP1 {
public:
  enum EScanWindowState { kSWS_NotInScanVisor, kSWS_Idle, kSWS_Scan };

  CPlayerVisorMP1(const CStateManager& mgr);
  ~CPlayerVisorMP1();

  float GetDesiredViewportScaleX(const CStateManager& mgr) const;
  float GetDesiredViewportScaleY(const CStateManager& mgr) const;
  CColor4f GetScanWindowColor(const CStateManager& mgr) const;
  void Update(float dt, CStateManager& mgr);
  void Draw(const CStateManager& mgr, const CTargetingManagerMP1* targeting) const;
  void Touch(IObjectStore& store, const CObjectId& area, const rstl::ncrc_ptr< CSceneProxy >& scene);

private:
  struct SScanObjectIndicatorInfo {
    inline SScanObjectIndicatorInfo(TUniqueId id, float timer, float inRangeTimer)
    : mObjectId(id), mTimer(timer), mInRangeTimer(inRangeTimer), mVisibility(0.f), mInBox(false) {}

    TUniqueId mObjectId;
    float mTimer;
    float mInRangeTimer; // 0 in range, 1 out of it
    float mVisibility;  // the name is a guess
    bool mInBox;
  };
  CHECK_SIZEOF(SScanObjectIndicatorInfo, 0x14);

  bool BuildSceneNodeProxy(IObjectStore& store, const CObjectId& area, const rstl::ncrc_ptr< CSceneProxy >& scene,
                           const char* name, rstl::ncrc_ptr< CGuiModelSceneNodeProxy >& node);
  void BeginTransitionOut();
  void FinishTransitionOut(const CStateManager& mgr);
  void BeginTransitionIn(const CStateManager& mgr);
  void FinishTransitionIn();
  void UpdateCurrentVisor(float transitionFactor);
  void UpdateScanWindow(float dt, const CStateManager& mgr);
  void DrawXRayEffect(const CStateManager& mgr) const;
  void DrawThermalEffect(const CStateManager& mgr) const;
  void DrawScanEffect(const CStateManager& mgr, const CTargetingManagerMP1* targeting) const;
  void DrawScanObjectIndicators(const CStateManager& mgr) const;
  EScanWindowState GetDesiredScanWindowState(const CStateManager& mgr) const;
  void UpdateScanObjectIndicators(const CStateManager& mgr, float dt);
  int FindCachedInactiveScanTarget(TUniqueId id) const;
  int FindEmptyInactiveScanTarget() const;

  bool mIconsLoaded; // the name is a guess
  rstl::reserved_vector< CVector2f, 3 > mScanWindowSizes; // by state
  CPlayerStateMP1::EPlayerVisorMP1 mCurrentVisor;
  CPlayerStateMP1::EPlayerVisorMP1 mNextVisor;
  uchar mVisorSfxVolume;
  bool mVisorTransitioning : 1;
  bool x29_1_ : 1;
  bool mColorAssistIcons : 1; // the name is a guess
  float mScanTimer;
  float mScanDimInterp;
  EScanWindowState mPrevState;
  EScanWindowState mNextState;
  float mWindowInterpDuration;
  float mWindowInterpTimer;
  float mScanMagInterp;
  CMatrix4f mViewport;
  CAudioHandle mVisorLoopSfx;
  CAudioHandle mScanningLoopSfx;
  NCameraFilterMP1::CCameraFilterPass mScanDim;
  NCameraFilterMP1::CCameraBlurPass mXrayBlur;
  float mViewportScaleX;
  float mViewportScaleY;
  int x144_;
  rstl::ncrc_ptr< CGuiModelSceneNodeProxy > mScanIconNoncritical;
  rstl::ncrc_ptr< CGuiModelSceneNodeProxy > mScanIconCritical;
  rstl::reserved_vector< SScanObjectIndicatorInfo, 64 > mScanTargets;
  TCachedToken< CTexture > mXrayPalette;
  float mScanFrameColorInterp;
  float mScanFrameColorImpulseInterp;

  friend struct SPlayerVisorMP1Layout;
};
CHECK_SIZEOF(CPlayerVisorMP1, 0x690);
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SPlayerVisorMP1Layout {
  CHECK_OFFSETOF(CPlayerVisorMP1, mCurrentVisor, 0x20);
  CHECK_OFFSETOF(CPlayerVisorMP1, mScanMagInterp, 0x44);
  CHECK_OFFSETOF(CPlayerVisorMP1, mVisorLoopSfx, 0x88);
  CHECK_OFFSETOF(CPlayerVisorMP1, mXrayBlur, 0x120);
  CHECK_OFFSETOF(CPlayerVisorMP1, mScanIconNoncritical, 0x148);
  CHECK_OFFSETOF(CPlayerVisorMP1, mScanTargets, 0x168);
  CHECK_OFFSETOF(CPlayerVisorMP1, mXrayPalette, 0x670);
};
#pragma clang diagnostic pop
