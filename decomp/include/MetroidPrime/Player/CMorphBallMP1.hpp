#pragma once

#include "Collision/CCollidableSphere.hpp"
#include "Collision/CCollisionInfoList.hpp"
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CColor4i.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CParticleVariables.hpp"
#include "Kyoto/TOneStatic.hpp"
#include "Kyoto/TReservedAverage.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/ScriptTypes.hpp"
#include "rstl/array.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_circular_buffer.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CElementGen;
class CFinalInput;
class CGameArea;
class CGenDescription;
class CManagedEmitterEffectModule;
class CMaterialListMP1;
class CParticleSwoosh;
class CRainSplashGenMP1;
class CScriptWaterMP1;
class CSimpleShadowMP1;
class CSwooshDescription;
class ICollisionFilter;
class ISkinnedModelSurfaceDataMPT;

// The player as a ball: how it rolls, what it sticks to and everything that glows on it.
class CMorphBallMP1 : public TOneStatic< CMorphBallMP1 > {
public:
  // What the ball stirs up, by the ground's material. The names of the values are guesses.
  enum EBallParticleWake {
    kBPW_None = -1,
    kBPW_Phazon,
    kBPW_PhazonOrange,
    kBPW_Dirt,
    kBPW_Lava,
    kBPW_Snow,
    kBPW_Mud,
    kBPW_Sand,
    kBPW_Rain,
  };
  enum EBallBoostState { kBBS_BoostAvailable, kBBS_BoostDisabled };
  enum ESpiderBallState { kSBS_Inactive, kSBS_Active };
  enum EBombJumpState { kBJS_BombJumpAvailable, kBJS_BombJumpDisabled };
  enum EFluidState { kFS_InAir, kFS_InFluid }; // guesses: one of two columns of the glow's tables
  enum EWaterRippleValue : int;

  // A model of the ball: which character and which of its animations.
  struct SBallModelInfo {
    ~SBallModelInfo();

    const char* mCharacter;
    CStringHashedCase mAnimation;
  };
  CHECK_SIZEOF(SBallModelInfo, 0x28);

  // Six variables of the inner glow's effect.
  struct CParticleVariableHandles {
    void Initialize(const CElementGen& gen, const CGuid& a, const CGuid& b, const CGuid& c,
                    const CGuid& d, const CGuid& e, const CGuid& f);
    void BindReal32(CElementGen& gen, float a, float b, float c, float d, float e, float f);

    SParticleVarRealHandle mHandles[6];
  };
  CHECK_SIZEOF(CParticleVariableHandles, 0xc);

  CMorphBallMP1(CStateManager& mgr, CPlayerMP1& player, float radius,
                const rstl::ncrc_ptr< CSceneProxy >& sceneProxy);
  static CModelDataMP1* GetMorphBallModel(CStateManager& mgr, IMP1EntityBaseGOC& owner,
                                          const SBallModelInfo& info, float radius);
  float GetBallRadius() const;
  inline const rstl::single_ptr< CModelDataMP1 >& GetTransitionShell(int which) const { return mTransitionShells[which]; }
  void InitBallParticleWakes();
  ~CMorphBallMP1();
  float GetBallTouchRadius() const;
  float ForwardInput(const CStateManager& mgr, const CFinalInput& input) const;
  bool IsMovementAllowed() const;
  void ComputeBallMovement(const CFinalInput& input, CStateManager& mgr, float dt);
  void CheckSpringBallJump(const CFinalInput& input, CStateManager& mgr);
  void ComputeBoostBallMovement(const CFinalInput& input, CStateManager& mgr, float dt);
  void ComputeMarioMovement(const CFinalInput& input, CStateManager& mgr, float dt);
  void SetDisableSpiderBallTime(float time);
  float GetDisableSpiderBallTime() const;
  void SetTimeSinceBombJump(float time);
  void UpdateSpiderBall(const CFinalInput& input, CStateManager& mgr, float dt);
  void SetSpiderBallSwingingState(bool active);
  bool CheckForSwitchToSpiderBallSwinging(CStateManager& mgr) const;
  void ApplySpiderBallSwingingForces(const CFinalInput& input, CStateManager& mgr, float dt);
  void ApplySpiderBallRollForces(const CFinalInput& input, CStateManager& mgr, float dt);
  float GetSpiderBallControllerMovement(const CStateManager& mgr, const CFinalInput& input) const;
  void UpdateSpiderBallSwingControllerMovementTimer(float movement, float dt);
  float GetSpiderBallSwingControllerMovementScalar() const;
  CVector3f GetSpiderBallControllerMovementWR(const CFinalInput& input,
                                              const CStateManager& mgr) const;
  static CTransform4f GetCameraTransform(const CStateManager& mgr);
  static CVector3f MakeControllerMovementWR_Right_Forward(const CVector2f& movement,
                                                          const CStateManager& mgr);
  static CVector3f MakeControllerMovementWR_Right_Up(const CVector2f& movement,
                                                     const CStateManager& mgr);
  CVector2f GetControllerMovement(const CStateManager& mgr, const CFinalInput& input) const;
  void ResetSpiderBallRollCachedMovementDirection();
  CTransform4f GetBallToWorld() const;
  bool FindClosestSpiderBallWaypoint(CStateManager& mgr, const CVector3f& ballCenter,
                                     CVector3f& closestPoint, CVector3f& interpDeltaBetweenPoints, CVector3f& deltaBetweenPoints, float& distance, CVector3f& normal, bool& isSurface, CTransform4f& surfaceTransform) const;
  CVector2f CalculateSpiderBallAttractionSurfaceForces(const CFinalInput& input,
                                                       CStateManager& mgr, const CTransform4f& surfaceXf) const;
  float BallTurnInput(const CStateManager& mgr, const CFinalInput& input) const;
  void ResetSpiderBallSwingControllerMovementTimer();
  void CreateSpiderBallParticles(const CVector3f& ballPos, const CVector3f& trackPoint);
  float ComputeMaxSpeed(CStateManager& mgr) const;
  bool GetIsInHalfPipeMode() const;
  bool GetIsInHalfPipeModeInAir() const;
  void DisableHalfPipeStatus();
  bool GetTouchedHalfPipeRecently() const;
  void ComputeLiftForces(const CVector3f& controlForce, const CVector3f& velocity,
                         CStateManager& mgr);
  CTransform4f GetSwooshToWorld() const;
  CVector3f GetBallCenter() const;
  CTransform4f CalculateSurfaceToWorld(const CVector3f& trackNormal, const CVector3f& trackPoint,
                                       const CVector3f& ballDir) const;
  bool CalculateBallContactInfo(CVector3f& normal, CVector3f& point) const;
  void UpdateBallDynamics(CStateManager& mgr, float dt);
  bool BallCloseToCollision(const CStateManager& mgr, float dist,
                            const ICollisionFilter& filter) const;
  void UpdateHalfPipeStatus(CStateManager& mgr, float dt);
  void SwitchToTire();
  bool UpdateMarbleDynamics(CStateManager& mgr, float dt, const CVector3f& point);
  void SwitchToMarble();
  float CalculateSurfaceFriction() const;
  void ApplyFriction(CStateManager& mgr, float friction);
  void DampLinearAndAngularVelocities(CStateManager& mgr, float linDamp, float angDamp, float dt);
  void ApplyGravity(CStateManager& mgr);
  void Update(float dt, CStateManager& mgr, CGameArea& area);
  void UpdateEffects(float dt, CStateManager& mgr);
  void UpdateMorphBallSound(const CStateManager& mgr, float dt);
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr);
  void DeleteLight(CStateManager& mgr);
  void StopRollingSounds();
  void SetBallLightActive(CStateManager& mgr, bool active);
  float GetMorphBallModelHeight() const;
  void EnterMorphBallState(CStateManager& mgr);
  void ResetTransitionToMorphBallRotation();
  inline const CVector3f& GetTransitionRotation() const { return mTransitionRotation; } // an axis times the angle
  void StopParticleWakes();
  void LeaveMorphBallState(CStateManager& mgr);
  void LeaveBoosting();
  void CancelBoosting();
  void StopActiveSurfaceWake();
  void KillParticleWakes();
  float GetBallNormalSwooshIntensity() const;
  float GetBallBoostedSwooshIntensity() const;
  bool ShouldGenerateUnderLavaVFX(CStateManager& mgr, const CVector3f& pos, float& depth) const;
  rstl::single_ptr< CElementGen >& BallInnerGlow();
  void UpdateMorphBallTransitionFlash(CStateManager& mgr, float dt);
  void UpdateMorphBallIceBreak(CStateManager& mgr, float dt);
  bool IsMorphBallTransitionFlashValid() const;
  CColor4i GetBallLightColor() const;
  float GetInnerGlowNormalIntensityPrimary(EFluidState state) const;
  float GetInnerGlowBoostedIntensityPrimary(EFluidState state) const;
  float GetInnerGlowNormalLightIntensity(EFluidState state) const;
  float GetInnerGlowBoostedLightIntensity(EFluidState state) const;
  float GetInnerGlowNormalLightRadius(EFluidState state) const;
  float GetInnerGlowBoostedLightRadius(EFluidState state) const;
  float GetInnerGlowNormalLightInnerRadius(EFluidState state) const;
  float GetInnerGlowBoostedLightInnerRadius(EFluidState state) const;
  float GetInnerGlowNormalLightInnerAngle(EFluidState state) const;
  float GetInnerGlowBoostedLightInnerAngle(EFluidState state) const;
  float GetInnerGlowNormalLightOuterAngle(EFluidState state) const;
  float GetInnerGlowBoostedLightOuterAngle(EFluidState state) const;
  CParticleVariableHandles& BallInnerGlowParticleHandles();
  EBallBoostState GetBallBoostState() const;
  void EnterBoosting(CStateManager& mgr);
  void SpinToSpeed(CStateManager& mgr, float holdMag, const CVector3f& torque, float dt);
  float GetMinimumAlignmentSpeed() const;
  CTransform4f GetPrimitiveTransform() const;
  void PreRender(CStateManager& mgr, const CFrustumPlanes& planes);
  void Render(const CStateManager& mgr) const;
  float GetBallDamagedHullFlashIntensity() const;
  CColor4f GetBallBoostedHullGlowColor() const;
  float GetBallBoostedHullGlowIntensity() const;
  void RenderDamageEffects(const CStateManager& mgr, const CTransform4f& xf) const;
  CColor4i GetBallNormalSwooshColor() const;
  CColor4i GetBallBoostedSwooshColor() const;
  const rstl::single_ptr< CElementGen >& GetBallInnerGlow() const;
  void RenderEnergyDrainEffects(const CStateManager& mgr) const;
  void RenderMorphBallTransitionFlash(const CStateManager& mgr) const;
  void RenderMorphBallIceBreak(const CStateManager& mgr) const;
  void UpdateTransitionToMorphBallRotation(CStateManager& mgr, float dt);
  void ResetMorphBallTransitionFlash();
  void ResetMorphBallIceBreak(CStateManager& mgr);
  bool IsMorphBallIceBreakValid() const;
  void SetIsInHalfPipeMode(bool inHalfPipe);
  void SetIsInHalfPipeModeInAir(bool inAir);
  void SetTouchedHalfPipeRecently(bool touched);
  void SetExitHalfPipeHack(bool active);
  void CollidedWithNew(CStateManager& mgr, const CCollisionInfoList& infos);
  bool IsClimbable(const CCollisionContact& contact, const CCollisionInfoList& infos) const;
  CObjectId GetRollSoundEffectForMaterial(const CCollisionMaterial& material);
  void SetSoundEffectsMaterial(const CCollisionMaterial& material);
  bool IsInFrustum(const CFrustumPlanes& planes) const;
  CPlayerMP1::ESurfaceRestraints MaterialToSurfaceRestraint(const CMaterialListMP1& material) const;
  bool HasRoomToStepUp(CStateManager& mgr, const CVector3f& direction) const;
  void Touch(CActorMP1& actor, CStateManager& mgr);
  void FluidFXThink(CActorMP1::EFluidState state, CScriptWaterMP1& water, CStateManager& mgr);
  float GetWaterRippleValue(EWaterRippleValue value) const;
  bool ShouldGenerateFluidSplash(const CScriptWaterMP1& water) const;
  float GetMagneticEffectIntensity() const;
  void SetMorphBallType(CStateManager& mgr);
  void SetCurrentAreaId(CStateManager& mgr, TAreaId area);
  void SetAsProjectile();
  void SetBallBoostState(EBallBoostState state);
  EBombJumpState GetBombJumpState() const;
  void SetBombJumpState(EBombJumpState state);
  void TakeDamage(float damage);
  void Land(const CStateManager& mgr);
  void RenderBallShadow(const CStateManager& mgr) const;
  void PreRenderBallShadow(CStateManager& mgr);
  float ComputeShadowAlpha() const;
  void EnableBallShadow();
  void DisableBallShadow();
  bool CheckGroundUnderBallForSpring(const CStateManager& mgr) const;
  void SpringBallJump(CStateManager& mgr);
  float CalculateJumpSpeed(const CStateManager& mgr) const;
  CColor4i GetBallLightningSwooshColor() const;

  inline const CCollidableSphere& GetCollidableSphere() const { return *mCollisionSphere; }
  inline const CPlayerMP1& GetPlayer() const { return mPlayer; }
  inline const CCollisionInfoList& GetCollisionInfoList() const { return mCollisionInfos; }
  inline const rstl::ncrc_ptr< CCollidableSphere >& GetCollisionSphere() const { return mCollisionSphere; }
  inline bool IsBoosting() const { return mInBoost; }
  inline float GetBoostChargeTimer() const { return mBoostChargeTime; }
  inline void SetBoostEnabled(bool enabled) { mBoostEnabled = enabled; }
  inline CModelDataMP1& BallModel() { return *mBallModel; }
  inline const CModelDataMP1& GetBallModel() const { return *mBallModel; }
  inline bool IsProjectile() const { return mIsProjectile != 0; }
  inline ESpiderBallState GetSpiderBallState() const { return mSpiderBallState; }
  inline bool GetIsInTireMode() const { return mTireMode; }

private:
  static const int skSpiderBallColorIndices[4];
  static const int skNormalBallColorIndices[4];
  static const float skBallNormalSwooshIntensity[5];
  static const float skBallBoostedSwooshIntensity[5];
  static const float skInnerGlowNormalIntensityPrimary[5][2];
  static const float skInnerGlowNormalLightIntensity[5][2];
  static const float skInnerGlowNormalLightRadius[5][2];
  static const float skInnerGlowNormalLightInnerRadius[5][2];
  static const float skInnerGlowNormalLightInnerAngle[5][2];
  static const float skInnerGlowNormalLightOuterAngle[5][2];
  static const float skInnerGlowBoostedIntensityPrimary[5][2];
  static const float skInnerGlowBoostedLightIntensity[5][2];
  static const float skInnerGlowBoostedLightRadius[5][2];
  static const float skInnerGlowBoostedLightInnerRadius[5][2];
  static const float skInnerGlowBoostedLightInnerAngle[5][2];
  static const float skInnerGlowBoostedLightOuterAngle[5][2];
  static const float skBallBoostedHullGlowIntensities[5];
  static const float skBallDamagedHullFlashIntensities[5];
  static const float skSwooshHorizontalOffset;
  static const float skSwooshVerticalOffset;
  // One for each suit.
  static const SBallModelInfo skNormalBalls[4];
  static const SBallModelInfo skNormalLowPolyBalls[4];
  static const SBallModelInfo skLowPolySpiderBalls[4];
  static const SBallModelInfo skSpiderBalls[4];
  static const SBallModelInfo skGlassModels[4];
  static const SBallModelInfo skBallIceModels[4];
  static const CColor4f skBallNormalSwooshColors[5];
  static const CColor4f skBallBoostedSwooshColors[5];
  static const CColor4f skBallBoostedHullGlowColors[5];
  static const CColor4f skBallLightningSwooshColors[5];
  static const CColor4f skBallLightColors[5];
  static rstl::reserved_vector< EBallParticleWake, 33 > mMaterialToWakeIndex;

  CPlayerMP1& mPlayer;
  int mLoadedModelId;
  int mBallGlowColorIdx;
  float mRadius;
  CVector3f mBoostControlForce;
  CVector3f mControlForce;
  bool mTireMode;
  float mTireLeanAngle;
  float mBallTiltAngle;
  rstl::ncrc_ptr< CCollidableSphere > mCollisionSphere;
  rstl::single_ptr< CModelDataMP1 > mBallModel;
  rstl::ncrc_ptr< ISkinnedModelSurfaceDataMPT > mSurfaceData; // for the rain
  rstl::single_ptr< CModelDataMP1 > mSpiderBallGlassModel;
  rstl::array< rstl::single_ptr< CModelDataMP1 >, 5 > mLowPolyBallModels;
  rstl::single_ptr< CModelDataMP1 > mFrozenBallModel;
  CCollisionInfoList mCollisionInfos;
  CCollisionInfoList mLastCollisionInfos; // guess
  // What the suits add while the ball forms, in the order of the constructor.
  rstl::single_ptr< CModelDataMP1 > mTransitionShells[5];
  ESpiderBallState mSpiderBallState;
  CVector3f mPlayerToSpiderNormal;
  float mSpiderPullMovement;
  CVector3f mSpiderTrackPoint;
  CVector3f mSpiderInterpBetweenPoints;
  CVector3f mSpiderBetweenPoints;
  float mLinVelDamp;
  float mAngVelDamp;
  bool mSpiderNearby;
  bool mTouchingSpider;
  bool mSpiderBallSwinging;
  bool mSpiderSwingInAir;
  bool mIsSpiderSurface;
  CTransform4f mSpiderSurfaceTransform;
  float mSpiderSurfacePivotAngle;
  float mSpiderSurfacePivotTargetAngle;
  float mRefPullVel;
  float mPlayerToSpiderTrackDist;
  float mSwingControlDir;
  float mSwingControlTime;
  CVector2f mNormSpiderSurfaceForces;
  float mSpiderTrackForceMag;
  float mSpiderViewControlMag;
  float mDisableSpiderBallTime;
  float mTimeSinceBombJump;
  bool mSpiderForcesReset;
  CTransform4f mSurfaceToWorld;
  CVector3f mTransitionRotation; // an axis times the angle
  uchar mIsProjectile; // 0 or 1, but no bool
  rstl::vector< CToken > mAnimationTokens;
  TToken< CSwooshDescription > mSlowBlueTailSwoosh;
  TToken< CSwooshDescription > mSlowBlueTailSwoosh2;
  TToken< CGenDescription > mWallSpark;
  TToken< CGenDescription > x1ff0_; // three that need not exist
  TToken< CGenDescription > x2000_;
  TToken< CGenDescription > x2010_;
  rstl::reserved_vector< TToken< CGenDescription >, 5 > mBallInnerGlow; // one for each suit
  TToken< CGenDescription > mSpiderBallMagnetEffect;
  TToken< CGenDescription > mBoostBallGlow;
  TToken< CGenDescription > mMorphBallTransitionFlash;
  TToken< CGenDescription > mMorphBallIceBreak;
  rstl::single_ptr< CParticleSwoosh > mSlowBlueTailSwooshGen;
  rstl::single_ptr< CParticleSwoosh > mSlowBlueTailSwooshGen2;
  rstl::single_ptr< CParticleSwoosh > mSlowBlueTailSwoosh2Gen;
  rstl::single_ptr< CParticleSwoosh > mSlowBlueTailSwoosh2Gen2;
  rstl::single_ptr< CManagedEmitterEffectModule > mWallSparkEffect;
  rstl::single_ptr< CManagedEmitterEffectModule > x20e0_;
  rstl::single_ptr< CManagedEmitterEffectModule > x20e8_;
  rstl::single_ptr< CManagedEmitterEffectModule > x20f0_;
  rstl::reserved_vector< rstl::single_ptr< CElementGen >, 5 > mBallInnerGlowGens;
  rstl::single_ptr< CElementGen > mSpiderBallMagnetEffectGen;
  rstl::single_ptr< CElementGen > mBoostBallGlowGen;
  rstl::single_ptr< CElementGen > mMorphBallTransitionFlashGen;
  rstl::single_ptr< CElementGen > mMorphBallIceBreakGen;
  rstl::reserved_vector< TToken< CGenDescription >, 8 > mWakeEffects;
  rstl::reserved_vector< rstl::auto_ptr< CManagedEmitterEffectModule >, 8 > mWakeEffectModules;
  rstl::reserved_vector< bool, 8 > mWakeEffectStopped;
  int mWakeEffectIdx;
  rstl::reserved_vector< CParticleVariableHandles, 5 > mBallInnerGlowHandles;
  float x22a8_;
  SParticleVarColorHandle mTransitionFlashColor;
  SParticleVarRealHandle x22ae_;
  SParticleVarRealHandle x22b0_;
  TAreaId mAreaId;
  rstl::single_ptr< CRainSplashGenMP1 > mRainSplashGen;
  float mTireFactor;
  float mMaxTireFactor;
  float mTireInterpSpeed;
  bool mTireInterpolating;
  float mBoostOverLightFactor;
  float mBoostLightFactor;
  float mSpiderLightFactor;
  TReservedAverage< CQuaternion, 5 > mBallOrientAvg;
  TReservedAverage< CVector3f, 5 > mBallPosAvg;
  TReservedAverage< float, 15 > mLiftSpeedAvg;
  TReservedAverage< CVector3f, 15 > mLiftControlForceAvg;
  uint mFailsafeCounter;
  CVector3f x24b4_;
  CVector3f x24c0_;
  bool mInBoost : 1;
  bool mBoostEnabled : 1;
  float mBoostChargeTime;
  float mTimeNotInBoost;
  float x24d8_;
  float mBoostDrainTime;
  bool mInHalfPipeMode : 1;
  bool mInHalfPipeModeInAir : 1;
  bool mTouchedHalfPipeRecently : 1;
  bool mBallCloseToCollision : 1;
  float mTouchHalfPipeCooldown;
  float mDisableControlCooldown;
  float mTouchHalfPipeRecentCooldown;
  CVector3f mPrevHalfPipeNormal;
  CVector3f mHalfPipeNormal;
  int mBallAnimIdx;
  CAudioHandle mBoostSfx;
  CAudioHandle mWallHitSfx;
  CAudioHandle mRollSfx;
  CAudioHandle x2518_; // from the boost
  CAudioHandle mSpiderSfx;
  CAudioHandle mSpringJumpSfx;
  CObjectId mRollSfxId;
  CObjectId mLandSfxId;
  int mWallSparkFrameCountdown;
  EBallBoostState mBoostState;
  EBombJumpState mBombJumpState;
  float mDamageEffect;
  float mDamageEffectDecaySpeed;
  float mDamageTime;
  rstl::single_ptr< CSimpleShadowMP1 > mShadow;
  bool mTransitionFlashRequested;
  CVector3f mPrevPosition;
  CVector3f mMovedVelocity; // guess: how far it moved since the last update, over the time
  int mSlowRollFrames;      // how long it has been too slow for the sound
  bool mExitHalfPipeHack;

  friend struct SMorphBallMP1Layout;
  friend class CSamusDollMP1; // the names of the models and the colors
};
CHECK_SIZEOF(CMorphBallMP1, 0x2590);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SMorphBallMP1Layout {
  CHECK_OFFSETOF(CMorphBallMP1, mCollisionSphere, 0x38);
  CHECK_OFFSETOF(CMorphBallMP1, mFrozenBallModel, 0x90);
  CHECK_OFFSETOF(CMorphBallMP1, mCollisionInfos, 0x98);
  CHECK_OFFSETOF(CMorphBallMP1, mTransitionShells, 0x1e98);
  CHECK_OFFSETOF(CMorphBallMP1, mSpiderNearby, 0x1f00);
  CHECK_OFFSETOF(CMorphBallMP1, mSpiderSurfaceTransform, 0x1f08);
  CHECK_OFFSETOF(CMorphBallMP1, mDisableSpiderBallTime, 0x1f60);
  CHECK_OFFSETOF(CMorphBallMP1, mTransitionRotation, 0x1f9c);
  CHECK_OFFSETOF(CMorphBallMP1, mSlowBlueTailSwoosh, 0x1fc0);
  CHECK_OFFSETOF(CMorphBallMP1, mBallInnerGlow, 0x2020);
  CHECK_OFFSETOF(CMorphBallMP1, mSlowBlueTailSwooshGen, 0x20b8);
  CHECK_OFFSETOF(CMorphBallMP1, mBallInnerGlowGens, 0x20f8);
  CHECK_OFFSETOF(CMorphBallMP1, mWakeEffects, 0x2148);
  CHECK_OFFSETOF(CMorphBallMP1, mWakeEffectModules, 0x21d0);
  CHECK_OFFSETOF(CMorphBallMP1, mWakeEffectIdx, 0x2264);
  CHECK_OFFSETOF(CMorphBallMP1, mTransitionFlashColor, 0x22ac);
  CHECK_OFFSETOF(CMorphBallMP1, mAreaId, 0x22b4);
  CHECK_OFFSETOF(CMorphBallMP1, mBallOrientAvg, 0x22e0);
  CHECK_OFFSETOF(CMorphBallMP1, mLiftControlForceAvg, 0x23e8);
  CHECK_OFFSETOF(CMorphBallMP1, mBoostChargeTime, 0x24d0);
  CHECK_OFFSETOF(CMorphBallMP1, mRollSfxId, 0x2524);
  CHECK_OFFSETOF(CMorphBallMP1, mShadow, 0x2560);
  CHECK_OFFSETOF(CMorphBallMP1, mExitHalfPipeHack, 0x2588);
};
#pragma clang diagnostic pop
