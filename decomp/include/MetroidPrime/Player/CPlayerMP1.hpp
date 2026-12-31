#pragma once

#include "Kyoto/Animation/CAnimResMPT.hpp"
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CSceneNodeProxy.hpp"
#include "Kyoto/Input/CFinalInput.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CParticleVariables.hpp"
#include "Kyoto/TReservedAverage.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "MetroidPrime/NSharedPlayerControls.hpp"
#include "MetroidPrime/Player/CAimingCursorMP1.hpp"
#include "MetroidPrime/Player/CPlayerEnergyDrainMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/Player/SPlayerFrozenStateDataShip1.hpp"
#include "MetroidPrime/Weapons/WeaponTypes.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/pair.hpp"
#include "rstl/reserved_circular_buffer.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CCollisionImpact;
class CCollisionInfoList;
class CCollisionMaterial;
class CGenDescription;
class CGuiOccludedSpriteSceneNodeProxy;
class CHUDBillboardEffectMP1;
class CIIRFilter;
class CManagedEmitterEffectModule;
class CModelDataMP1;
class CMorphBallMP1;
class CPhysicsMotionState;
class CPhysicsSimulationObject;
class CPhysicsState;
class CPhysicsWorld;
class CPlayerCameraBobMP1;
class CPlayerGunMP1;
class CPlayerStuckTrackerMP1;
class CScriptPlayerHintMP1;
struct SPerformanceHint;
struct SProjectionState;

namespace NPlayer {
enum EPlayerMovementState {
  kMS_OnGround,
  kMS_Jump,
  kMS_ApplyJump,
  kMS_Falling,
  kMS_FallingMorphed
};
} // namespace NPlayer

// How far the trigger has to be pressed for the Spider Ball, in percent.
extern const float gkSpiderBallControllerActivationPercentage;

class CPlayerMP1 : public CPhysicsActorMP1 {
public:
  // The values are the GameCube game's.
  enum EOrbitValidationResult {
    kOVR_OK,
    kOVR_InvalidTarget,
    kOVR_PlayerNotReadyToTarget,
    kOVR_NonTargetableTarget,
    kOVR_ExtremeHorizonAngle,
    kOVR_BrokenLookAngle,
    kOVR_TargetingThroughDoor
  };
  enum EPlayerOrbitState {
    kOS_NoOrbit,
    kOS_OrbitObject,
    kOS_OrbitPoint,
    kOS_OrbitCarcass,
    kOS_ForcedOrbitObject,
    kOS_Grapple
  };
  enum ESurfaceRestraints {
    kSR_Normal,
    kSR_Air,
    kSR_Ice,
    kSR_Organic,
    kSR_Water,
    kSR_Lava,
    kSR_Phazon,
    kSR_Shrubbery
  };
  enum EPlayerCameraState { kCS_FirstPerson, kCS_Ball, kCS_Two, kCS_Transitioning, kCS_Spawned };
  enum EPlayerMorphBallStateMP1 { kMS_Unmorphed, kMS_Morphed, kMS_Morphing, kMS_Unmorphing };
  enum EPlayerOrbitType { kOT_Close, kOT_Far, kOT_Default };
  enum EPlayerZoneInfo { kZI_Targeting, kZI_Scan };
  enum EPlayerZoneType { kZT_Always = -1, kZT_Box, kZT_Ellipse };
  enum EPlayerScanState { kSS_NotScanning, kSS_Scanning, kSS_ScanComplete };
  enum EGrappleState { kGS_None, kGS_Firing, kGS_Pull, kGS_Swinging, kGS_JumpOff };
  enum EFootstepSfx { kFS_None, kFS_Left, kFS_Right };
  enum EGunHolsterState { kGH_Holstered, kGH_Drawing, kGH_Drawn, kGH_Holstering };
  enum EOrbitBrokenType {
    kOB_StopOrbit,
    kOB_Respawn,
    kOB_EnterMorphBall,
    kOB_Default,
    kOB_Four,
    kOB_Five,
    kOB_InvalidateTarget,
    kOB_BadVerticalAngle,
    kOB_ActivateOrbitSource,
    kOB_ProjectileCollide,
    kOB_Freeze,
    kOB_DamageOnGrapple,
    kOB_LostGrappleLineOfSight
  };
  // New in Remastered; the names are guesses.
  enum EHudDisableType { kHD_Invalid = -1, kHD_Default, kHD_NoVisorSelect };
  enum EWaterRippleValue : int;

  typedef rstl::single_ptr< CModelDataMP1 > TModelPtr;

  // The steam in the visor while the player is in a CScriptSteamMP1. What is asked for waits in the
  // second half until Update takes it over.
  class CVisorSteam {
  public:
    CVisorSteam(float targetAlpha, float alphaInDur, float alphaOutDur, const CObjectTag& txtr);

    void Update(float dt);
    void SetSteam(float targetAlpha, float alphaInDur, float alphaOutDur, const CObjectTag& txtr,
                  bool affectsThermal);

    inline const CObjectTag& GetTexture() const { return mTexture; }
    inline float GetAlpha() const { return mAlpha; }
    inline bool AffectsThermal() const { return mAffectsThermal; }

  private:
    float mCurTargetAlpha;
    float mCurAlphaInDur;
    float mCurAlphaOutDur;
    CObjectTag mTexture;
    float mNextTargetAlpha;
    float mNextAlphaInDur;
    float mNextAlphaOutDur;
    CObjectTag mNextTexture;
    float mAlpha;
    float mDelayTimer;
    bool mAffectsThermal;
  };
  CHECK_SIZEOF(CVisorSteam, 0x90);

  // Ship 1 is Prime 1's name in Remastered. The fields' names are guesses.
  struct SVisorSteamShip1Parameters {
    bool x0_;
    CColor4f mColor;
    CVector3f x14_;
    float x20_;
    float x24_;
    float x28_;
    float x2c_;
    float x30_;
    float x34_;
    float x38_;

    inline SVisorSteamShip1Parameters()
    : x0_(false)
    , mColor(1.f, 1.f, 1.f, 1.f)
    , x14_(0.f, 0.f, 0.f)
    , x20_(0.f)
    , x24_(0.f)
    , x28_(0.f)
    , x2c_(0.f)
    , x30_(1.f)
    , x34_(1.f)
    , x38_(1.f) {}
  };
  CHECK_SIZEOF(SVisorSteamShip1Parameters, 0x3c);

  // The steam again, as a particle effect.
  class CVisorSteamShip1 {
  public:
    CVisorSteamShip1();
    ~CVisorSteamShip1();

    void Initialize(TUniqueId id, const SVisorSteamShip1Parameters& parameters,
                    CHUDBillboardEffectMP1* effect);
    void Deactivate(CStateManager& mgr);
    void Update(float dt, CStateManager& mgr);

    inline TUniqueId GetEffectId() const { return mEffectId; }
    inline void SetTarget(const SVisorSteamShip1Parameters& parameters) { mTarget = parameters; }
    inline void SetActive(bool active) { mActive = active; }

  private:
    TUniqueId mEffectId;
    bool mActive;
    CVector3f x8_;
    SVisorSteamShip1Parameters mCurrent;
    SVisorSteamShip1Parameters mTarget;
    int mState;
    float x90_;
    float x94_;
    float x98_;
    SParticleVarRealHandle x9c_;
    SParticleVarRealHandle x9e_;
    SParticleVarRealHandle xa0_;
    SParticleVarVector3Handle xa2_;
    SParticleVarVector3Handle xa4_;
    SParticleVarRealHandle xa6_;
    SParticleVarColorHandle xa8_;

    friend class CPlayerMP1;
  };
  CHECK_SIZEOF(CVisorSteamShip1, 0xac);

  CPlayerMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf,
             const CAABox& box, CObjectId resId, CVector3f playerScale, float mass, float stepUp,
             float stepDown, float ballRadius, const CMaterialListMP1& material);
  ~CPlayerMP1() override;

  void* TypesMatch(int type) const override;
  static CAnimResMPT MakePlayerAnimres(CObjectId resId, const CVector3f& scale);
  const TModelPtr& GetMorphBallTransitionAdditiveShell(const CPlayerStateMP1& state) const;
  bool GetMorphBallTransitionState() const;
  void HolsterGun(CStateManager& mgr);
  void SetAimTargetId(TUniqueId target);
  void HolsterGunNow(CStateManager& mgr);
  void DrawGun(CStateManager& mgr);
  void UpdateGunState(const CFinalInput& input, CStateManager& mgr);
  void UpdateAimTargetPrediction(const CTransform4f& xf, CStateManager& mgr);
  void UpdateAssistedAiming(const CTransform4f& xf, CStateManager& mgr);
  void UpdateGunTransform(const CVector3f& gunPos, CStateManager& mgr);
  const CTransform4f& GetFirstPersonCameraTransform(CStateManager& mgr) const;
  void UpdateDebugCamera(CStateManager& mgr);
  void UpdateArmAndGunTransforms(float dt, CStateManager& mgr);
  void ForceGunOrientation(const CTransform4f& xf, CStateManager& mgr);
  void Update(float dt, CStateManager& mgr);
  void UpdateInteractionTimer(float dt, const CStateManager& mgr);
  void DoSfxEffects(CAudioHandle sfx);
  void UpdateGunAlpha();
  void UpdateVisorTransition(float dt, CStateManager& mgr);
  void UpdatePlayerSounds(float dt);
  bool IsPlayerMotionAllowed(const CStateManager& mgr) const;
  bool IsEnergyLow(const CStateManager& mgr) const;
  bool PlayVocalSound(CObjectId sfx, short volume, int priority);
  void UpdateVisorState(const CFinalInput& input, float dt, CStateManager& mgr);
  bool IsVisorSelectAllowed(const CPlayerStateMP1& state) const;
  void UpdateCrosshairsState(const CStateManager& mgr, const CFinalInput& input);
  static CObjectId SfxIdFromMaterial(const CCollisionMaterial& material, const CObjectId* const* table,
                              const CObjectId& defaultSfx);
  CObjectId GetMaterialSoundUnderPlayer(CStateManager& mgr, const CObjectId* const* table,
                                        const CObjectId& defaultSfx);
  void UpdateFootstepSounds(const CFinalInput& input, CStateManager& mgr, float dt);
  void SetVisorSteamShip1(TUniqueId id, const SVisorSteamShip1Parameters& parameters, CStateManager& mgr);
  void SetVisorSteam(float targetAlpha, float alphaInDur, float alphaOutDur,
                     const CObjectTag& txtr, bool affectsThermal);
  void SetMorphBallState(EPlayerMorphBallStateMP1 state, CStateManager& mgr);
  void SetSpawnedMorphBallState(EPlayerMorphBallStateMP1 state, CStateManager& mgr);
  void SetCameraState(EPlayerCameraState state, CStateManager& mgr);
  bool CanFailsafeLeaveMorphBallState(CStateManager& mgr, CVector3f& pos);
  void UpdateCinematicState(CStateManager& mgr);
  bool CanLeaveMorphBallState(CStateManager& mgr, CVector3f& pos) const;
  void UpdateCameraState(CStateManager& mgr);
  void UpdateFreeLookState(const CFinalInput& input, float dt, CStateManager& mgr);
  void UpdateFreeLookState_Classic(const CFinalInput& input, float dt, CStateManager& mgr);
  void UpdateFreeLookState_Gyro(const CFinalInput& input, float dt, CStateManager& mgr);
  void UpdateFreeLookState_Default(const CFinalInput& input, float dt, CStateManager& mgr);
  void UpdateCameraTimers(const CStateManager& mgr, float dt, const CFinalInput& input);
  // For its CPhysicsSteppedMoverColliderMP1.
  bool GroundCheckForOffGroundMoverCollider(const CPhysicsWorld& world,
                                            const CPhysicsSimulationObject& object,
                                            const CPhysicsState& state,
                                            const CPhysicsMotionState& from,
                                            const CPhysicsMotionState& to,
                                            const CCollisionInfoList& list) const;
  void ImpactResponseForOffGroundMoverCollider(const CPhysicsWorld& world,
                                               const TPhysicsObjectId& id,
                                               const CPhysicsState& state, const CTransform4f& xf,
                                               const CCollisionInfoList& list,
                                               const CCollisionImpact& impact, CVector3f& a,
                                               CVector3f& b, CVector3f& c) const;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId id, CStateManager& mgr) override;
  void StartControlLostState();
  void OnAreaIdChanged(CStateManager& mgr, TAreaId area) override;
  void PreThink(float dt, CStateManager& mgr) override;
  void UpdateEnvironmentalDamageRumble(CStateManager& mgr);
  void AdjustEyeOffset(CStateManager& mgr);
  void Think(float dt, CStateManager& mgr) override;
  void TestNearPlaneCollision(const CStateManager& mgr);
  void UpdateSustainedDamage(float dt, CStateManager& mgr);
  void UpdatePhazonDamage(float dt, CStateManager& mgr);
  void UpdateFreeLook(float dt, const CStateManager& mgr);
  void SetFrozenState(CStateManager& mgr, const SPlayerFrozenStateDataShip1& data,
                      const CObjectId& requester);
  bool GetFrozenState() const;
  void CreateFrozenVFXShip1(CStateManager& mgr);
  void CancelControlLostState();
  void BreakFrozenState(CStateManager& mgr);
  void UpdateFrozenState(const CFinalInput& input, CStateManager& mgr);
  void TickFrozenVFXShip1(CStateManager& mgr, float dt);
  void ClearFrozenVFXShip1(CStateManager& mgr);
  void PushFrozenVFXShip1Variables(CStateManager& mgr);
  void UpdateControlLostState(float dt, CStateManager& mgr);
  void ProcessInput(const CFinalInput& input, CStateManager& mgr);
  void UpdateScanningState(const CFinalInput& input, CStateManager& mgr, float dt);
  bool IsUnderBetaMetroidAttack(CStateManager& mgr) const;
  void ComputeFreeLook(const CFinalInput& input, const CStateManager& mgr);
  void UpdateMorphBallState(float dt, const CFinalInput& input, CStateManager& mgr);
  bool CanEnterMorphBallState(CStateManager& mgr, float dt) const;
  bool RS14_CheckCollisionForMorphballTransformation(const CStateManager& mgr,
                                                    const rstl::rc_ptr< CCollidableObject >& object,
                                                    rstl::optional_object< CVector3f >& offset) const;
  float GetMaximumPlayerPositiveVerticalVelocity(const CStateManager& mgr) const;
  CVector3f CalculateLeftStickEdgePosition(float strafeInput, float forwardInput) const;
  bool AttachActorToPlayer(TUniqueId id, bool disableGun);
  void DetachActorFromPlayer();
  void UpdateFreeLook_Classic(CRelAngle& angle, CRelAngle& velocity, CRelAngle& target, float a,
                              float b, float dt);
  void AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const override;
  void AddShadowToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const;
  void CalculateRenderBounds() override;
  void PreRender(CStateManager& mgr, const CFrustumPlanes& planes) override;
  float GetTransitionFromMorphBallShadowAlpha() const;
  float GetTransitionToMorphBallShadowAlpha() const;
  void RenderReflectedPlayer(CStateManager& mgr);
  bool HasTransitionGunModelData() const;
  void Render(const CStateManager& mgr) const override;
  void RenderGun(const CStateManager& mgr, const CVector3f& pos) const;
  bool GetCombatMode() const;
  bool GetExplorationMode() const;
  void SetScanningState(EPlayerScanState state, CStateManager& mgr);
  void UpdateSlideShowUnlocking(CStateManager& mgr);
  bool ValidateScanning(const CFinalInput& input, CStateManager& mgr);
  void Touch(CActorMP1& other, CStateManager& mgr) override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void SetHudDisable(float staticTimer, float outSpeed, float inSpeed, EHudDisableType type);
  CTransform4f GetCameraToWorld(CStateManager& mgr) const;
  bool CanSeePlayerFromPosition(const CVector3f& pos, const CStateManager& mgr) const;
  float GetTransitionAlpha(const CVector3f& camPos, float zNear) const;
  CHealthInfoMP1* HealthInfo(CStateManager& mgr) override;
  void TakeDamage(bool significant, const CVector3f& location, float damage, EWeaponType type,
                  const CDamageInfoMP1& info, CStateManager& mgr, bool b);
  bool WasDamaged() const;
  float GetDamageAmount() const;
  float GetDamageHudJostleAmount() const;
  CVector3f GetDamageLocationWR() const;
  const CCollisionInfoList& GetBallCollisionList() const;
  CVector3f GetBallContactSurfaceNormal() const;
  CVector3f GetBallContactSurfacePoint() const;
  CCollisionMaterial GetBallContactMaterials() const;
  void FluidFXThink(CActorMP1::EFluidState state, CScriptWaterMP1& water, CStateManager& mgr) override;
  float GetWaterRippleValue(EWaterRippleValue value) const;
  bool IsInScannableRange(TUniqueId id, const CStateManager& mgr) const;
  CVector3f GetAimPosition(const CStateManager& mgr, float dt) const override;
  CVector3f GetAimPositionCheckCollision(const CStateManager& mgr, float dt) const;
  CVector3f GetHomingPosition(const CStateManager& mgr, float dt) const override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability() const override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability(TUniqueId sender, const CVector3f& v1,
                                                        const CVector3f& v2,
                                                        const CDamageInfoMP1& info) const override;
  bool CanRenderUnsorted(const CStateManager& mgr) const override;
  void AsyncLoadSuit(CStateManager& mgr);
  bool IsPlayerDeadEnough() const;
  void EnableControlInterpolation(float time);
  void DisableControlInterpolation();
  void DeadThink(float dt, CStateManager& mgr);
  void DeadPreThink(float dt, CStateManager& mgr);
  void PushSustainedDamage(CStateManager& mgr);
  void PopSustainedDamage(CStateManager& mgr);
  void SetPlayerHitWallDuringMove();
  void DoPostCameraStuff(float dt, CStateManager& mgr);
  float GetControllerJostleRate() const;
  float GetInteractionFactor() const;
  void SetInteractionTime(float time, float maximum);
  void SetBallJump(bool jump);
  bool GetOrbitLockGun(const CStateManager& mgr) const;
  float GetGunHolsterFraction() const;
  bool GetAllowGunFidgets() const;
  rstl::single_ptr< ISlot > ConnectScanStateChangedCallback(
      TFunctorR< void, CStateManager&, const EPlayerScanState, const EPlayerScanState > callback);
  rstl::single_ptr< ISlot > ConnectEnteredMorphBallStateCallback(
      TFunctorR< void, CStateManager&, const EPlayerMorphBallStateMP1 > callback);
  rstl::single_ptr< ISlot > RS14_ConnectFrozenStateChangedCallback(
      TFunctorR< void, CStateManager&, const bool > callback);
  void SetPhazonDamageHack(bool on);
  void SetTripleBombJumpHack(bool on);
  void SetExitHalfPipeHack(bool on);
  NAudioManager::EEmitterCategory GetAudioEmitterCategory() const override;
  SProjectionState CreateProjectionState(const CStateManager& mgr) const;
  virtual bool IsTransparent() const;
  bool ValidateOrbitTargetIdAndPointer(TUniqueId id, CStateManager& mgr) const;
  EOrbitValidationResult ValidateCurrentOrbitTargetId(CStateManager& mgr);
  EOrbitValidationResult ValidateOrbitTargetId(TUniqueId target, CStateManager& mgr) const;
  float GetOrbitMaxTargetDistance(const CStateManager& mgr) const;
  float GetOrbitMaxLockDistance(const CStateManager& mgr) const;
  void UpdateOrbitTarget(CStateManager& mgr);
  void SetOrbitTargetId(TUniqueId id, CStateManager& mgr);
  void BreakOrbit(EOrbitBrokenType type, CStateManager& mgr);
  void ChooseCarcassOption(CStateManager& mgr);
  void UpdateOrbitPosition(float distance, CStateManager& mgr);
  void UpdateOrbitFixedPosition();
  float GetOrbitMinDistance(int type) const;
  void UpdateOrbitZPosition();
  void UpdateOrbitOrientation(float dt, CStateManager& mgr);
  void UpdateOrbitSelection(const CFinalInput& input, CStateManager& mgr);
  TUniqueId FindOrbitTargetId(CStateManager& mgr) const;
  bool ValidateAimTargetId(TUniqueId id, CStateManager& mgr);
  void SetOrbitState(EPlayerOrbitState state, CStateManager& mgr);
  void UpdateOrbitInput(const CFinalInput& input, CStateManager& mgr);
  void UpdateOrbitableObjects(CStateManager& mgr);
  TUniqueId FindOrbitTargetIdScanVisor(CStateManager& mgr) const;
  void BreakGrapple(EOrbitBrokenType type, CStateManager& mgr);
  void OrbitPoint(EPlayerOrbitType type, CStateManager& mgr);
  void UpdateOrbitZone(CStateManager& mgr);
  void UpdateOrbitModeTimer(float dt);
  void UpdateOrbitPreventionTimer(float dt);
  void AddOrbitDisableSource(CStateManager& mgr, TUniqueId addId);
  void RemoveOrbitDisableSource(TUniqueId id);
  bool CheckOrbitDisableSourceList() const;
  bool CheckOrbitDisableSourceList(const CStateManager& mgr);
  bool WithinOrbitScreenEllipse(const CVector3f& screenCoords, EPlayerZoneInfo zone,
                                const CStateManager& mgr) const;
  bool WithinOrbitScreenBox(const CVector3f& screenCoords, EPlayerZoneInfo zone,
                            EPlayerZoneType type, const CStateManager& mgr) const;
  void FindOrbitableObjects(const rstl::reserved_vector< TUniqueId, 1024 >& nearObjects,
                            rstl::vector< TUniqueId >& listOut, EPlayerZoneInfo zone,
                            EPlayerZoneType type, const CVector3f& eye, CStateManager& mgr,
                            bool onScreenTest) const;
  TUniqueId FindBestOrbitableObject(const rstl::vector< TUniqueId >& ids,
                                    const rstl::vector< TUniqueId >& excluded, EPlayerZoneInfo zone,
                                    const CStateManager& mgr, TUniqueId preferred) const;
  bool IsScanOrGrapplePointVisible(TUniqueId id) const;
  void UpdateScanAndGrappleQueries(const rstl::vector< TUniqueId >& ids,
                                   const CStateManager& mgr) const;
  bool IsScanOrGrapplePointVisibleToRender(TUniqueId id) const;
  TUniqueId CheckEnemiesAgainstOrbitZone(const rstl::reserved_vector< TUniqueId, 1024 >& ids,
                                         EPlayerZoneInfo zone, EPlayerZoneType type,
                                         CStateManager& mgr) const;
  bool ValidateObjectForMode(TUniqueId id, CStateManager& mgr) const;
  TUniqueId FindAimTargetId(CStateManager& mgr);
  void UpdateAimTargetTimer(float dt);
  void UpdateAimTarget(CStateManager& mgr);
  void SetOrbitPosition(float distance, CStateManager& mgr);
  CVector3f GetHUDOrbitTargetPosition() const;
  void OrbitCarcass(CStateManager& mgr);
  void PreventFallingCameraPitch();
  bool CheckPostGrapple() const;
  void TryToBreakOrbit(TUniqueId id, EOrbitBrokenType type, CStateManager& mgr);
  void ApplyGrappleJump(CStateManager& mgr);
  void BeginGrapple(CVector3f& direction, CStateManager& mgr);
  void UpdateGrappleState(CStateManager& mgr, float dt);
  bool ValidateFPPosition(CVector3f position, CStateManager& mgr);
  void ApplyGrappleForces(const CFinalInput& input, CStateManager& mgr, float dt);
  void UpdateGrappleArmTransform(const CVector3f& offset, CStateManager& mgr, float dt);
  CVector3f GetDampedClampedVelocityWR(const CStateManager& mgr, float dt) const;
  float GetAverageSpeed() const;
  float GetAcceleration() const;
  float GetGravity() const;
  bool CheckSubmerged() const;
  float GetWeight(const CStateManager& mgr) const override;
  void UpdateBombJumpStuff(CStateManager& mgr);
  void UpdateStepUpSmoothing(CStateManager& mgr, float dt);
  float GetDesiredEyeHeight() const;
  void SetEyeOffset(float offset);
  bool SidewaysDashAllowed(float strafeInput, float forwardInput, const CFinalInput& input,
                           CStateManager& mgr) const;
  void CancelDash();
  // Like the stick: x is the strafing, y the way forward.
  CVector2f Compute2DMovementForce(CStateManager& mgr, float forwardInput, float strafeInput,
                                   float dt) const;
  float ComputeMovementForce(CStateManager& mgr, int axis, float input, float velocity,
                             float dt) const;
  void ComputeDash(const CFinalInput& input, float dt, CStateManager& mgr);
  float StrafeInput(const CStateManager& mgr, const CFinalInput& input) const;
  float ForwardInput(const CStateManager& mgr, const CFinalInput& input, float turnInput) const;
  float TurnInput(const CStateManager& mgr, const CFinalInput& input) const;
  void ComputeMovement(const CFinalInput& input, CStateManager& mgr, float dt);
  float JumpInput(float dt, const CFinalInput& input, CStateManager& mgr);
  float GetEyeHeight() const;
  void SetMoveState(NPlayer::EPlayerMovementState state, CStateManager& mgr);
  void CalculatePlayerMovementDirection(float dt);
  void UpdatePlayerControlDirection(float dt, CStateManager& mgr);
  void CalculatePlayerControlDirection(CStateManager& mgr);
  void UpdatePlayerImpartedDirection(const CStateManager& mgr, const CFinalInput& input);
  void UpdatePlayerUnderWaterBubbles(CStateManager& mgr, float dt);
  bool ShouldGenerateUnderWaterBubbles(CStateManager& mgr) const;
  void UpdateSurfaceNormal(const CStateManager& mgr);
  float GetBallMaxVelocity() const;
  float GetFirstPersonMaxVelocity() const;
  float GetActualFirstPersonMaxVelocity(const CStateManager& mgr, float dt) const;
  float GetActualBallMaxVelocity(const CStateManager& mgr, float dt) const;
  void CollidedWithNew(CStateManager& mgr, const CCollisionInfoList& list) override;
  CTransform4f GetPrimitiveTransform() const override;
  rstl::ncrc_ptr< CCollidableObject > GetCollidableBox() const;
  rstl::ncrc_ptr< CCollidableObject > GetCollidableSphere() const;
  rstl::ncrc_ptr< CCollidableObject > GetCollisionPrimitive() const override;
  CTransform4f CreateTransformFromMovementDirection() const;
  void BombJump(const CVector3f& pos, CStateManager& mgr, bool b);
  void Teleport(const CTransform4f& xf, CStateManager& mgr, bool resetBallCam);
  CVector3f GetEyePosition() const;
  void UpdateSubmerged(const CStateManager& mgr);
  float GetStepDownHeight() const override;
  float GetStepUpHeight() const override;
  CVector3f GetBallPosition() const;
  void ResetToTweaks(CStateManager& mgr);
  // Whether it asks for another visor: then it is done.
  bool OverridePlayerInfo(const CScriptPlayerHintMP1* hint, CStateManager& mgr);
  void UpdatePlayerHints(CStateManager& mgr);
  void ReallyRemovePlayerHint(TUniqueId id, CStateManager& mgr);
  void AddPlayerHint(TUniqueId id, CStateManager& mgr);
  void DeletePlayerHint(TUniqueId id, CStateManager& mgr);
  float UpdateCameraBob(float dt, CStateManager& mgr);
  void SetupReadyAnimation(CStateManager& mgr);
  int ChooseTransitionToAnimation(const CStateManager& mgr, float dt) const;
  int ChooseTransitionFromAnimation(float dt, bool& loop, CStateManager& mgr) const;
  void TransitionToMorphBallState(float dt, CStateManager& mgr);
  void TransitionFromMorphBallState(float dt, CStateManager& mgr);
  void LeaveMorphBallState(CStateManager& mgr, bool b);
  void ResetBallCamera(CStateManager& mgr);
  void EnterMorphBallState(CStateManager& mgr);
  void InitialiseAnimation();
  void UpdateTransitionFilter(float dt, CStateManager& mgr);
  void UpdateMorphBallTransition(float dt, CStateManager& mgr);
  bool GetRidingMovingPlatform(const CStateManager& mgr) const;
  void EarlyOutTransition();
  inline void SetMorphballTransitionStuckHack(bool on) { x16e3_ = on; }

  inline bool IsMorphBallTransitioning() const {
    return mMorphBallState == kMS_Morphing || mMorphBallState == kMS_Unmorphing;
  }
  inline EPlayerCameraState GetCameraState() const { return mCameraState; }
  inline const CAimingCursorMP1& GetAimingCursor() const { return mAimingCursor; }
  inline NPlayer::EPlayerMovementState GetPlayerMovementState() const { return mMovementState; }
  inline EPlayerMorphBallStateMP1 GetMorphballTransitionState() const { return mMorphBallState; }
  inline EPlayerOrbitState GetOrbitState() const { return mOrbitState; }
  inline float GetDeathTime() const { return mDeathTime; }
  inline float GetVisorStaticAlpha() const { return mVisorStaticAlpha; }
  inline const CVisorSteam& GetVisorSteam() const { return mVisorSteam; }
  static const float skDefaultHudEnabledFactor;
  inline CPlayerCameraBobMP1* GetCameraBob() const { return mCameraBob.get(); }
  inline bool GetDisableInput() const { return mDisableInput; }
  inline void SetFrozenTimeoutBias(float bias) { mFrozenTimeoutBias = bias; }
  inline bool GetControlsFrozen() const { return mControlsFrozen; }
  inline bool IsInsideFluid() const { return mInWaterMovement; }
  inline TUniqueId GetOrbitTargetId() const { return mOrbitTargetId; }
  inline TUniqueId GetOrbitNextTargetId() const { return mOrbitNextTargetId; }
  inline TUniqueId GetAimTarget() const { return mAimTarget; }
  inline CVector3f GetTargetAimPosition() const { return mTargetAimPosition; }
  inline CVector3f GetAssistedTargetAim() const { return mAssistedTargetAim; }
  inline bool IsAimingAtProjectile() const { return mAimingAtProjectile; }
  inline const CVector3f& GetOrbitPoint() const { return mOrbitPoint; }
  inline void SetAccelerationChangeTimer(float time) { mAccelerationChangeTimer = time; }
  inline float GetStaticTimer() const { return mStaticTimer; }
  inline EPlayerScanState GetPlayerScanState() const { return mScanState; }
  inline float GetScanTimer() const { return mScanningTime; }
  inline float GetCurScanTime() const { return mCurScanTime; }
  inline EPlayerZoneInfo GetOrbitZoneMode() const { return mOrbitZoneMode; }
  inline EPlayerZoneType GetOrbitZoneType() const { return mOrbitZoneType; }
  inline const rstl::vector< TUniqueId >& GetNearbyOrbitObjects() const { return mNearbyOrbitObjects; }
  inline EGunHolsterState GetGunHolsterState() const { return mGunHolsterState; }
  inline bool IsOverrideRadarRadius() const { return mOverrideRadarRadius; }
  inline float GetPhazonLevel() const { return x1124_; } // the name is a guess
  inline float GetRadarXYRadiusOverride() const { return x1148_; }
  inline float GetRadarZRadiusOverride() const { return x114c_; }
  inline void SetIsOverrideRadarRadius(bool override) { mOverrideRadarRadius = override; }
  inline void SetRadarXYRadiusOverride(float radius) { x1148_ = radius; }
  inline void SetRadarZRadiusOverride(float radius) { x114c_ = radius; }
  inline bool IsShowingCrosshairs() const { return mShowCrosshairs; }
  inline TUniqueId GetScanningObjectId() const { return mScanningObject; }
  inline bool IsNewScanScanning() const { return mNewScanScanning; }
  inline EGrappleState GetGrappleState() const { return mGrappleState; }
  inline bool IsSidewaysDashing() const { return mSidewaysDashing; }
  inline bool GetDoneSidewaysDashing() const { return mDoneSidewaysDashing; }
  inline float GetTimeSinceJump() const { return mTimeSinceJump; }
  inline void SetTimeSinceJump(float time) { mTimeSinceJump = time; }
  inline void EnableLeaveMorphBall(bool allow) { mLeaveMorphballAllowed = allow; }
  inline TUniqueId GetAttachedActor() const { return mAttachedActor; }
  inline CPlayerGunMP1* PlayerGun() { return mGun.get(); }
  inline const CPlayerGunMP1* GetPlayerGun() const { return mGun.get(); }
  inline CMorphBallMP1* MorphBall() { return mMorphBall.get(); }
  inline const CVector3f& GetMovementDirection() const { return mMoveDir; }
  inline const CVector3f& GetLeaveMorphDirection() const { return mLeaveMorphDir; }
  inline int GetBombJumpCount() const { return mBombJumpCount; }
  inline bool IsInFreeLook() const { return mInFreeLook; }
  inline bool GetFreeLookStickState() const { return mLookAnalogHeld; }
  // How far the change to or from the ball is, from 0 to 1.
  inline float GetMorphFactor() const {
    return mMorphDuration == 0.f ? 0.f : CMath::Clamp(0.f, mMorphTime / mMorphDuration, 1.f);
  }
  inline const CMorphBallMP1* GetMorphBall() const { return mMorphBall.get(); }
  inline const CPlayerEnergyDrainMP1& GetEnergyDrain() const { return mEnergyDrain; }
  inline CPlayerEnergyDrainMP1& PlayerEnergyDrain() { return mEnergyDrain; }
  inline void SetNoDamageLoopSfx(bool val) { mNoDamageLoopSfx = val; }
  inline void SetX16e1(bool on) { x16e1_ = on; } // snake weed that hurts it does
  inline CVisorSteamShip1& VisorSteamShip1() { return mVisorSteamShip1; }
  inline bool GetX115c() const { return x115c_; } // the names are placeholders
  inline bool GetX115d() const { return x115d_; }
  inline float GetMoveSpeed() const { return mMoveSpeed; }
  inline const CVector3f& GetLookDir() const { return mLookDir; }
  inline const CVector3f& GetLastVelocity() const { return mLastVelocity; }
  inline float GetDistanceUnderWater() const { return mDistanceUnderWater; }
  inline TUniqueId GetRidingPlatform() const { return mRidingPlatform; }
  inline bool IsInLava() const { return mInLava; }
  inline bool GetSelectFluidBallSound() const { return mSelectFluidBallSound; }
  inline void SetSelectFluidBallSound(bool b) { mSelectFluidBallSound = b; }
  inline const CVector3f& GetControlDirFlat() const { return mControlDirFlat; }
  inline bool GetSpiderBallControlXY() const { return mSpiderBallControlXY; }
  inline float GetX794() const { return x794_; }
  inline float GetX448() const { return x448_; }
  inline void SetX448(float time) { x448_ = time; }
  inline bool IsLookButtonHeld() const { return mLookButtonHeld; }
  inline float GetCameraPitchAtJump() const { return mCameraPitchAtJump; }
  inline float GetJumpCameraTimer() const { return mJumpCameraTimer; }
  inline float GetFallCameraTimer() const { return mFallCameraTimer; }
  inline CRelAngle GetFreeLookYawAngle() const { return mFreeLookYawAngle; }
  inline CRelAngle GetFreeLookPitchAngle() const { return mFreeLookPitchAngle; }
  inline const NSharedPlayerControls::SFreeLookGyroState& GetFreeLookGyroState() const { return mFreeLookGyroState; }
  inline float GetFlatMoveSpeed() const { return mFlatMoveSpeed; }
  inline const CVector3f& GetSurfaceNormal() const { return mSurfaceNormal; }
  inline bool IsOrbitLockEstablished() const { return mOrbitLockEstablished; }
  inline bool IsFreeLookDisabled() const { return x1610_0_; } // guess
  inline bool GetX1077_2() const { return x1077_2_; } // by a hint: as if deep in water
  inline float GetX1638() const { return x1638_; }
  inline bool GetX1640() const { return x1640_; }
  inline void SetX1640(bool b) { x1640_ = b; }
  inline void SetX794(float time) { x794_ = time; }
  inline const rstl::intrusive_ptr< CParticleExternalData >& GetParticleData() const { return mParticleData.mData; }
  inline void StartBallJump() {
    mBallJump = true;
    if (mRidingPlatform != kInvalidUniqueId) {
      mBallJumpFromPlatform = true;
      mBallJumpPlatform = mRidingPlatform;
    }
  }
  inline ESurfaceRestraints GetCurrentSurfaceRestraint() const { return mSurfaceRestraint; }
  inline ESurfaceRestraints GetSurfaceRestraint() const {
    return mOutOfWaterTicks == 2 ? GetCurrentSurfaceRestraint() : kSR_Water;
  }

private:
  static const float skMaxInteractionTime;

  // The game inlines these; the names are guesses.
  inline void UseDirectionOfTransform();
  inline void UseTransformForControlDirection();

  // The aiming calculations' last target position belongs to another target: start over.
  inline void ResetAimTargetPrediction(TUniqueId target);

  NEffectUtils::SExternalDataHelper mParticleData;
  NPlayer::EPlayerMovementState mMovementState;
  rstl::vector< CToken > mBallTransitionsRes;
  TUniqueId mAttachedActor;
  float mAttachedActorTime;
  CPlayerEnergyDrainMP1 mEnergyDrain;
  float mStartingJumpTimeout;
  float mSjTimer; // the space jump's
  float mMinJumpTimeout;
  float mCameraPitchAtJump; // guesses, like the next three
  float mJumpCameraTimer;
  int x43c_; // jumps pressed since the ground
  float mFallCameraTimer;
  float x444_;
  float x448_;
  bool mCancelCameraPitch;
  float mTimeSinceJump;
  CVector3f mSurfaceNormal;
  float x460_;
  ESurfaceRestraints mSurfaceRestraint;
  int mOutOfWaterTicks;
  rstl::reserved_vector< float, 6 > mAccelerationTable;
  int mCurAcceleration;
  float mAccelerationChangeTimer;
  CAABox mFpBounds;
  float mBallTransHeight;
  rstl::ncrc_ptr< CCollidableObject > mFirstPersonBox;
  rstl::ncrc_ptr< CCollidableObject > mMorphBallBox; // around the ball's sphere, as high as the player
  EPlayerCameraState mCameraState;
  EPlayerMorphBallStateMP1 mMorphBallState;
  EPlayerMorphBallStateMP1 mSpawnedMorphBallState;
  float mFallingTime;
  EPlayerOrbitState mOrbitState;
  EPlayerOrbitType mOrbitType;
  EOrbitBrokenType mOrbitBrokenType;
  TUniqueId mOrbitTargetId;
  CVector3f mOrbitPoint;
  CVector3f mOrbitVector;
  float mOrbitModeTimer;
  EPlayerZoneInfo mOrbitZoneMode;
  EPlayerZoneType mOrbitZoneType;
  uint x514_;
  TUniqueId mOrbitNextTargetId;
  float x51c_;
  rstl::vector< TUniqueId > mNearbyOrbitObjects;
  rstl::vector< TUniqueId > mOnScreenOrbitObjects;
  rstl::vector< TUniqueId > mOffScreenOrbitObjects;
  bool mOrbitLockEstablished;
  float mOrbitPreventionTimer;
  bool mSidewaysDashing;
  float mStrafeInputAtDash;
  float mDashTimer;
  float mDashButtonHoldTime;
  bool mDoneSidewaysDashing;
  int mOrbitSource;
  bool mOrbitingEnemy;
  float mDashSpeedMultiplier;
  bool mNoStrafeDashBlend;
  float mDashDuration;
  float mStrafeDashBlendDuration;
  EPlayerScanState mScanState;
  float mScanningTime;
  float mCurScanTime;
  float x590_;
  TUniqueId mScanningObject;
  EGrappleState mGrappleState;
  float mGrappleSwingTimer;
  CVector3f mGrappleSwingAxis;
  float x5ac_;
  float x5b0_;
  float x5b4_;
  float mGrappleJumpTimeout;
  bool mInFreeLook;
  bool mLookButtonHeld;
  bool mLookAnalogHeld;
  float mCurFreeLookCenteredTime;
  CRelAngle mFreeLookYawAngle;
  CRelAngle mHorizFreeLookAngleVel;
  CRelAngle mFreeLookPitchAngle;
  CRelAngle mVertFreeLookAngleVel;
  NSharedPlayerControls::SFreeLookGyroState mFreeLookGyroState;
  TUniqueId mAimTarget;
  CVector3f mTargetAimPosition;
  TReservedAverage< CVector3f, 10 > mAimTargetAverage;
  CVector3f mAssistedTargetAim;
  float mAimTargetTimer;
  rstl::single_ptr< CPlayerGunMP1 > mGun;
  float mGunAlpha;
  EGunHolsterState mGunHolsterState;
  float x6a0_;
  float mGunHolsterRemTime;
  rstl::single_ptr< CPlayerStuckTrackerMP1 > mPlayerStuckTracker;
  TReservedAverage< float, 20 > mMoveSpeedAvg;
  float mMoveSpeed;
  float mFlatMoveSpeed;
  CVector3f mLookDir;
  CVector3f mMoveDir;
  CVector3f mLeaveMorphDir;
  CVector3f mLastPosForDirCalc;
  CVector3f mGunDir;
  float mTimeMoving;
  CVector3f mControlDir;
  CVector3f mControlDirFlat;
  bool mWasDamaged;
  float mDamageAmt;
  float mPrevDamageAmt;
  CVector3f mDamageLocation;
  float mImmuneTimer;
  float x794_; // counts down
  float mMorphTime;
  float mMorphDuration;
  int mBallTransitionStage; // guess
  int x7a4_;
  int mBallTransitionAnim;
  float mAlpha;
  float mTransitionVel;
  bool mLeaveMorphballAllowed;
  rstl::reserved_circular_buffer< CTransform4f, 4 > mTransitionBeamTransforms;
  rstl::reserved_circular_buffer< CTransform4f, 4 > mTransitionModelTransforms;
  rstl::reserved_circular_buffer< float, 4 > mTransitionAlphas;
  rstl::vector< rstl::auto_ptr< CModelDataMP1 > > mTransitionModels;
  float mStaticTimer;
  float mStaticOutSpeed;
  float mStaticInSpeed;
  EHudDisableType mHudDisableType;
  float mVisorStaticAlpha;
  float mFrozenTimeout;
  int mIceBreakJumps;
  float mFrozenTimeoutBias;
  int mAdditionalIceBreakJumps;
  CAudioHandle mFrozenSfx;
  bool mControlsFrozen;
  float mControlsFrozenTimeout;
  rstl::single_ptr< CMorphBallMP1 > mMorphBall;
  rstl::single_ptr< CPlayerCameraBobMP1 > mCameraBob;
  CAudioHandle mDamageLoopSfx;
  float mSamusVoiceTimeout;
  CAudioHandle mDashSfx;
  CAudioHandle mSamusVoiceSfx;
  int mSamusVoicePriority;
  float mDamageSfxTimer;
  CObjectId mDamageLoopSfxId;
  float mFootstepSfxTimer;
  EFootstepSfx mFootstepSfxSel;
  CVector3f mLastVelocity;
  CVisorSteam mVisorSteam;
  CVisorSteamShip1 mVisorSteamShip1;
  CPlayerStateMP1::EPlayerSuit mTransitionSuit;
  CAnimResMPT mAnimRes;
  CPlayerStateMP1::EBeamId mBeam;
  rstl::single_ptr< CModelDataMP1 > mBallTransitionBeamModel;
  CTransform4f mGunWorldXf;
  float mTransitionFilterTimer;
  float mDistanceUnderWater;
  bool mInLava;
  TToken< CGenDescription > mUnderWaterBubblesDesc;
  rstl::single_ptr< CManagedEmitterEffectModule > mUnderWaterBubbles;
  float mUnderWaterBubblesTimer;
  TUniqueId mRidingPlatform;
  TUniqueId mPlayerHint;
  int mPlayerHintPriority;
  rstl::reserved_vector< rstl::pair< int, TUniqueId >, 64 > mPlayerHints;
  rstl::growable_reserved_vector< TUniqueId, 64 > mPlayerHintsToRemove;
  rstl::reserved_vector< TUniqueId, 64 > mPlayerHintsToAdd;
  bool mVisorChangeRequested : 1;
  bool mShowCrosshairs : 1;
  bool x1074_2_ : 1;
  bool mCanEnterMorphBall : 1;
  bool mCanLeaveMorphBall : 1;
  bool mSpiderBallControlXY : 1;
  bool mControlDirOverride : 1;
  bool mInWaterMovement : 1;
  bool x1075_0_ : 1;
  bool mSplashUpdated : 1;
  bool x1075_2_ : 1;
  bool mCamSubmerged : 1;
  bool mSlidingOnWall : 1;
  bool mHitWall : 1;
  bool mSelectFluidBallSound : 1; // the constructor forgets this one
  bool mStepCameraZBiasDirty : 1;
  bool mExtendTargetDistance : 1;
  bool mInterpolatingControlDir : 1;
  bool mOutOfBallLookAtHint : 1;
  bool mAimingAtProjectile : 1;
  bool mAligningGrappleSwingTurn : 1;
  bool mDisableInput : 1;
  bool mNewScanScanning : 1;
  bool mOverrideRadarRadius : 1;
  bool mNoDamageLoopSfx : 1;
  bool mOutOfBallLookAtHintActor : 1;
  bool x1077_2_ : 1;
  float mEyeOffset;
  float mStepCameraOffset;
  int mBombJumpCount;
  int mBombJumpCheckDelayFrames;
  CVector3f mControlDirOverrideDir;
  rstl::reserved_vector< TUniqueId, 5 > mOrbitDisableList;
  float mDeathTime;
  float mControlDirInterpTime;
  float mControlDirInterpDur;
  TUniqueId mDeathPowerBomb;
  float mPreThinkDt;
  SPlayerFrozenStateDataShip1 mFrozenData;
  CObjectId mFrozenRequester;
  TUniqueId mFrozenEffectId;
  float mFrozenEffectAmount; // guess
  int mSustainedDamageCount;
  float mSustainedDamageTime; // guess
  float x1120_;
  float x1124_;
  int mPhazonDamageHistory[7]; // guess
  int mPhazonDamageIndex;
  float x1148_;
  float x114c_;
  float mAttachedActorStruggle;
  int mDamageLoopSfxDelayTicks;
  float mSamusExhaustedVoiceTimer;
  bool x115c_;
  bool x115d_;
  CAimingCursorMP1 mAimingCursor;
  CFinalInput mLastInput;
  float x1608_;
  float x160c_;
  bool x1610_0_ : 1;
  bool x1610_1_ : 1;
  float mInteractionTime;
  float mMaxInteractionTime;
  bool mBallJump : 1;
  bool mBallJumpFromPlatform : 1; // guess
  bool x161c_2_ : 1;
  bool x161c_3_ : 1;
  TUniqueId mBallJumpPlatform;
  rstl::single_ptr< CIIRFilter > mFreeLookFilter;
  CRelAngle x1630_;
  float x1634_;
  float x1638_;
  float x163c_;
  bool x1640_;
  bool mAllowGunFidgets;
  TSignalR< void, CStateManager&, const EPlayerScanState, const EPlayerScanState > mScanStateChanged;
  TSignalR< void, CStateManager&, const EPlayerMorphBallStateMP1 > mEnteredMorphBallState;
  TSignalR< void, CStateManager&, const bool > mFrozenStateChanged;
  bool mPhazonDamageHack;
  bool mTripleBombJumpHack;
  rstl::single_ptr< CGuiOccludedSpriteSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mScanAndGrappleQueries;
  rstl::single_ptr< SPerformanceHint > mFrozenPerformanceHint;
  CAudioHandle mDeathSfx;
  float mNearPlaneOffset; // guess
  bool mEnvironmentalRumble;
  bool x16e1_;
  bool x16e2_;
  bool x16e3_;

  friend struct SPlayerMP1Layout;
};
CHECK_SIZEOF(CPlayerMP1, 0x1700);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SPlayerMP1Layout {
  CHECK_OFFSETOF(CPlayerMP1, mMovementState, 0x3f0);
  CHECK_OFFSETOF(CPlayerMP1, mEnergyDrain, 0x410);
  CHECK_OFFSETOF(CPlayerMP1, mTimeSinceJump, 0x450);
  CHECK_OFFSETOF(CPlayerMP1, mAccelerationTable, 0x46c);
  CHECK_OFFSETOF(CPlayerMP1, mFpBounds, 0x490);
  CHECK_OFFSETOF(CPlayerMP1, mFirstPersonBox, 0x4b0);
  CHECK_OFFSETOF(CPlayerMP1, mCameraState, 0x4d0);
  CHECK_OFFSETOF(CPlayerMP1, mOrbitState, 0x4e0);
  CHECK_OFFSETOF(CPlayerMP1, mNearbyOrbitObjects, 0x520);
  CHECK_OFFSETOF(CPlayerMP1, mSidewaysDashing, 0x558);
  CHECK_OFFSETOF(CPlayerMP1, mScanState, 0x584);
  CHECK_OFFSETOF(CPlayerMP1, mGrappleState, 0x598);
  CHECK_OFFSETOF(CPlayerMP1, mInFreeLook, 0x5bc);
  CHECK_OFFSETOF(CPlayerMP1, mAimTarget, 0x5e0);
  CHECK_OFFSETOF(CPlayerMP1, mAimTargetAverage, 0x5f0);
  CHECK_OFFSETOF(CPlayerMP1, mAssistedTargetAim, 0x680);
  CHECK_OFFSETOF(CPlayerMP1, mGun, 0x690);
  CHECK_OFFSETOF(CPlayerMP1, mPlayerStuckTracker, 0x6a8);
  CHECK_OFFSETOF(CPlayerMP1, mMoveSpeed, 0x718);
  CHECK_OFFSETOF(CPlayerMP1, mGunDir, 0x750);
  CHECK_OFFSETOF(CPlayerMP1, mWasDamaged, 0x778);
  CHECK_OFFSETOF(CPlayerMP1, mMorphTime, 0x798);
  CHECK_OFFSETOF(CPlayerMP1, mTransitionBeamTransforms, 0x7b8);
  CHECK_OFFSETOF(CPlayerMP1, mTransitionAlphas, 0x968);
  CHECK_OFFSETOF(CPlayerMP1, mTransitionModels, 0x990);
  CHECK_OFFSETOF(CPlayerMP1, mStaticTimer, 0x9a0);
  CHECK_OFFSETOF(CPlayerMP1, mMorphBall, 0x9d0);
  CHECK_OFFSETOF(CPlayerMP1, mDamageLoopSfxId, 0x9f8);
  CHECK_OFFSETOF(CPlayerMP1, mVisorSteam, 0xa20);
  CHECK_OFFSETOF(CPlayerMP1, mVisorSteamShip1, 0xab0);
  CHECK_OFFSETOF(CPlayerMP1, mAnimRes, 0xb60);
  CHECK_OFFSETOF(CPlayerMP1, mBeam, 0xbc8);
  CHECK_OFFSETOF(CPlayerMP1, mUnderWaterBubblesDesc, 0xc18);
  CHECK_OFFSETOF(CPlayerMP1, mPlayerHints, 0xc40);
  CHECK_OFFSETOF(CPlayerMP1, mPlayerHintsToRemove, 0xe48);
  CHECK_OFFSETOF(CPlayerMP1, mPlayerHintsToAdd, 0xf70);
  CHECK_OFFSETOF(CPlayerMP1, mEyeOffset, 0x1078);
  CHECK_OFFSETOF(CPlayerMP1, mOrbitDisableList, 0x1094);
  CHECK_OFFSETOF(CPlayerMP1, mFrozenData, 0x10c0);
  CHECK_OFFSETOF(CPlayerMP1, mPhazonDamageHistory, 0x1128);
  CHECK_OFFSETOF(CPlayerMP1, mAimingCursor, 0x1160);
  CHECK_OFFSETOF(CPlayerMP1, mLastInput, 0x1288);
  CHECK_OFFSETOF(CPlayerMP1, mInteractionTime, 0x1614);
  CHECK_OFFSETOF(CPlayerMP1, mFreeLookFilter, 0x1628);
  CHECK_OFFSETOF(CPlayerMP1, mScanStateChanged, 0x1648);
  CHECK_OFFSETOF(CPlayerMP1, mPhazonDamageHack, 0x16c0);
  CHECK_OFFSETOF(CPlayerMP1, mScanAndGrappleQueries, 0x16c8);
  CHECK_OFFSETOF(CPlayerMP1, mDeathSfx, 0x16d8);
  CHECK_OFFSETOF(CPlayerMP1, mEnvironmentalRumble, 0x16e0);
};
#pragma clang diagnostic pop
