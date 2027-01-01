#pragma once

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CParticleVariables.hpp"
#include "Kyoto/TOneStatic.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/Player/CFidgetMP1.hpp"
#include "MetroidPrime/Player/CGrappleArmMP1.hpp"
#include "MetroidPrime/Player/CPlayerCameraBobMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/Weapons/GunController/SamusGun.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/intrusive_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/pair.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAuxWeaponMP1;
class CFinalInput;
class CGenDescription;
class CGunMotionMP1;
class CGunWeaponMP1;
class CIceBeamMP1;
class CManagedEmitterEffectModule;
class CPhazonBeamMP1;
class CPlasmaBeamMP1;
class CPowerBeamMP1;
class CWaveBeamMP1;

// Samus's arm cannon with everything it fires. The bits' names are the GameCube game's; the first
// one, mPenetrating, is new.
class CPlayerGunMP1 : public TOneStatic< CPlayerGunMP1 > {
public:
  enum EMissileMode { kMM_Inactive, kMM_Active };
  enum EBWeapon { kBW_Bomb, kBW_PowerBomb };
  enum EPhazonBeamState { kPBS_Inactive, kPBS_Entering, kPBS_Exiting, kPBS_Active };
  enum EChargePhase {
    kCP_NotCharging,
    kCP_ChargeRequested,
    kCP_RapidFire, // new; the name is a guess
    kCP_AnimAndSfx,
    kCP_FxGrowing,
    kCP_FxGrown,
    kCP_ComboXfer,
    kCP_ComboXferDone,
    kCP_ComboFire,
    kCP_ComboFireDone,
    kCP_ChargeCooldown,
    kCP_ChargeDone
  };
  enum ENextState {
    kNS_StatusQuo,
    kNS_EnterMissile,
    kNS_ExitMissile,
    kNS_MissileShotDone,
    kNS_MissileReload,
    kNS_ChangeWeapon,
    kNS_SetupBeam,
    kNS_Seven,
    kNS_EnterPhazonBeam,
    kNS_ExitPhazonBeam
  };
  enum EIdleState { kIS_NotIdle, kIS_Wander, kIS_Idle, kIS_Three, kIS_Four };
  // New in Remastered; the values are not known.
  enum EAimMode : int;
  enum EWeaponChangeDir : int;

  class CGunMorph {
  public:
    enum EGunState { kGS_InWipeDone, kGS_OutWipeDone, kGS_InWipe, kGS_OutWipe };
    enum EMorphEvent { kME_None, kME_InWipeDone, kME_OutWipeDone };
    enum EDir { kD_In, kD_Out, kD_Done };

    CGunMorph(float gunTransformTime, float holoHoldTime, float yLerp);

    EMorphEvent Update(float inY, float outY, float dt);
    void StartWipe(EDir dir);

    inline float GetYLerp() const { return mYLerp; }
    inline float GetTransitionFactor() const { return mTransitionFactor; }
    inline EGunState GetGunState() const { return mGunState; }
    inline void SetWeaponChanged() { mWeaponChanged = true; }

  private:
    float mYLerp;
    float mGunTransformTime;
    float mRemTime;
    float mSpeed;
    float mHoloHoldTime;
    float mRemHoldTime;
    float mTransitionFactor;
    EDir mDir;
    EGunState mGunState;
    bool mMorphing : 1;
    bool mWeaponChanged : 1;
  };
  CHECK_SIZEOF(CGunMorph, 0x28);

  class CMotionState {
  public:
    enum EMotionState { kMS_Zero, kMS_One, kMS_LockOn, kMS_CancelLockOn };
    enum EFireState { kFS_NotFiring, kFS_StartFire, kFS_Firing };

    inline CMotionState()
    : mExtendParabola(true)
    , mExtendParabolaDelayTimer(0.f)
    , mFireTime(0.f)
    , mCurExtendDist(0.f)
    , mCurRotation(0.f)
    , mRotationT(0.f)
    , mStartRotation(0.f)
    , mEndRotation(0.f)
    , mState(kMS_Zero)
    , mFireState(kFS_NotFiring) {}

    void Update(bool firing, float dt, CTransform4f& xf, CStateManager& mgr, CEntityMP1& entity,
                bool b);

    static inline void SetExtendDistance(float distance) { kGunExtendDistance = distance; }
    inline void SetState(EMotionState state) { mState = state; }

  private:
    static float kGunExtendDistance;

    bool mExtendParabola : 1;
    float mExtendParabolaDelayTimer;
    float mFireTime;
    float mCurExtendDist;
    float mCurRotation;
    float mRotationT;
    float mStartRotation;
    float mEndRotation;
    EMotionState mState;
    EFireState mFireState;
  };
  CHECK_SIZEOF(CMotionState, 0x28);

  CPlayerGunMP1(CStateManager& mgr, IMP1EntityBaseGOC& owner,
                rstl::intrusive_ptr< CParticleExternalData >& data);
  ~CPlayerGunMP1();

  void InitBeamData();
  void InitBombData(IMP1EntityBaseGOC& owner);
  void InitMuzzleData(CStateManager& mgr, IMP1EntityBaseGOC& owner,
                      rstl::intrusive_ptr< CParticleExternalData >& data);
  void InitCTData();
  void LoadHandAnimTokens();
  void AsyncLoadSuit(CStateManager& mgr);
  void AsyncLoadFidget(CStateManager& mgr);
  void UnLoadFidget();
  bool IsFidgetLoaded();
  void SetFidgetAnimBits(int animSet, bool beamOnly);

  void PreRender(CStateManager& mgr, const CFrustumPlanes& planes);
  void Render(const CStateManager& mgr, const CVector3f& pos, const CModelFlagsMPT& flags) const;
  void RenderEnergyDrainEffects(const CStateManager& mgr) const;
  bool IsUpperRightArmVisible(const CStateManager& mgr) const;
  bool IsRightHandVisible(const CStateManager& mgr) const;

  void Update(IMP1EntityBaseGOC& owner, float grappleSwingT, float cameraBobT, float dt,
              CStateManager& mgr);
  void UpdateTransform(float dt, const CStateManager& mgr);
  void UpdatePenetration(const CStateManager& mgr);
  void UpdateLeftArmTransform(const CModelDataMP1& mData, const CStateManager& mgr);
  void UpdateWeaponFire(float dt, CPlayerStateMP1& playerState, CStateManager& mgr,
                        CEntityMP1& entity);
  void UpdateChargeState(float dt, CStateManager& mgr, CEntityMP1& entity);
  void UpdateChargeRumbleTriggered(CStateManager& mgr);
  void UpdateGunIdle(bool inStrikeCooldown, float cameraBobT, float dt, CStateManager& mgr,
                     CEntityMP1& entity);
  void UpdateAuxWeapons(float dt, const CTransform4f& targetXf, CStateManager& mgr,
                        CEntityMP1& entity);
  void UpdateGunLight(const CTransform4f& xf, CStateManager& mgr);
  void UpdateGunHeatVisual(CStateManager& mgr, float dt);
  void UpdateGunChargeEffects(const CStateManager& mgr, float dt);
  void UpdateUnderWaterBubbles(CStateManager& mgr, float dt);
  void GenerateUnderWaterBubbles(CStateManager& mgr);
  void ResetGunChargeEffects();

  void ProcessInput(const CFinalInput& input, CStateManager& mgr);
  void ProcessGunMorph(float dt, CStateManager& mgr);
  void ProcessPhazonMorph(IMP1EntityBaseGOC& owner, float dt, CStateManager& mgr);
  void ProcessChargeState(int releasedStates, int pressedStates, CStateManager& mgr, float dt);
  void ProcessNormalState(int releasedStates, int pressedStates, CStateManager& mgr, float dt);
  bool InGunMode();

  void FirePrimary(float dt, CStateManager& mgr);
  void FireSecondary(float dt, CStateManager& mgr);
  void DropBomb(EBWeapon weapon, CStateManager& mgr);
  TUniqueId DropPowerBomb(CStateManager& mgr) const;
  void ActivateCombo(CStateManager& mgr);
  void AdjustFiringTransformForPenetration(const CStateManager& mgr, CTransform4f& xf) const;
  float CalculateWeaponFXScale(float t) const;
  TUniqueId GetHomingTargetId(const CStateManager& mgr);
  void CancelFiring(CStateManager& mgr, CEntityMP1& entity);
  void CancelLockOn();
  void StopChargeSound(CStateManager& mgr);
  void StopContinuousBeam(CStateManager& mgr, CEntityMP1& entity, bool b);
  void EnableChargeFx(CPlayerStateMP1::EChargeStage stage, CStateManager& mgr, CEntityMP1& entity);

  void Reset(CStateManager& mgr, bool b);
  void ResetNormal(CStateManager& mgr);
  void ResetCharge(CStateManager& mgr, bool resetBeam);
  void ResetCharged(float dt, CStateManager& mgr);
  void ResetBeamParams(CStateManager& mgr, CEntityMP1& entity, const CPlayerStateMP1& playerState,
                       bool playSelectionSfx);
  void ResetIdle(CStateManager& mgr, CEntityMP1& entity);
  void SwitchToRecoil(CStateManager& mgr, bool b);
  void ReturnToRestPose();
  void ReturnArmAndGunToDefault(CStateManager& mgr, CEntityMP1& entity, bool returnToDefault);
  void EnterFreeLook(CStateManager& mgr, CEntityMP1& entity);
  void EnterFidget(CStateManager& mgr, CEntityMP1& entity);
  void PlayAnim(SamusGun::ELegacyAnimType type, bool loop);
  void DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType type,
                       float dt);

  void ChangeWeapon(const CPlayerStateMP1& playerState, CStateManager& mgr, CEntityMP1& entity);
  void HandleWeaponChange(const CFinalInput& input, CStateManager& mgr, CEntityMP1& entity);
  void HandleBeamChange(const CFinalInput& input, CStateManager& mgr, CEntityMP1& entity);
  void HandlePhazonChange(CStateManager& mgr, CEntityMP1& entity);
  void MorphToPhazon(bool intoPhazon, CStateManager& mgr, const CPlayerStateMP1& playerState,
                     CEntityMP1& entity);
  void ActivatePhazonMessage(bool active);
  void PhazonColorRamp(bool in);
  void SetPrimaryWeapon(CGunWeaponMP1* weapon);
  void SetAimMode(EAimMode mode);
  CPlayerStateMP1::EBeamId GetNextBeamId(const CPlayerStateMP1& playerState, int beam,
                                                EWeaponChangeDir dir);

  bool IsRapidFireEnabled() const;
  float GetNextRapidFireTime() const;
  int GetMaxRapidFireShots() const;
  float GetChargePercentage() const;
  float GetChargeTriggeredPercentage() const;
  float GetChargeTriggeredTime() const;
  float GetChargeSoundTriggeredTime() const;
  float GetChargeRumbleTriggeredTime() const;
  float GetChargeWarmUpTime() const;
  float GetChargeFullTime() const;
  float GetBeamVelocity() const;
  float GetBombFuseTime() const;
  static float GetGunScale();

  void CreateGunLight(CStateManager& mgr);
  void DeleteGunLight(CStateManager& mgr);
  void SetGunLightActive(bool active, CStateManager& mgr);
  void TakeDamage(float damage, const CVector3f& location, CStateManager& mgr);
  void ReactToDamage(bool bigStrike, bool notFromMetroid, CStateManager& mgr, CEntityMP1& entity);
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr);
  void SetTransform(const CTransform4f& xf);
  CTransform4f ComputeGunModelViewTransform(const CStateManager& mgr) const;
  void GetLctrWithShake(CTransform4f& xfOut, const CModelDataMP1& mData,
                               const rstl::string& name, bool shake, bool dynamic);
  void SetCurrentAreaId(CStateManager& mgr, TAreaId area);
  void SetGunWeaponCurrentAreaId(rstl::single_ptr< CGunWeaponMP1 >& weapon,
                                        CStateManager& mgr, TAreaId area);

  rstl::single_ptr< ISlot >
  ConnectPhazonBeamStateChangedCallback(const TFunctorR< void, CStateManager&, const bool >& callback);
  rstl::single_ptr< ISlot > RS14_ConnectPowerBombStatusChangedCallback(
      const TFunctorR< void, CStateManager&, const TUniqueId& >& callback);

  // The game inlines these; the names are the GameCube game's or guesses.
  inline const CTransform4f& GetTransform() const { return mXf; }
  inline CTransform4f GetGunWorldTransform() const { return mGunWorldXf; } // the game copies it
  inline void SetAssistAimTransform(const CTransform4f& xf) { mAssistAimXf = xf; }
  inline const CTransform4f& GetAssistAimTransform() const { return mAssistAimXf; }
  inline CGrappleArmMP1& GrappleArm() { return *mGrappleArm; }
  inline const CGrappleArmMP1& GetGrappleArm() const { return *mGrappleArm; }
  inline const CAuxWeaponMP1& GetAuxWeapon() const { return *mAuxWeapon; }
  inline CAuxWeaponMP1& AuxWeapon() { return *mAuxWeapon; }
  inline CPlayerCameraBobMP1& CameraBob() { return mCameraBob; }
  inline bool GetNoGunBob() const { return mNoGunBob; }
  inline bool IsNotFidgeting() const { return mNotFidgeting; }
  inline int GetFiring() const { return mLastFireButtonStates; }
  inline int GetStateFlags() const { return mStateFlags; }
  inline CPlayerStateMP1::EBeamId GetPrimaryWeaponId() const { return mCurrentBeamId; }
  inline CPlayerStateMP1::EBeamId GetPrimaryDestWeaponId() const { return mNextBeamId; }
  inline EMissileMode GetMissileMode() const { return mMissileMode; }
  inline int GetBombsPending() const { return mBombCount; }
  inline float GetHoloTransitionFactor() const { return mMorph.GetTransitionFactor(); }
  inline TUniqueId GetPowerBombId() const { return mPowerBomb; }
  inline bool IsCharging() const { return mCharging; }
  inline bool IsBombReady() const { return mBombReady; }
  inline bool IsPowerBombReady() const { return mPowerBombReady; }
  inline void SetActorAttached(bool attached) { mActorAttached = attached; }

private:
  static const CVector3f kGunScaleVector;
  static const CPlayerStateMP1::EItemType mBeamArr[4];
  static const CPlayerStateMP1::EItemType mItemArr[2];
  static const CPlayerStateMP1::EItemType mComboArr[4];

  CAudioHandle mChargeSfx;
  CAudioHandle mInvalidSfx;
  CAudioHandle mPhazonBeamSfx;
  uint mLastFireButtonStates; // 1: fire or bomb, 2: missile or power bomb
  uint mPressedFireButtonStates;
  uint mFireButtonStates;
  int mStateFlags; // 1: beam, 2: missile, 4: missile ready, 8: morphing, 16: combo
  int mFidgetAnimBits;
  uint mRemainingMissiles;
  uint x24_;
  int mBombCount;
  int mRapidFireShots;
  CPlayerStateMP1::EBeamId mCurrentBeamId;
  CPlayerStateMP1::EBeamId mNextBeamId;
  uint mComboAmmoIdx;
  EMissileMode mMissileMode;
  CPlayerStateMP1::EBeamId mCurrentAuxBeam;
  EIdleState mIdleState;
  int mAnimSfxPitch;
  EChargePhase mChargePhase;
  EChargePhase mFirstChargePhase; // kCP_RapidFire or kCP_AnimAndSfx
  CPlayerStateMP1::EChargeStage mChargeState;
  uint x58_;
  ENextState mNextState;
  EPhazonBeamState mPhazonBeamState;
  float x64_;
  int mRapidFireStep; // guess
  float x6c_;
  float mChargeBeamFactor; // in seconds
  float x74_;
  float mComboXferTimer;
  float mChargeCooldownTimer;
  float mShakeX;
  float mShakeZ;
  float mBombFuseTime;
  float mBombDropDelayTime;
  float mBombTime;
  float x94_;
  float mGunStrikeCoolTimer;
  float mIdleWanderDelayTimer;
  float xa0_;
  float mGunMotionSpeedMult;
  float xa8_;
  float mShotSmokeStartTimer;
  float mRapidFireShotsDecayTimer;
  float mShotSmokeTimer;
  float mGunStrikeDelayTimer;
  float mEnterFreeLookDelayTimer;
  float mMuzzleEffectVisTimer;
  float mCooldown;
  float mDamageTimer;
  float mDamageT;
  float mDamageAmt;
  float mPhazonMorphT;
  float mMissileExitTimer;
  float mHeat; // guess
  CFidgetMP1 mFidget;
  CVector3f mDamageLocation;
  CTransform4f mXf;
  CTransform4f mBeamLocalXf;
  CTransform4f mElbowWorldXf;
  CTransform4f mAssistAimXf;
  CTransform4f mGunWorldXf;
  CTransform4f mGunLocalXf;
  CTransform4f mElbowLocalXf;
  TUniqueId mPlayerId;
  TUniqueId mPowerBomb;
  rstl::vector< CToken > mHandAnimTokens;
  CPlayerCameraBobMP1 mCameraBob;
  EAimMode mAimMode;
  float x3a0_; // three angles of the aim mode, in radians
  float x3a4_;
  float x3a8_;
  float mAimVerticalSpeed;
  float mAimHorizontalSpeed;
  rstl::pair< CObjectId, CAudioHandle > mAnimSfx;
  CGunMorph mMorph;
  CMotionState mMotionState;
  CAABox mHologramClipCube;
  CModelDataMP1 mRightHandModel;
  CGunWeaponMP1* mCurrentBeam;
  CGunWeaponMP1* mOutgoingBeam;
  CGunWeaponMP1* mLoadingBeam;
  CGunWeaponMP1* mNextBeam;
  rstl::single_ptr< CGunMotionMP1 > mGunMotion;
  rstl::single_ptr< CGrappleArmMP1 > mGrappleArm;
  rstl::single_ptr< CAuxWeaponMP1 > mAuxWeapon;
  rstl::single_ptr< CRainSplashGenMP1 > mRainSplashGenerator;
  rstl::single_ptr< CPowerBeamMP1 > mPowerBeam;
  rstl::single_ptr< CIceBeamMP1 > mIceBeam;
  rstl::single_ptr< CWaveBeamMP1 > mWaveBeam;
  rstl::single_ptr< CPlasmaBeamMP1 > mPlasmaBeam;
  rstl::single_ptr< CPhazonBeamMP1 > mPhazonBeam;
  rstl::reserved_vector< CGunWeaponMP1*, 4 > mSelectableBeams;
  rstl::single_ptr< ISlot > mUserEventConnection;
  rstl::auto_ptr< CParticleGen > mHoloTransitionGen;
  CVector3f x5a0_;
  rstl::auto_ptr< CParticleGen > mComboXferGen;
  rstl::reserved_vector< rstl::reserved_vector< TLockedToken< CGenDescription >, 3 >, 2 >
      mBombEffects;
  rstl::reserved_vector< rstl::optional_object< TLockedToken< CGenDescription > >, 5 >
      mAuxMuzzleEffects;
  rstl::reserved_vector< rstl::auto_ptr< CParticleGen >, 5 > mAuxMuzzleGenerators;
  TToken< CGenDescription > mUnderWaterBubblesDesc;
  rstl::single_ptr< CManagedEmitterEffectModule > mUnderWaterBubbles;
  float mUnderWaterBubblesTimer;
  float x76c_; // turns to the cursor, in seconds
  CDataEnumValue x770_;
  float x774_; // a time; 0.5 when free look starts again
  CVector2f x778_;
  float x780_;
  bool mPenetrating : 1;
  bool mCoolingCharge : 1;
  bool mChargeEffectVisible : 1;
  bool mComboFiring : 1;
  bool mChargeAnimStarted : 1;
  bool mReadyForShot : 1;
  bool mLockedOn : 1;
  bool mRequestReturnToDefault : 1;
  bool mInRestPose : 1;
  bool mNotFidgeting : 1;
  bool x785_2_ : 1;
  bool x785_3_ : 1;
  bool x785_4_ : 1;
  bool mPhazonBeamActive : 1;
  bool mPointBlankWorldSurface : 1;
  bool mCanShowAuxMuzzleEffect : 1;
  bool mInFreeLook : 1;
  bool mCharging : 1;
  bool mGunMotionFidgeting : 1;
  bool mAnimPlaying : 1;
  bool mUnderwater : 1;
  bool mRequestImmediateRecharge : 1;
  bool mFrozen : 1;
  bool mInBigStrike : 1;
  bool mGunMotionInFidgetBasePosition : 1;
  bool mCanFirePhazon : 1;
  bool mInPhazonBeam : 1;
  bool mPhazonBeamMorphing : 1;
  bool mIntoPhazonBeam : 1;
  bool mBombReady : 1;
  bool mPowerBombReady : 1;
  bool mInPhazonPool : 1;
  bool mActorAttached : 1;
  bool x789_;
  bool mNoGunBob; // guess
  CVector3f x78c_;
  SParticleVarColorHandle mGunLightColor;
  CColor4f x79c_;
  TSignalR< void, CStateManager&, const bool > mPhazonBeamStateChanged;
  TSignalR< void, CStateManager&, const TUniqueId& > mPowerBombStatusChanged;

  friend struct SPlayerGunMP1Layout;
};
CHECK_SIZEOF(CPlayerGunMP1, 0x800);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SPlayerGunMP1Layout {
  CHECK_OFFSETOF(CPlayerGunMP1, mCurrentBeamId, 0x30);
  CHECK_OFFSETOF(CPlayerGunMP1, mBombFuseTime, 0x88);
  CHECK_OFFSETOF(CPlayerGunMP1, mFidget, 0xe0);
  CHECK_OFFSETOF(CPlayerGunMP1, mXf, 0x124);
  CHECK_OFFSETOF(CPlayerGunMP1, mAssistAimXf, 0x1b4);
  CHECK_OFFSETOF(CPlayerGunMP1, mPlayerId, 0x274);
  CHECK_OFFSETOF(CPlayerGunMP1, mCameraBob, 0x290);
  CHECK_OFFSETOF(CPlayerGunMP1, mAnimSfx, 0x3b4);
  CHECK_OFFSETOF(CPlayerGunMP1, mMorph, 0x3c8);
  CHECK_OFFSETOF(CPlayerGunMP1, mHologramClipCube, 0x418);
  CHECK_OFFSETOF(CPlayerGunMP1, mCurrentBeam, 0x4f8);
  CHECK_OFFSETOF(CPlayerGunMP1, mGrappleArm, 0x520);
  CHECK_OFFSETOF(CPlayerGunMP1, mSelectableBeams, 0x560);
  CHECK_OFFSETOF(CPlayerGunMP1, mHoloTransitionGen, 0x590);
  CHECK_OFFSETOF(CPlayerGunMP1, mBombEffects, 0x5c0);
  CHECK_OFFSETOF(CPlayerGunMP1, mAuxMuzzleEffects, 0x668);
  CHECK_OFFSETOF(CPlayerGunMP1, mAuxMuzzleGenerators, 0x6f8);
  CHECK_OFFSETOF(CPlayerGunMP1, mUnderWaterBubbles, 0x760);
  CHECK_OFFSETOF(CPlayerGunMP1, x770_, 0x770);
  CHECK_OFFSETOF(CPlayerGunMP1, x789_, 0x789);
  CHECK_OFFSETOF(CPlayerGunMP1, mGunLightColor, 0x798);
  CHECK_OFFSETOF(CPlayerGunMP1, mPhazonBeamStateChanged, 0x7b0);
};
#pragma clang diagnostic pop
