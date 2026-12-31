#pragma once

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CParticleVariables.hpp"
#include "Kyoto/TAverage.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// What the levels need and no other object does.
class CScriptSpecialFunctionMP1 : public CActorMP1 {
public:
  enum ESpecialFunction : int {
    kSF_What = 0,
    kSF_PlayerFollowLocator = 1,
    kSF_SpinnerController = 2,
    kSF_ObjectFollowLocator = 3,
    kSF_ChaffTarget = 4,
    kSF_InventoryActivator = 5,
    kSF_MapStation = 6,
    kSF_SaveStation = 7,
    kSF_IntroBossRingController = 8,
    kSF_ViewFrustumTester = 9,
    kSF_ShotSpinnerController = 10,
    kSF_EscapeSequence = 11,
    kSF_BossEnergyBar = 12,
    kSF_EndGame = 13,
    kSF_HUDFadeIn = 14,
    kSF_CinematicSkip = 15,
    kSF_ScriptLayerController = 16,
    kSF_RainSimulator = 17,
    kSF_AreaDamage = 18,
    kSF_ObjectFollowObject = 19,
    kSF_RedundantHintSystem = 20,
    kSF_DropBomb = 21,
    kSF_ScaleActor = 22,
    kSF_MissileStation = 23,
    kSF_Billboard = 24,
    kSF_PlayerInAreaRelay = 25,
    kSF_HUDTarget = 26,
    kSF_FogFader = 27,
    kSF_EnterLogbook = 28,
    kSF_PowerBombStation = 29,
    kSF_Ending = 30,
    kSF_FusionRelay = 31,
    kSF_WeaponSwitch = 32,
    kSF_ObjectFollowLocatorPostThink = 33, // the name is a guess
    kSF_RadialDamage = 47,                 // the GameCube game had its fog volume here and these three one further
    kSF_EnvFxDensityController = 48,
    kSF_RumbleEffect = 49
  };
  enum ESpinnerControllerMode { kSCM_Zero, kSCM_One };
  enum ERingState { kRS_Scramble, kRS_Rotate, kRS_Stopped, kRS_Breakup };

  struct SRingController {
    inline SRingController(TUniqueId id, float rotateSpeed, bool reachedTarget)
    : mId(id), mRotateSpeed(rotateSpeed), mReachedTarget(reachedTarget), xc_(0.f, 0.f, 0.f) {}

    TUniqueId mId;
    float mRotateSpeed;
    bool mReachedTarget;
    CVector3f xc_;
  };
  // The effects around a ring. The names are guesses.
  struct SRingEffect {
    inline SRingEffect()
    : mRing(kInvalidUniqueId)
    , mBreakup(kInvalidUniqueId)
    , mRingBreakup(CParticleVariablesDescription::CreateInvalidHandleInternal())
    , mBreakupBreakup(CParticleVariablesDescription::CreateInvalidHandleInternal())
    , mRingMotion(CParticleVariablesDescription::CreateInvalidHandleInternal())
    , mMotion(1.f) {}

    TUniqueId mRing;
    TUniqueId mBreakup;
    SParticleVarRealHandle mRingBreakup; // both effects learn how far the rings have broken up
    SParticleVarRealHandle mBreakupBreakup;
    SParticleVarRealHandle mRingMotion;
    float mMotion; // from 0 to 1
  };

  CScriptSpecialFunctionMP1(const CEntityInfoMP1& info, const CTransform4f& xf, ESpecialFunction function,
                            const rstl::string& name, float f1, float f2, float f3, float f4, const CVector3f& vec,
                            const CColor4f& color, const CDamageInfoMP1& damageInfo, CObjectId area, const CGuid& layer,
                            CPlayerStateMP1::EItemType item, CObjectId sfx1, CObjectId sfx2, CObjectId sfx3,
                            TUniqueId rumble);
  ~CScriptSpecialFunctionMP1() override;

  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId id, CStateManager& mgr) override;
  void PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;

  bool CanSkipCinematic(const CStateManager& mgr) const;
  void SkipCinematic(CStateManager& mgr);

private:
  void OnPostThink(float dt, CStateManager& mgr);
  void ThinkPlayerFollowLocator(float dt, CStateManager& mgr);
  void ThinkSpinnerController(float dt, CStateManager& mgr, ESpinnerControllerMode mode);
  void ThinkObjectFollowLocator(float dt, CStateManager& mgr);
  void ThinkObjectFollowObject(float dt, CStateManager& mgr);
  void ThinkChaffTarget(float dt, CStateManager& mgr);
  void ThinkSaveStation(CStateManager& mgr);
  void ThinkIntroBossRingController(float dt, CStateManager& mgr);
  void ThinkRainSimulator(CStateManager& mgr);
  void ThinkAreaDamagePlayer(float dt, CStateManager& mgr);
  void ThinkScaleObject(float dt, CStateManager& mgr);
  void ThinkPlayerInAreaRelay(float dt, CStateManager& mgr);
  void RingScramble(CStateManager& mgr);
  int ClassifyEnding(const CStateManager& mgr);
  void PlayLoopedSound(CAudioHandle& handle, CObjectId id, const CTransform4f& xf, uchar volume, float pitch);
  void StopLoopedSound(CAudioHandle& handle);

  rstl::single_ptr< ISlot > mPostThink;
  ESpecialFunction mFunction;
  rstl::string mLocatorName;
  float mFloat1; // what these four are depends on the function
  float mFloat2;
  float mFloat3;
  float mFloat4;
  CVector3f mVector;
  CColor4f mColor;
  CDamageInfoMP1 mDamageInfo;
  float mSpinnerPhase;
  CTransform4f mSpinnerInitialXf;
  float mShotImpulse;
  CObjectId mSfx1;
  CObjectId mSfx2;
  CObjectId mSfx3;
  CAudioHandle mSfx1Handle;
  CAudioHandle mSfx2Handle;
  CAudioHandle mSfx3Handle;
  CAudioHandle x2e0_;
  uint x2e4_;
  float mSpinImpulse;
  TAverage< float > mVolumeAverage;
  float mChaffTimer;
  rstl::vector< SRingController > mRings;
  rstl::vector< SRingEffect > mRingEffects;
  ERingState mRingState;
  CVector3f mRingRotateTarget;
  float mBreakupTime;
  bool mRingReverse;
  CObjectId mLayerArea;
  CGuid mLayer;
  CPlayerStateMP1::EItemType mItem;
  rstl::optional_object< CAABox > mTouchBounds;
  TUniqueId mRumble; // a CRumbleEffectMP1GOC
  bool mSpinnerInitializedXf : 1;
  bool mSpinnerCanMove : 1;
  bool mSfx2Played : 1;
  bool mSfx3Played : 1;
  bool mMoveSlaves : 1; // the platform's slaves go where its animation takes it
  bool mFrustumEntered : 1;
  bool mFrustumExited : 1;
  bool mInFrustum : 1;
  bool mInAreaDamage : 1;
  bool mDoSave : 1;
  bool mPlayerInArea : 1;
  bool mDisplayBillboard : 1;
  bool mIsSubtitle : 1; // guess: the billboard's text belongs to the narration

  friend struct SScriptSpecialFunctionMP1Layout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SScriptSpecialFunctionMP1Layout {
  CHECK_OFFSETOF(CScriptSpecialFunctionMP1, mPostThink, 0x1e8);
  CHECK_OFFSETOF(CScriptSpecialFunctionMP1, mLocatorName, 0x1f8);
  CHECK_OFFSETOF(CScriptSpecialFunctionMP1, mDamageInfo, 0x23c);
  CHECK_OFFSETOF(CScriptSpecialFunctionMP1, mSpinnerPhase, 0x26c);
  CHECK_OFFSETOF(CScriptSpecialFunctionMP1, mSfx1, 0x2a4);
  CHECK_OFFSETOF(CScriptSpecialFunctionMP1, mSfx1Handle, 0x2d4);
  CHECK_OFFSETOF(CScriptSpecialFunctionMP1, mVolumeAverage, 0x2f0);
  CHECK_OFFSETOF(CScriptSpecialFunctionMP1, mRings, 0x320);
  CHECK_OFFSETOF(CScriptSpecialFunctionMP1, mRingState, 0x340);
  CHECK_OFFSETOF(CScriptSpecialFunctionMP1, mLayerArea, 0x358);
  CHECK_OFFSETOF(CScriptSpecialFunctionMP1, mTouchBounds, 0x37c);
  CHECK_OFFSETOF(CScriptSpecialFunctionMP1, mRumble, 0x398);
};
#pragma clang diagnostic pop
CHECK_SIZEOF(CScriptSpecialFunctionMP1, 0x3c0);
CHECK_SIZEOF(CScriptSpecialFunctionMP1::SRingController, 0x18);
CHECK_SIZEOF(CScriptSpecialFunctionMP1::SRingEffect, 0x14);
