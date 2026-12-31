#pragma once

#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/FSM/CFSMParameterData.hpp"
#include "MetroidPrime/NCreaturePasDefs.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CEntityGOC;
class CStateManager;

// Fills in what an animation state leaves open (which way, how hard, in which posture) with what the creature's components say
// at the moment. The names of the fields and of the first two typedefs are guesses.
class CCreatureAnimRemapper {
public:
  typedef CFSMParameterData (CCreatureAnimRemapper::*TRemapFunction)(const CStateManager&, int,
                                                                     const CFSMParameterData&) const;
  typedef TFunctorR< const CFSMParameterData, const CStateManager&, const int, const CFSMParameterData& > TRemapFunctor;
  typedef TFunctorR< const NCreaturePasDefs::EFidgetType, const CStateManager& > TCalculateFidgetTypeCallback;

  // How one state's parameters are filled in: by a function of this class, or by somebody else.
  struct SRemapParametersEntry {
    inline SRemapParametersEntry(int state, TRemapFunction function)
    : mStateId(state), mFunction(function), mFunctor() {}
    inline SRemapParametersEntry(int state, const TRemapFunctor& functor)
    : mStateId(state), mFunction(nullptr), mFunctor(functor) {}

    inline bool operator<(const SRemapParametersEntry& other) const { return mStateId < other.mStateId; }

    int mStateId;
    TRemapFunction mFunction;
    TRemapFunctor mFunctor;
  };
  CHECK_SIZEOF(SRemapParametersEntry, 0x38);

  CCreatureAnimRemapper();
  void Initialize(const CEntityGOC& entity);
  void ResetForGeneration(CStateManager& mgr);
  const CFSMParameterData RemapParameters(const CStateManager& mgr, const CFSMParameterData& data) const;
  void ConnectCalculateFidgetType(const CStateManager& mgr, const TCalculateFidgetTypeCallback& callback);
  void AddAnimationStateMappingFunctor(int stateId, const TRemapFunctor& functor);
  const CEntityGOC* GetEntityGOC(const CStateManager& mgr) const;
  TUniqueId GetMountRiderId(const CStateManager& mgr) const;

  int CalculateAtRuntime_LocomotionAnimation(const CStateManager& mgr) const;

private:
  TRemapFunction FindRemapParametersFunction(NCreaturePasDefs::EAnimationState state) const;
  TRemapFunctor FindRemapParametersFunctor(NCreaturePasDefs::EAnimationState state) const;
  // The game inlines it; the name is a guess.
  inline TUniqueId FindId(const CStateManager& mgr, TUniqueId& id, uint componentType) const;

  CFSMParameterData RemapParametersActiveTurn(const CStateManager& mgr, int state, const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersChangeMovementContext(const CStateManager& mgr, int state,
                                                         const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersChangePosture(const CStateManager& mgr, int state,
                                                 const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersContactReaction(const CStateManager& mgr, int state,
                                                   const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersContactReactionSidestep(const CStateManager& mgr, int state,
                                                           const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersCoverEnter(const CStateManager& mgr, int state, const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersDirectionalLocomotion(const CStateManager& mgr, int state,
                                                         const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersDirectionalLocomotionInto(const CStateManager& mgr, int state,
                                                             const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersDirectionalLocomotionOutOf(const CStateManager& mgr, int state,
                                                              const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersFollowSurfaceChangeForwardDirection(const CStateManager& mgr, int state,
                                                                       const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersFollowSurfaceChangeSidestepDirection(const CStateManager& mgr, int state,
                                                                        const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersFollowSurfaceForwards(const CStateManager& mgr, int state,
                                                         const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersFollowSurfaceSidestep(const CStateManager& mgr, int state,
                                                         const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersForwardLocomotionApproach(const CStateManager& mgr, int state,
                                                             const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersForwardLocomotionChangeAnim(const CStateManager& mgr, int state,
                                                               const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersForwardLocomotionInto(const CStateManager& mgr, int state,
                                                         const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersHitReaction_ToFlee(const CStateManager& mgr, int state,
                                                      const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersJump(const CStateManager& mgr, int state, const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersKnockbackProceduralCycle(const CStateManager& mgr, int state,
                                                            const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersLeapAttackJump(const CStateManager& mgr, int state,
                                                  const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersActionSequence(const CStateManager& mgr, int state,
                                                  const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersParkourJump(const CStateManager& mgr, int state,
                                               const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersPathControlFlee(const CStateManager& mgr, int state,
                                                   const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersProne(const CStateManager& mgr, int state, const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersShootVolley(const CStateManager& mgr, int state,
                                               const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersSkidTurn(const CStateManager& mgr, int state, const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersStep(const CStateManager& mgr, int state, const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersStunReactionOneShot(const CStateManager& mgr, int state,
                                                       const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersTurnUsingAngle(const CStateManager& mgr, int state,
                                                  const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersTurnUsingSpeed(const CStateManager& mgr, int state,
                                                  const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersArmorHitReaction(const CStateManager& mgr, int state,
                                                    const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersBumpReaction(const CStateManager& mgr, int state,
                                                const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersCarryObject(const CStateManager& mgr, int state,
                                               const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersDespawn(const CStateManager& mgr, int state, const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersEvade(const CStateManager& mgr, int state, const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersJuke(const CStateManager& mgr, int state, const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersFall(const CStateManager& mgr, int state, const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersFidget(const CStateManager& mgr, int state, const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersFlinchReaction(const CStateManager& mgr, int state,
                                                  const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersForwardLocomotion(const CStateManager& mgr, int state,
                                                     const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersForwardLocomotionArrival(const CStateManager& mgr, int state,
                                                            const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersHeckleScripted(const CStateManager& mgr, int state,
                                                  const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersHitReaction(const CStateManager& mgr, int state,
                                               const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersHurlReaction(const CStateManager& mgr, int state,
                                                const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersHurlReactionFall(const CStateManager& mgr, int state,
                                                    const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersIdle(const CStateManager& mgr, int state, const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersKnockbackReaction(const CStateManager& mgr, int state,
                                                     const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersKnockbackReactionWallSlide(const CStateManager& mgr, int state,
                                                              const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersLand(const CStateManager& mgr, int state, const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersLedgeAssist(const CStateManager& mgr, int state,
                                               const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersRunningTurn(const CStateManager& mgr, int state,
                                               const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersScriptedOneShotAnimation(const CStateManager& mgr, int state,
                                                            const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersScriptedJump(const CStateManager& mgr, int state,
                                                const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersSpawn(const CStateManager& mgr, int state, const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersStepTurn(const CStateManager& mgr, int state, const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersTurn(const CStateManager& mgr, int state, const CFSMParameterData& data) const;
  CFSMParameterData RemapParametersAdvanceHealthPhase(const CStateManager& mgr, int state,
                                                      const CFSMParameterData& data) const;
  CPASAnimParm RemapTurnDirectionActiveTurn(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                            uint index) const;
  CPASAnimParm RemapTurnAngleActiveTurn(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                        uint index) const;
  CPASAnimParm RemapLocomotionAnimationActiveTurn(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                                  uint index) const;
  CPASAnimParm RemapContactZone(const CStateManager& mgr, const CFSMParameterData::Parms& parms, uint index) const;
  CPASAnimParm RemapAttackTypeOther(const CStateManager& mgr, const CFSMParameterData::Parms& parms, uint index) const;
  CPASAnimParm RemapArmorHitSeverity(const CStateManager& mgr, const CFSMParameterData::Parms& parms, uint index) const;
  CPASAnimParm RemapPosture(const CStateManager& mgr, const CFSMParameterData::Parms& parms, uint index) const;
  CPASAnimParm RemapHealthPhase(const CStateManager& mgr, const CFSMParameterData::Parms& parms, uint index) const;
  CPASAnimParm RemapBumpStrength(const CStateManager& mgr, const CFSMParameterData::Parms& parms, uint index) const;
  CPASAnimParm RemapHoldingState(const CFSMParameterData::Parms& parms, uint index) const;
  CPASAnimParm RemapRequestedPosture(const CStateManager& mgr, const CFSMParameterData::Parms& parms, uint index) const;
  CPASAnimParm RemapShouldShout(const CStateManager& mgr, const CFSMParameterData::Parms& parms, uint index) const;
  CPASAnimParm RemapMovementContext(const CStateManager& mgr, const CFSMParameterData::Parms& parms, uint index) const;
  CPASAnimParm RemapDespawnVariation(const CStateManager& mgr, const CFSMParameterData::Parms& parms, uint index) const;
  CPASAnimParm RemapMovementDirection(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                      uint index) const;
  CPASAnimParm RemapCoverType(const CStateManager& mgr, const CFSMParameterData::Parms& parms, uint index) const;
  CPASAnimParm RemapCoverEntryMethod(const CStateManager& mgr, const CFSMParameterData::Parms& parms, uint index) const;
  CPASAnimParm RemapLocomotionAnimation(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                        uint index) const;
  CPASAnimParm RemapLocomotionAnimationDirectionalLocomotionIntoOutOf(const CStateManager& mgr,
                                                                      const CFSMParameterData::Parms& parms,
                                                                      uint index) const;
  CPASAnimParm RemapEvadeDirection(const CStateManager& mgr, const CFSMParameterData::Parms& parms, uint index) const;
  CPASAnimParm RemapEvadeStrength(const CStateManager& mgr, const CFSMParameterData::Parms& parms, uint index) const;
  CPASAnimParm RemapHitSeverity(const CStateManager& mgr, const CFSMParameterData::Parms& parms, uint index) const;
  CPASAnimParm RemapFidgetType(const CStateManager& mgr, const CFSMParameterData::Parms& parms, uint index) const;
  CPASAnimParm RemapFlinchType(const CStateManager& mgr, const CFSMParameterData::Parms& parms, uint index) const;
  CPASAnimParm RemapTurnDirectionForwardLocomotionApproach(const CStateManager& mgr,
                                                           const CFSMParameterData::Parms& parms, uint index) const;
  CPASAnimParm RemapAngleForwardLocomotionApproach(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                                   uint index) const;
  CPASAnimParm RemapLocomotionAnimationPhase(const CFSMParameterData::Parms& parms, uint index) const;
  CPASAnimParm RemapHeckleAnimation(const CStateManager& mgr, const CFSMParameterData::Parms& parms, uint index) const;
  CPASAnimParm RemapLandLocomotionState(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                        uint index) const;
  CPASAnimParm RemapRunningTurnSpeed(const CStateManager& mgr, const CFSMParameterData::Parms& parms, uint index) const;
  CPASAnimParm RemapRunningTurnDirection(const CFSMParameterData::Parms& parms, uint index) const;
  CPASAnimParm RemapStepTurnDirection(const CFSMParameterData::Parms& parms, uint index) const;
  CPASAnimParm RemapStepTurnAngle(const CFSMParameterData::Parms& parms, uint index) const;
  CPASAnimParm RemapLedgeAssistStepUpHeight(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                            uint index) const;
  CPASAnimParm RemapActionAnimSet(const CStateManager& mgr, const CFSMParameterData::Parms& parms, uint index) const;
  CPASAnimParm RemapActionSequenceAnim(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                       uint index) const;
  CPASAnimParm RemapParkourJumpDirection(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                         uint index) const;
  CPASAnimParm RemapScriptedOneShotAnimation(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                             uint index) const;
  CPASAnimParm RemapScriptedJumpAnimationSet(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                             uint index) const;
  CPASAnimParm RemapTurnDirectionSkidTurn(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                          uint index) const;
  CPASAnimParm RemapTurnAngleSkidTurn(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                      uint index) const;
  CPASAnimParm RemapWallFacing(const CStateManager& mgr, const CFSMParameterData::Parms& parms, uint index) const;
  CPASAnimParm RemapSpawnType(const CStateManager& mgr, const CFSMParameterData::Parms& parms, uint index) const;
  CPASAnimParm RemapStepDirection(const CStateManager& mgr, const CFSMParameterData::Parms& parms, uint index) const;
  CPASAnimParm RemapTurnDirection(const CStateManager& mgr, const CFSMParameterData::Parms& parms, uint index) const;
  CPASAnimParm RemapTurnAngle(const CStateManager& mgr, const CFSMParameterData::Parms& parms, uint index) const;
  TUniqueId GetMovementId(const CStateManager& mgr) const;
  TUniqueId GetRulesId(const CStateManager& mgr) const;
  TUniqueId GetBehFallId(const CStateManager& mgr) const;
  TUniqueId GetCoverCombatBehaviorId(const CStateManager& mgr) const;
  TUniqueId GetBehEvadeId(const CStateManager& mgr) const;
  CPASAnimParm RemapAttackTypeBoth(const CStateManager& mgr, const CFSMParameterData::Parms& parms, uint index) const;
  CPASAnimParm RemapAttackTypeSelf(const CStateManager& mgr, const CFSMParameterData::Parms& parms, uint index) const;
  TUniqueId GetHealthId(const CStateManager& mgr) const;
  CPASAnimParm RemapRequestedMovementContext(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                             uint index) const;
  TUniqueId GetArmorId(const CStateManager& mgr) const;
  TUniqueId GetBehScriptedOneShotAnimId(const CStateManager& mgr) const;
  TUniqueId GetBehaviorScriptedJumpAnimId(const CStateManager& mgr) const;
  TUniqueId GetBehSpawnId(const CStateManager& mgr) const;
  TUniqueId GetBehNavToTargetId(const CStateManager& mgr) const;
  TUniqueId GetBehHecklerId(const CStateManager& mgr) const;
  TUniqueId GetBehDeployActionId(const CStateManager& mgr) const;
  CPASAnimParm RemapTimeUntilBeat(const CStateManager& mgr, const CFSMParameterData::Parms& parms, uint index) const;
  TUniqueId GetAnimControllerId(const CStateManager& mgr) const;
  CPASAnimParm RemapHealth(const CStateManager& mgr, const CFSMParameterData::Parms& parms, uint index) const;
  TUniqueId GetHealthPhasesId(const CStateManager& mgr) const;
  TUniqueId GetBehChangePostureId(const CStateManager& mgr) const;
  TUniqueId GetBehFlinchId(const CStateManager& mgr) const;
  TUniqueId GetBehDespawnId(const CStateManager& mgr) const;
  CPASAnimParm RemapShieldAction(const CStateManager& mgr, const CFSMParameterData::Parms& parms, uint index) const;
  TUniqueId GetBehHitReactionId(const CStateManager& mgr) const;
  TUniqueId GetBehHurlId(const CStateManager& mgr) const;
  int CalculateAtRuntime_MovementContext(const CStateManager& mgr) const;
  int CalculateAtRuntime_AttackTypeSelf(const CStateManager& mgr) const;
  int CalculateAtRuntime_AttackTypeOther(const CStateManager& mgr) const;
  int CalculateAtRuntime_WallFacing(const CStateManager& mgr) const;
  int CalculateAtRuntime_LedgeAssistStepUpHeight(const CStateManager& mgr) const;
  int CalculateAtRuntime_ContactZone(const CStateManager& mgr) const;
  int CalculateAtRuntime_LandLocomotionState(const CStateManager& mgr) const;
  int CalculateAtRuntime_DespawnVariation(const CStateManager& mgr) const;
  int CalculateAtRuntime_Posture(const CStateManager& mgr) const;
  int CalculateAtRuntime_RequestedPosture(const CStateManager& mgr) const;
  int CalculateAtRuntime_RequestedMovementContext(const CStateManager& mgr) const;
  int CalculateAtRuntime_ArmorHitSeverity(const CStateManager& mgr) const;
  int CalculateAtRuntime_FlinchType(const CStateManager& mgr) const;
  int CalculateAtRuntime_HitSeverity(const CStateManager& mgr) const;
  int CalculateAtRuntime_FidgetType(const CStateManager& mgr) const;
  int CalculateAtRuntime_HoldingState() const;
  int CalculateAtRuntime_RunningTurnDirection() const;
  int CalculateAtRuntime_StepTurnDirection() const;
  int CalculateAtRuntime_LocomotionAnimationPhase() const;
  float CalculateAtRuntime_StepTurnAngle() const;
  int CalculateAtRuntime_RunningTurnSpeed(const CStateManager& mgr) const;

  TUniqueId mEntityId;
  // The components, looked up when they are first needed.
  mutable TUniqueId mAnimControllerId;
  mutable TUniqueId mBehChangePostureId;
  mutable TUniqueId mBehDeployActionId;
  mutable TUniqueId mBehDespawnId;
  mutable TUniqueId mBehEvadeId;
  mutable TUniqueId mBehFallId;
  mutable TUniqueId mBehFlinchId;
  mutable TUniqueId mBehHecklerId;
  mutable TUniqueId mBehHitReactionId;
  mutable TUniqueId mBehHurlId;
  mutable TUniqueId mBehNavToTargetId;
  mutable TUniqueId mBehScriptedOneShotAnimId;
  mutable TUniqueId mBehaviorScriptedJumpAnimId;
  mutable TUniqueId mBehSpawnId;
  mutable TUniqueId mCoverCombatBehaviorId;
  mutable TUniqueId x40_;
  mutable TUniqueId mHealthId;
  mutable TUniqueId mHealthPhasesId;
  mutable TUniqueId mMovementId;
  mutable TUniqueId mRulesId;
  mutable TUniqueId mArmorId;
  mutable TUniqueId mMountRiderId;
  rstl::vector< SRemapParametersEntry > mFunctors;
  TCalculateFidgetTypeCallback mCalculateFidgetType;
};
CHECK_SIZEOF(CCreatureAnimRemapper, 0x90);
