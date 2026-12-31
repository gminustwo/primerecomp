#include "MetroidPrime/CCreatureAnimRemapper.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CAnimationController.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CAnimationMountRiderGOC.hpp"
#include "MetroidPrime/Components/CCreatureArmorGOC.hpp"
#include "MetroidPrime/Components/CCreatureBaseGOC.hpp"
#include "MetroidPrime/Components/CCreatureChangePostureBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureCoverCombatBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureDeployActionBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureDespawnBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureEvadeBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureFallBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureFlinchGOC.hpp"
#include "MetroidPrime/Components/CCreatureHealthGOC.hpp"
#include "MetroidPrime/Components/CCreatureHecklerBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureHitReactionBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureMovementGOC.hpp"
#include "MetroidPrime/Components/CCreatureNavigateBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureRulesGOC.hpp"
#include "MetroidPrime/Components/CCreatureScriptedAnimationBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureScriptedJumpBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureSpawnBehaviorGOC.hpp"
#include "MetroidPrime/Components/CHealthPhasesGOC.hpp"
#include "MetroidPrime/Components/CPathFindGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NCreatureNavigate.hpp"
#include "MetroidPrime/NCreatureUtils.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureHitReactionBehavior.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserve_more.hpp"

// What the animations call the components' own values.
static const int skMovementContexts[] = {1, 2, 3, 4, 5, 6};
static const int skLocomotionAnimations[] = {0, 1, 2, 3, 4};
static const int skContactZones[] = {7, 1, 2, 3, 4, 5, 6, 3, 3, 4, 4};
static const int skMovementDirections[] = {1, 2, 3, 4, 5, 6, 0}; // the last one is for no direction

CCreatureAnimRemapper::CCreatureAnimRemapper()
: mEntityId(kInvalidUniqueId)
, mAnimControllerId(kInvalidUniqueId)
, mBehChangePostureId(kInvalidUniqueId)
, mBehDeployActionId(kInvalidUniqueId)
, mBehDespawnId(kInvalidUniqueId)
, mBehEvadeId(kInvalidUniqueId)
, mBehFallId(kInvalidUniqueId)
, mBehFlinchId(kInvalidUniqueId)
, mBehHecklerId(kInvalidUniqueId)
, mBehHitReactionId(kInvalidUniqueId)
, mBehHurlId(kInvalidUniqueId)
, mBehNavToTargetId(kInvalidUniqueId)
, mBehScriptedOneShotAnimId(kInvalidUniqueId)
, mBehaviorScriptedJumpAnimId(kInvalidUniqueId)
, mBehSpawnId(kInvalidUniqueId)
, mCoverCombatBehaviorId(kInvalidUniqueId)
, x40_(kInvalidUniqueId)
, mHealthId(kInvalidUniqueId)
, mHealthPhasesId(kInvalidUniqueId)
, mMovementId(kInvalidUniqueId)
, mRulesId(kInvalidUniqueId)
, mArmorId(kInvalidUniqueId)
, mMountRiderId(kInvalidUniqueId)
, mCalculateFidgetType() {}

void CCreatureAnimRemapper::Initialize(const CEntityGOC& entity) {
  mEntityId = entity.GetUniqueId();
}

void CCreatureAnimRemapper::ResetForGeneration(CStateManager& mgr) {
  mEntityId = kInvalidUniqueId;
  mAnimControllerId = kInvalidUniqueId;
  mBehChangePostureId = kInvalidUniqueId;
  mBehDeployActionId = kInvalidUniqueId;
  mBehDespawnId = kInvalidUniqueId;
  mBehEvadeId = kInvalidUniqueId;
  mBehFallId = kInvalidUniqueId;
  mBehFlinchId = kInvalidUniqueId;
  mBehHecklerId = kInvalidUniqueId;
  mBehHitReactionId = kInvalidUniqueId;
  mBehHurlId = kInvalidUniqueId;
  mBehNavToTargetId = kInvalidUniqueId;
  mBehScriptedOneShotAnimId = kInvalidUniqueId;
  mBehSpawnId = kInvalidUniqueId;
  mCoverCombatBehaviorId = kInvalidUniqueId;
  x40_ = kInvalidUniqueId;
  mHealthId = kInvalidUniqueId;
  mHealthPhasesId = kInvalidUniqueId;
  mMovementId = kInvalidUniqueId;
  mRulesId = kInvalidUniqueId;
  mArmorId = kInvalidUniqueId;
  mMountRiderId = kInvalidUniqueId;
  // The game forgets mBehaviorScriptedJumpAnimId.
}

const CEntityGOC* CCreatureAnimRemapper::GetEntityGOC(const CStateManager& mgr) const {
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(mEntityId);
  return component != nullptr ? component->EntityGOC() : nullptr;
}

inline TUniqueId CCreatureAnimRemapper::FindId(const CStateManager& mgr, TUniqueId& id, uint componentType) const {
  if (id == kInvalidUniqueId) {
    id = GetEntityGOC(mgr)->GetFirstComponentByComponentType(EGOComponentType(componentType));
  }
  return id;
}

TUniqueId CCreatureAnimRemapper::GetMountRiderId(const CStateManager& mgr) const {
  return FindId(mgr, mMountRiderId, kGOC_AnimationMountRider);
}

void CCreatureAnimRemapper::ConnectCalculateFidgetType(const CStateManager& mgr,
                                                       const TCalculateFidgetTypeCallback& callback) {
  mCalculateFidgetType = callback;
}

CPASAnimParm CCreatureAnimRemapper::RemapContactZone(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                                     uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = CalculateAtRuntime_ContactZone(mgr);
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapArmorHitSeverity(const CStateManager& mgr,
                                                          const CFSMParameterData::Parms& parms, uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = CalculateAtRuntime_ArmorHitSeverity(mgr);
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapPosture(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                                 uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = CalculateAtRuntime_Posture(mgr);
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapHoldingState(const CFSMParameterData::Parms& parms, uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = CalculateAtRuntime_HoldingState();
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapRequestedPosture(const CStateManager& mgr,
                                                          const CFSMParameterData::Parms& parms, uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = CalculateAtRuntime_RequestedPosture(mgr);
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapMovementContext(const CStateManager& mgr,
                                                         const CFSMParameterData::Parms& parms, uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = CalculateAtRuntime_MovementContext(mgr);
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapDespawnVariation(const CStateManager& mgr,
                                                          const CFSMParameterData::Parms& parms, uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = CalculateAtRuntime_DespawnVariation(mgr);
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapLocomotionAnimation(const CStateManager& mgr,
                                                             const CFSMParameterData::Parms& parms, uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 5) {
    value = CalculateAtRuntime_LocomotionAnimation(mgr);
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapHitSeverity(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                                     uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = CalculateAtRuntime_HitSeverity(mgr);
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapFidgetType(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                                    uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = CalculateAtRuntime_FidgetType(mgr);
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapFlinchType(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                                    uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = CalculateAtRuntime_FlinchType(mgr);
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapLocomotionAnimationPhase(const CFSMParameterData::Parms& parms,
                                                                  uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = CalculateAtRuntime_LocomotionAnimationPhase();
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapLandLocomotionState(const CStateManager& mgr,
                                                             const CFSMParameterData::Parms& parms, uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = CalculateAtRuntime_LandLocomotionState(mgr);
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapRunningTurnSpeed(const CStateManager& mgr,
                                                          const CFSMParameterData::Parms& parms, uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = CalculateAtRuntime_RunningTurnSpeed(mgr);
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapRunningTurnDirection(const CFSMParameterData::Parms& parms, uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = CalculateAtRuntime_RunningTurnDirection();
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapStepTurnDirection(const CFSMParameterData::Parms& parms, uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = CalculateAtRuntime_StepTurnDirection();
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapStepTurnAngle(const CFSMParameterData::Parms& parms, uint index) const {
  return CPASAnimParm::FromReal32(0.f);
}

CPASAnimParm CCreatureAnimRemapper::RemapRequestedMovementContext(const CStateManager& mgr,
                                                                  const CFSMParameterData::Parms& parms,
                                                                  uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = CalculateAtRuntime_RequestedMovementContext(mgr);
  }
  return CPASAnimParm::FromEnum(value);
}

int CCreatureAnimRemapper::CalculateAtRuntime_MovementContext(const CStateManager& mgr) const {
  if (const CCreatureMovementGOC* const component =
          CCreatureMovementGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(GetMovementId(mgr)))) {
    return skMovementContexts[component->GetMovementContext()];
  }
  return 1;
}

int CCreatureAnimRemapper::CalculateAtRuntime_ContactZone(const CStateManager& mgr) const {
  if (const CCreatureRulesGOC* const component =
          CCreatureRulesGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(GetRulesId(mgr)))) {
    return skContactZones[component->GetContactZone()];
  }
  return 3;
}

int CCreatureAnimRemapper::CalculateAtRuntime_LandLocomotionState(const CStateManager& mgr) const {
  if (const CCreatureFallBehaviorGOC* const component =
          CCreatureFallBehaviorGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(GetBehFallId(mgr)))) {
    return component->GetLandLocomotionState();
  }
  return 1;
}

int CCreatureAnimRemapper::CalculateAtRuntime_DespawnVariation(const CStateManager& mgr) const {
  if (const CCreatureDespawnBehaviorGOC* const component =
          CCreatureDespawnBehaviorGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(GetBehDespawnId(mgr)))) {
    return component->GetDespawnVariation();
  }
  return 1;
}

int CCreatureAnimRemapper::CalculateAtRuntime_Posture(const CStateManager& mgr) const {
  if (const CCreatureChangePostureBehaviorGOC* const component = CCreatureChangePostureBehaviorGOC::CastToConstPtr(
          mgr.GetObjectManager().GetComponentById(GetBehChangePostureId(mgr)))) {
    return component->GetPostureAnimParam();
  }
  return 1;
}

int CCreatureAnimRemapper::CalculateAtRuntime_RequestedPosture(const CStateManager& mgr) const {
  if (const CCreatureChangePostureBehaviorGOC* const component = CCreatureChangePostureBehaviorGOC::CastToConstPtr(
          mgr.GetObjectManager().GetComponentById(GetBehChangePostureId(mgr)))) {
    return component->GetRequestedPostureAnimParam();
  }
  return 1;
}

int CCreatureAnimRemapper::CalculateAtRuntime_RequestedMovementContext(const CStateManager& mgr) const {
  if (const CCreatureMovementGOC* const component =
          CCreatureMovementGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(GetMovementId(mgr)))) {
    const uint requested = uint(component->GetRequestedMovementContext());
    return skMovementContexts[requested < 6 ? int(requested) : component->GetMovementContext()];
  }
  return 1;
}

int CCreatureAnimRemapper::CalculateAtRuntime_ArmorHitSeverity(const CStateManager& mgr) const {
  if (const CCreatureArmorGOC* const component =
          CCreatureArmorGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(GetArmorId(mgr)))) {
    return component->GetHitSeverity();
  }
  return 1;
}

int CCreatureAnimRemapper::CalculateAtRuntime_FlinchType(const CStateManager& mgr) const {
  if (const CCreatureFlinchGOC* const component =
          CCreatureFlinchGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(GetBehFlinchId(mgr)))) {
    return component->GetFlinchType();
  }
  return 1;
}

int CCreatureAnimRemapper::CalculateAtRuntime_LocomotionAnimation(const CStateManager& mgr) const {
  if (const CAnimationControllerGOC* const component =
          CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(GetAnimControllerId(mgr)))) {
    const uint state = uint(component->GetAnimationController().GetLocomotionState().GetState());
    if (state < 5) {
      return skLocomotionAnimations[state];
    }
  }
  return 4;
}

int CCreatureAnimRemapper::CalculateAtRuntime_HitSeverity(const CStateManager& mgr) const {
  const CStateManagerObject& objects = mgr.GetObjectManager();
  const CCreatureHealthGOC* const health =
      CCreatureHealthGOC::CastToConstPtr(objects.GetComponentById(GetHealthId(mgr)));
  if (health != nullptr && (health->IsDying() || health->IsDead())) {
    return 2;
  }
  if (const CCreatureRulesGOC* const rules =
          CCreatureRulesGOC::CastToConstPtr(objects.GetComponentById(GetRulesId(mgr)))) {
    static const uint skStrongContacts = 0x30040; // which kinds of contact these are isn't known
    return (rules->GetContactResult().GetTypes().GetBits() & skStrongContacts) != 0 ? 1 : 3;
  }
  return 1;
}

int CCreatureAnimRemapper::CalculateAtRuntime_FidgetType(const CStateManager& mgr) const {
  return mCalculateFidgetType ? mCalculateFidgetType(mgr) : NCreaturePasDefs::EFidgetType(1);
}

int CCreatureAnimRemapper::CalculateAtRuntime_HoldingState() const {
  return 1;
}

int CCreatureAnimRemapper::CalculateAtRuntime_RunningTurnDirection() const {
  return 1;
}

int CCreatureAnimRemapper::CalculateAtRuntime_StepTurnDirection() const {
  return 1;
}

int CCreatureAnimRemapper::CalculateAtRuntime_LocomotionAnimationPhase() const {
  return 1;
}

float CCreatureAnimRemapper::CalculateAtRuntime_StepTurnAngle() const {
  return 90.f;
}

int CCreatureAnimRemapper::CalculateAtRuntime_RunningTurnSpeed(const CStateManager& mgr) const {
  return 2;
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersActiveTurn(const CStateManager& mgr, int state,
                                                                   const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapTurnDirectionActiveTurn(mgr, parms, 0);
  parms[1] = RemapTurnAngleActiveTurn(mgr, parms, 1);
  parms[2] = RemapLocomotionAnimationActiveTurn(mgr, parms, 2);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersChangeMovementContext(const CStateManager& mgr, int state,
                                                                              const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapMovementContext(mgr, parms, 0);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersChangePosture(const CStateManager& mgr, int state,
                                                                      const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapRequestedPosture(mgr, parms, 0);
  parms[1] = RemapShouldShout(mgr, parms, 1);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersContactReaction(const CStateManager& mgr, int state,
                                                                        const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapContactZone(mgr, parms, 0);
  parms[1] = RemapMovementContext(mgr, parms, 1);
  parms[2] = RemapPosture(mgr, parms, 2);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersContactReactionSidestep(const CStateManager& mgr, int state,
                                                                                const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapContactZone(mgr, parms, 0);
  parms[1] = RemapMovementContext(mgr, parms, 1);
  parms[3] = RemapPosture(mgr, parms, 3);
  parms[2] = RemapMovementDirection(mgr, parms, 2);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersCoverEnter(const CStateManager& mgr, int state,
                                                                   const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapCoverType(mgr, parms, 0);
  parms[1] = RemapCoverEntryMethod(mgr, parms, 1);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersDirectionalLocomotion(const CStateManager& mgr, int state,
                                                                              const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapLocomotionAnimation(mgr, parms, 0);
  parms[1] = RemapMovementContext(mgr, parms, 1);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersDirectionalLocomotionInto(const CStateManager& mgr, int state,
                                                                                  const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapLocomotionAnimationDirectionalLocomotionIntoOutOf(mgr, parms, 0);
  parms[1] = RemapMovementContext(mgr, parms, 1);
  return CFSMParameterData(state, parms);
}

CFSMParameterData
CCreatureAnimRemapper::RemapParametersDirectionalLocomotionOutOf(const CStateManager& mgr, int state,
                                                                 const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapLocomotionAnimationDirectionalLocomotionIntoOutOf(mgr, parms, 0);
  parms[1] = RemapMovementContext(mgr, parms, 1);
  return CFSMParameterData(state, parms);
}

CFSMParameterData
CCreatureAnimRemapper::RemapParametersFollowSurfaceChangeForwardDirection(const CStateManager& mgr, int state,
                                                                          const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapPosture(mgr, parms, 0);
  return CFSMParameterData(state, parms);
}

CFSMParameterData
CCreatureAnimRemapper::RemapParametersFollowSurfaceChangeSidestepDirection(const CStateManager& mgr, int state,
                                                                           const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapPosture(mgr, parms, 0);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersFollowSurfaceForwards(const CStateManager& mgr, int state,
                                                                              const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapPosture(mgr, parms, 0);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersFollowSurfaceSidestep(const CStateManager& mgr, int state,
                                                                              const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapPosture(mgr, parms, 0);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersForwardLocomotionApproach(const CStateManager& mgr, int state,
                                                                                  const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapLocomotionAnimation(mgr, parms, 0);
  parms[1] = RemapPosture(mgr, parms, 1);
  parms[2] = RemapTurnDirectionForwardLocomotionApproach(mgr, parms, 2);
  parms[3] = RemapAngleForwardLocomotionApproach(mgr, parms, 3);
  return CFSMParameterData(state, parms);
}

CFSMParameterData
CCreatureAnimRemapper::RemapParametersForwardLocomotionChangeAnim(const CStateManager& mgr, int state,
                                                                  const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[1] = RemapLocomotionAnimation(mgr, parms, 1);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersForwardLocomotionInto(const CStateManager& mgr, int state,
                                                                              const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapMovementContext(mgr, parms, 0);
  parms[1] = RemapLocomotionAnimation(mgr, parms, 1);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersHitReaction_ToFlee(const CStateManager& mgr, int state,
                                                                           const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapMovementDirection(mgr, parms, 0);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersJump(const CStateManager& mgr, int state,
                                                             const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[1] = RemapLocomotionAnimation(mgr, parms, 1);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersKnockbackProceduralCycle(const CStateManager& mgr, int state,
                                                                                 const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[1] = RemapContactZone(mgr, parms, 1);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersLeapAttackJump(const CStateManager& mgr, int state,
                                                                       const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[1] = RemapActionAnimSet(mgr, parms, 1);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersActionSequence(const CStateManager& mgr, int state,
                                                                       const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapActionSequenceAnim(mgr, parms, 0);
  parms[1] = RemapActionAnimSet(mgr, parms, 1);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersParkourJump(const CStateManager& mgr, int state,
                                                                    const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[1] = RemapParkourJumpDirection(mgr, parms, 1);
  parms[2] = RemapLocomotionAnimation(mgr, parms, 2);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersPathControlFlee(const CStateManager& mgr, int state,
                                                                        const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[1] = RemapMovementDirection(mgr, parms, 1);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersProne(const CStateManager& mgr, int state,
                                                              const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[1] = RemapContactZone(mgr, parms, 1);
  parms[2] = RemapPosture(mgr, parms, 2);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersShootVolley(const CStateManager& mgr, int state,
                                                                    const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[1] = RemapActionAnimSet(mgr, parms, 1);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersSkidTurn(const CStateManager& mgr, int state,
                                                                 const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapTurnDirectionSkidTurn(mgr, parms, 0);
  parms[1] = RemapTurnAngleSkidTurn(mgr, parms, 1);
  parms[2] = RemapLocomotionAnimation(mgr, parms, 2);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersStep(const CStateManager& mgr, int state,
                                                             const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapStepDirection(mgr, parms, 0);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersStunReactionOneShot(const CStateManager& mgr, int state,
                                                                            const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[1] = RemapMovementContext(mgr, parms, 1);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersTurnUsingAngle(const CStateManager& mgr, int state,
                                                                       const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapTurnDirection(mgr, parms, 0);
  parms[2] = RemapPosture(mgr, parms, 2);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersTurnUsingSpeed(const CStateManager& mgr, int state,
                                                                       const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapTurnDirection(mgr, parms, 0);
  parms[1] = RemapTurnAngle(mgr, parms, 1);
  parms[2] = RemapLocomotionAnimation(mgr, parms, 2);
  return CFSMParameterData(state, parms);
}

TUniqueId CCreatureAnimRemapper::GetMovementId(const CStateManager& mgr) const {
  return FindId(mgr, mMovementId, kGOC_CreatureMovement);
}

TUniqueId CCreatureAnimRemapper::GetRulesId(const CStateManager& mgr) const {
  return FindId(mgr, mRulesId, kGOC_CreatureRules);
}

TUniqueId CCreatureAnimRemapper::GetBehFallId(const CStateManager& mgr) const {
  return FindId(mgr, mBehFallId, kGOC_CreatureFallBehavior);
}

TUniqueId CCreatureAnimRemapper::GetCoverCombatBehaviorId(const CStateManager& mgr) const {
  return FindId(mgr, mCoverCombatBehaviorId, kGOC_CreatureCoverCombatBehavior);
}

TUniqueId CCreatureAnimRemapper::GetBehEvadeId(const CStateManager& mgr) const {
  return FindId(mgr, mBehEvadeId, kGOC_CreatureEvadeBehavior);
}

TUniqueId CCreatureAnimRemapper::GetHealthId(const CStateManager& mgr) const {
  return FindId(mgr, mHealthId, kGOC_CreatureHealth);
}

TUniqueId CCreatureAnimRemapper::GetArmorId(const CStateManager& mgr) const {
  return FindId(mgr, mArmorId, kGOC_CreatureArmor);
}

TUniqueId CCreatureAnimRemapper::GetBehScriptedOneShotAnimId(const CStateManager& mgr) const {
  return FindId(mgr, mBehScriptedOneShotAnimId, kGOC_CreatureScriptedAnimationBehavior);
}

TUniqueId CCreatureAnimRemapper::GetBehaviorScriptedJumpAnimId(const CStateManager& mgr) const {
  return FindId(mgr, mBehaviorScriptedJumpAnimId, kGOC_CreatureScriptedJumpBehavior);
}

TUniqueId CCreatureAnimRemapper::GetBehSpawnId(const CStateManager& mgr) const {
  return FindId(mgr, mBehSpawnId, kGOC_CreatureSpawnBehavior);
}

TUniqueId CCreatureAnimRemapper::GetBehNavToTargetId(const CStateManager& mgr) const {
  return FindId(mgr, mBehNavToTargetId, kGOC_CreatureNavigateBehavior);
}

TUniqueId CCreatureAnimRemapper::GetBehHecklerId(const CStateManager& mgr) const {
  return FindId(mgr, mBehHecklerId, kGOC_CreatureHecklerBehavior);
}

TUniqueId CCreatureAnimRemapper::GetBehDeployActionId(const CStateManager& mgr) const {
  return FindId(mgr, mBehDeployActionId, kGOC_CreatureDeployActionBehavior);
}

TUniqueId CCreatureAnimRemapper::GetAnimControllerId(const CStateManager& mgr) const {
  return FindId(mgr, mAnimControllerId, kGOC_AnimationController);
}

TUniqueId CCreatureAnimRemapper::GetHealthPhasesId(const CStateManager& mgr) const {
  return FindId(mgr, mHealthPhasesId, kGOC_HealthPhases);
}

TUniqueId CCreatureAnimRemapper::GetBehChangePostureId(const CStateManager& mgr) const {
  return FindId(mgr, mBehChangePostureId, kGOC_CreatureChangePostureBehavior);
}

TUniqueId CCreatureAnimRemapper::GetBehFlinchId(const CStateManager& mgr) const {
  return FindId(mgr, mBehFlinchId, kGOC_CreatureFlinch);
}

TUniqueId CCreatureAnimRemapper::GetBehDespawnId(const CStateManager& mgr) const {
  return FindId(mgr, mBehDespawnId, kGOC_CreatureDespawnBehavior);
}

TUniqueId CCreatureAnimRemapper::GetBehHitReactionId(const CStateManager& mgr) const {
  return FindId(mgr, mBehHitReactionId, kGOC_CreatureHitReactionBehavior);
}

TUniqueId CCreatureAnimRemapper::GetBehHurlId(const CStateManager& mgr) const {
  return FindId(mgr, mBehHurlId, kGOC_CreatureHurlBehavior);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersArmorHitReaction(const CStateManager& mgr, int state,
                                                                         const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapContactZone(mgr, parms, 0);
  parms[1] = RemapAttackTypeOther(mgr, parms, 1);
  parms[2] = RemapArmorHitSeverity(mgr, parms, 2);
  parms[3] = RemapPosture(mgr, parms, 3);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersBumpReaction(const CStateManager& mgr, int state,
                                                                     const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapContactZone(mgr, parms, 0);
  parms[1] = RemapBumpStrength(mgr, parms, 1);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersCarryObject(const CStateManager& mgr, int state,
                                                                    const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[1] = RemapHoldingState(parms, 1);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersDespawn(const CStateManager& mgr, int state,
                                                                const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapMovementContext(mgr, parms, 0);
  parms[1] = RemapDespawnVariation(mgr, parms, 1);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersEvade(const CStateManager& mgr, int state,
                                                              const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapEvadeDirection(mgr, parms, 0);
  parms[1] = RemapEvadeStrength(mgr, parms, 1);
  parms[2] = RemapLocomotionAnimation(mgr, parms, 2);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersJuke(const CStateManager& mgr, int state,
                                                             const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapEvadeDirection(mgr, parms, 0);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersFall(const CStateManager& mgr, int state,
                                                             const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[1] = RemapPosture(mgr, parms, 1);
  parms[2] = RemapHitSeverity(mgr, parms, 2);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersFidget(const CStateManager& mgr, int state,
                                                               const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapFidgetType(mgr, parms, 0);
  parms[1] = RemapMovementContext(mgr, parms, 1);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersFlinchReaction(const CStateManager& mgr, int state,
                                                                       const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapFlinchType(mgr, parms, 0);
  parms[1] = RemapAttackTypeOther(mgr, parms, 1);
  parms[2] = RemapHoldingState(parms, 2);
  parms[3] = RemapMovementContext(mgr, parms, 3);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersForwardLocomotion(const CStateManager& mgr, int state,
                                                                          const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[1] = RemapPosture(mgr, parms, 1);
  parms[2] = RemapHoldingState(parms, 2);
  parms[3] = RemapMovementContext(mgr, parms, 3);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersForwardLocomotionArrival(const CStateManager& mgr, int state,
                                                                                 const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapLocomotionAnimation(mgr, parms, 0);
  parms[1] = RemapPosture(mgr, parms, 1);
  parms[2] = RemapLocomotionAnimationPhase(parms, 2);
  parms[3] = RemapHoldingState(parms, 3);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersHeckleScripted(const CStateManager& mgr, int state,
                                                                       const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapHeckleAnimation(mgr, parms, 0);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersHitReaction(const CStateManager& mgr, int state,
                                                                    const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapContactZone(mgr, parms, 0);
  parms[1] = RemapMovementContext(mgr, parms, 1);
  parms[2] = RemapHitSeverity(mgr, parms, 2);
  parms[3] = RemapAttackTypeOther(mgr, parms, 3);
  parms[4] = RemapPosture(mgr, parms, 4);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersHurlReaction(const CStateManager& mgr, int state,
                                                                     const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[1] = RemapHitSeverity(mgr, parms, 1);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersHurlReactionFall(const CStateManager& mgr, int state,
                                                                         const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[1] = RemapHitSeverity(mgr, parms, 1);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersIdle(const CStateManager& mgr, int state,
                                                             const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapPosture(mgr, parms, 0);
  parms[1] = RemapMovementContext(mgr, parms, 1);
  parms[2] = RemapHoldingState(parms, 2);
  parms[3] = RemapWallFacing(mgr, parms, 3);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersKnockbackReaction(const CStateManager& mgr, int state,
                                                                          const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapContactZone(mgr, parms, 0);
  parms[2] = RemapHitSeverity(mgr, parms, 2);
  parms[3] = RemapAttackTypeOther(mgr, parms, 3);
  parms[4] = RemapMovementContext(mgr, parms, 4);
  return CFSMParameterData(state, parms);
}

CFSMParameterData
CCreatureAnimRemapper::RemapParametersKnockbackReactionWallSlide(const CStateManager& mgr, int state,
                                                                 const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapContactZone(mgr, parms, 0);
  parms[2] = RemapHitSeverity(mgr, parms, 2);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersLand(const CStateManager& mgr, int state,
                                                             const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapPosture(mgr, parms, 0);
  parms[1] = RemapHoldingState(parms, 1);
  parms[2] = RemapLandLocomotionState(mgr, parms, 2);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersLedgeAssist(const CStateManager& mgr, int state,
                                                                    const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[2] = RemapLocomotionAnimation(mgr, parms, 2);
  parms[1] = RemapLocomotionAnimationPhase(parms, 1);
  parms[0] = RemapLedgeAssistStepUpHeight(mgr, parms, 0);
  parms[3] = RemapHoldingState(parms, 3);
  parms[4] = RemapPosture(mgr, parms, 4);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersRunningTurn(const CStateManager& mgr, int state,
                                                                    const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[2] = RemapRunningTurnSpeed(mgr, parms, 2);
  parms[0] = RemapRunningTurnDirection(parms, 0);
  parms[3] = RemapLocomotionAnimationPhase(parms, 3);
  parms[4] = RemapMovementContext(mgr, parms, 4);
  parms[5] = RemapPosture(mgr, parms, 5);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersScriptedOneShotAnimation(const CStateManager& mgr, int state,
                                                                                 const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapScriptedOneShotAnimation(mgr, parms, 0);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersScriptedJump(const CStateManager& mgr, int state,
                                                                     const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[1] = RemapScriptedJumpAnimationSet(mgr, parms, 1);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersSpawn(const CStateManager& mgr, int state,
                                                              const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapSpawnType(mgr, parms, 0);
  parms[1] = RemapPosture(mgr, parms, 1);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersStepTurn(const CStateManager& mgr, int state,
                                                                 const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[1] = RemapStepTurnDirection(parms, 1);
  parms[2] = RemapStepTurnAngle(parms, 2);
  parms[3] = RemapPosture(mgr, parms, 3);
  parms[4] = RemapHoldingState(parms, 4);
  parms[5] = RemapMovementContext(mgr, parms, 5);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersTurn(const CStateManager& mgr, int state,
                                                             const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapTurnDirection(mgr, parms, 0);
  parms[1] = RemapTurnAngle(mgr, parms, 1);
  parms[2] = RemapPosture(mgr, parms, 2);
  parms[3] = RemapHoldingState(parms, 3);
  parms[4] = RemapMovementContext(mgr, parms, 4);
  return CFSMParameterData(state, parms);
}

CFSMParameterData CCreatureAnimRemapper::RemapParametersAdvanceHealthPhase(const CStateManager& mgr, int state,
                                                                           const CFSMParameterData& data) const {
  CFSMParameterData::Parms parms = data.GetParms();
  parms[0] = RemapHealthPhase(mgr, parms, 0);
  return CFSMParameterData(state, parms);
}

CPASAnimParm CCreatureAnimRemapper::RemapAttackTypeOther(const CStateManager& mgr,
                                                         const CFSMParameterData::Parms& parms, uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = CalculateAtRuntime_AttackTypeOther(mgr);
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapAttackTypeSelf(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                                        uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = CalculateAtRuntime_AttackTypeSelf(mgr);
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapWallFacing(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                                    uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = CalculateAtRuntime_WallFacing(mgr);
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapLedgeAssistStepUpHeight(const CStateManager& mgr,
                                                                 const CFSMParameterData::Parms& parms,
                                                                 uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = CalculateAtRuntime_LedgeAssistStepUpHeight(mgr);
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapBumpStrength(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                                      uint index) const {
  const int value = parms[index].GetEnumValue();
  return CPASAnimParm::FromEnum(value != 0 ? value : 1);
}

CPASAnimParm CCreatureAnimRemapper::RemapShouldShout(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                                     uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = 2;
    if (const CCreatureChangePostureBehaviorGOC* const component = CCreatureChangePostureBehaviorGOC::CastToConstPtr(
            mgr.GetObjectManager().GetComponentById(GetBehChangePostureId(mgr)))) {
      value = component->ShouldShout(mgr) ? 1 : 2;
    }
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapMovementDirection(const CStateManager& mgr,
                                                           const CFSMParameterData::Parms& parms, uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = 0;
    if (const CCreatureMovementGOC* const component =
            CCreatureMovementGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(GetMovementId(mgr)))) {
      value = skMovementDirections[component->GetMovementDirection()];
    }
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapCoverType(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                                   uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = 0;
    if (const CCreatureCoverCombatBehaviorGOC* const component = CCreatureCoverCombatBehaviorGOC::CastToConstPtr(
            mgr.GetObjectManager().GetComponentById(GetCoverCombatBehaviorId(mgr)))) {
      value = component->GetCoverTypeAnimParam(mgr);
    }
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapCoverEntryMethod(const CStateManager& mgr,
                                                          const CFSMParameterData::Parms& parms, uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = 0;
    if (const CCreatureCoverCombatBehaviorGOC* const component = CCreatureCoverCombatBehaviorGOC::CastToConstPtr(
            mgr.GetObjectManager().GetComponentById(GetCoverCombatBehaviorId(mgr)))) {
      value = component->GetCoverEntryMethod();
    }
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapLocomotionAnimationDirectionalLocomotionIntoOutOf(
    const CStateManager& mgr, const CFSMParameterData::Parms& parms, uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 5) {
    value = 5;
    if (const CCreatureNavigateBehaviorGOC* const component = CCreatureNavigateBehaviorGOC::CastToConstPtr(
            mgr.GetObjectManager().GetComponentById(GetBehNavToTargetId(mgr)))) {
      value = skLocomotionAnimations[component->CallLocomotionStateOverrideFunctor(mgr)];
    }
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapEvadeDirection(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                                        uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = 0;
    if (const CCreatureEvadeBehaviorGOC* const component =
            CCreatureEvadeBehaviorGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(GetBehEvadeId(mgr)))) {
      value = component->GetEvadeDirection();
    }
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapEvadeStrength(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                                       uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = 0;
    if (const CCreatureEvadeBehaviorGOC* const component =
            CCreatureEvadeBehaviorGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(GetBehEvadeId(mgr)))) {
      value = component->GetEvadeStrength();
    }
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapHeckleAnimation(const CStateManager& mgr,
                                                         const CFSMParameterData::Parms& parms, uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = 1;
    if (const CCreatureHecklerBehaviorGOC* const component = CCreatureHecklerBehaviorGOC::CastToConstPtr(
            mgr.GetObjectManager().GetComponentById(GetBehHecklerId(mgr)))) {
      value = component->GetScriptedAnimation();
    }
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapParkourJumpDirection(const CStateManager& mgr,
                                                              const CFSMParameterData::Parms& parms, uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = 2;
    if (const CAnimationControllerGOC* const component = CAnimationControllerGOC::CastToConstPtr(
            mgr.GetObjectManager().GetComponentById(GetAnimControllerId(mgr)))) {
      value = component->GetAnimationController().GetParkourJumpState().GetJumpDirection();
    }
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapScriptedOneShotAnimation(const CStateManager& mgr,
                                                                  const CFSMParameterData::Parms& parms,
                                                                  uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = 1;
    if (const CCreatureScriptedAnimationBehaviorGOC* const component =
            CCreatureScriptedAnimationBehaviorGOC::CastToConstPtr(
                mgr.GetObjectManager().GetComponentById(GetBehScriptedOneShotAnimId(mgr)))) {
      value = component->GetOneShotAnimation();
    }
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapSpawnType(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                                   uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = 1;
    if (const CCreatureSpawnBehaviorGOC* const component =
            CCreatureSpawnBehaviorGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(GetBehSpawnId(mgr)))) {
      value = component->GetAnimationType();
    }
  }
  return CPASAnimParm::FromEnum(value);
}

int CCreatureAnimRemapper::CalculateAtRuntime_LedgeAssistStepUpHeight(const CStateManager& mgr) const {
  if (const CCreatureNavigateBehaviorGOC* const component = CCreatureNavigateBehaviorGOC::CastToConstPtr(
          mgr.GetObjectManager().GetComponentById(GetBehNavToTargetId(mgr)))) {
    return component->GetLedgeAssistStepUpHeight();
  }
  return 1;
}

CPASAnimParm CCreatureAnimRemapper::RemapHealthPhase(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                                     uint index) const {
  int value = parms[index].GetInt32Value();
  if (const CHealthPhasesGOC* const component =
          CHealthPhasesGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(GetHealthPhasesId(mgr)))) {
    value = component->GetCurrentPhase();
  }
  return CPASAnimParm::FromInt32(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapTimeUntilBeat(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                                       uint index) const {
  return CPASAnimParm::FromReal32(3.4028235e38f);
}

// How badly it is hurt: 1 is not at all, then one more for each third of its health.
CPASAnimParm CCreatureAnimRemapper::RemapHealth(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                                uint index) const {
  int value = 1;
  if (const CCreatureHealthGOC* const component =
          CCreatureHealthGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(GetHealthId(mgr)))) {
    const int max = component->GetMaxHealth();
    const int lost = max - component->GetHealthAsInt();
    if (max > 3 && lost > 0) {
      value = lost / ((max - 1) / 3) + 2;
    }
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapShieldAction(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                                      uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    static const uint skShieldContact = 0x200; // which kind of contact this is isn't known
    const CStateManagerObject& objects = mgr.GetObjectManager();
    const CCreatureRulesGOC* const rules = CCreatureRulesGOC::CastToConstPtr(objects.GetComponentById(GetRulesId(mgr)));
    if (rules != nullptr && (rules->GetContactResult().GetTypes().GetBits() & skShieldContact) != 0) {
      value = 2;
    } else {
      const CCreatureHitReactionBehaviorGOC* const reaction =
          CCreatureHitReactionBehaviorGOC::CastToConstPtr(objects.GetComponentById(GetBehHitReactionId(mgr)));
      value = reaction != nullptr &&
                      reaction->Getx228() >=
                          static_cast< const SLdrCreatureHitReactionBehavior& >(reaction->GetProperties()).x1c_
                  ? 2
                  : 1;
    }
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapAttackTypeBoth(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                                        uint index) const {
  CPASAnimParm value = RemapAttackTypeOther(mgr, parms, index);
  if (value.GetEnumValue() == 1 || value.GetEnumValue() == -1) {
    value = RemapAttackTypeSelf(mgr, parms, index);
  }
  return value;
}

int CCreatureAnimRemapper::CalculateAtRuntime_AttackTypeSelf(const CStateManager& mgr) const {
  if (const CCreatureRulesGOC* const component =
          CCreatureRulesGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(GetRulesId(mgr)))) {
    const CDataEnumValue& type = component->GetContactResult().x174_;
    if (type.IsValid()) {
      return NCreatureUtils::attack_type_pasdef_enum_from_data_enum(type);
    }
  }
  return 1;
}

int CCreatureAnimRemapper::CalculateAtRuntime_AttackTypeOther(const CStateManager& mgr) const {
  if (const CCreatureRulesGOC* const component =
          CCreatureRulesGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(GetRulesId(mgr)))) {
    const CDataEnumValue& type = component->GetContactResult().mDamageInfo.GetWeaponType();
    if (type.IsValid()) {
      return NCreatureUtils::attack_type_pasdef_enum_from_data_enum(type);
    }
  }
  return 1;
}

int CCreatureAnimRemapper::CalculateAtRuntime_WallFacing(const CStateManager& mgr) const {
  if (const CCreatureMovementGOC* const component =
          CCreatureMovementGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(GetMovementId(mgr)))) {
    if (component->GetMovementContext() == 5 &&
        CVector3f::Dot(CVector3f::skUpVector, component->GetDirectionVectorWR(mgr, NActorMovement::kD_Right)) > 0.f) {
      return 1;
    }
  }
  return 2;
}

CPASAnimParm CCreatureAnimRemapper::RemapActionAnimSet(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                                       uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = 1;
    const CStateManagerObject& objects = mgr.GetObjectManager();
    if (const CCreatureDeployActionBehaviorGOC* const component =
            CCreatureDeployActionBehaviorGOC::CastToConstPtr(objects.GetComponentById(GetBehDeployActionId(mgr)))) {
      const int set = component->GetCurrentActionAnimSet();
      objects.GetComponentById(mEntityId); // the game does nothing with it
      if (set < 21) {
        value = set + 1;
      }
    }
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapActionSequenceAnim(const CStateManager& mgr,
                                                            const CFSMParameterData::Parms& parms, uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = 5;
    if (const CCreatureDeployActionBehaviorGOC* const component = CCreatureDeployActionBehaviorGOC::CastToConstPtr(
            mgr.GetObjectManager().GetComponentById(GetBehDeployActionId(mgr)))) {
      const uint type = uint(component->GetCurrentActionSequenceAnimType());
      value = type < 18 ? int(type) : 5;
    }
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapScriptedJumpAnimationSet(const CStateManager& mgr,
                                                                  const CFSMParameterData::Parms& parms,
                                                                  uint index) const {
  const CCreatureScriptedJumpBehaviorGOC* const component = CCreatureScriptedJumpBehaviorGOC::CastToConstPtr(
      mgr.GetObjectManager().GetComponentById(GetBehaviorScriptedJumpAnimId(mgr)));
  const CDataEnumValue& value = component != nullptr ? component->GetJumpAnimation() : CDataEnumValue::Invalid();
  return CPASAnimParm::FromHash(value.GetId());
}

CPASAnimParm CCreatureAnimRemapper::RemapLocomotionAnimationActiveTurn(const CStateManager& mgr,
                                                                       const CFSMParameterData::Parms& parms,
                                                                       uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 5) {
    const CStateManagerObject& objects = mgr.GetObjectManager();
    if (const CAnimationControllerGOC* const controller =
            CAnimationControllerGOC::CastToConstPtr(objects.GetComponentById(GetAnimControllerId(mgr)))) {
      if (const CCreatureNavigateBehaviorGOC* const navigate =
              CCreatureNavigateBehaviorGOC::CastToConstPtr(objects.GetComponentById(GetBehNavToTargetId(mgr)))) {
        value =
            skLocomotionAnimations[controller->GetAnimationController().GetLocomotionState().GetLocomotionStateForSpeed(
                mgr, navigate->GetMoveSpeed())];
      }
    }
  }
  return CPASAnimParm::FromEnum(value);
}

// The creature's place. The game inlines this; the name is a guess.
static inline const CEntityGOC::SPlacement& PlacementOf(const CStateManager& mgr, TUniqueId entity) {
  return mgr.GetObjectManager().GetComponentById(entity)->EntityGOC()->Placement();
}

static inline CVector3f WithoutHeight(const CVector3f& v) {
  return CVector3f(v.GetX(), 0.f, v.GetZ());
}

// 1: to the right, 2: to the left.
static inline int SideOfTurn(const CVector3f& from, const CVector3f& to) {
  return from.GetZ() * to.GetX() + from.GetY() * to.GetY() - from.GetX() * to.GetZ() < 0.f ? 2 : 1;
}

static inline float DegreesBetween(const CVector3f& a, const CVector3f& b) {
  return CMath::Rad2Rev(CVector3f::GetAngleDiff(a, b)) * 360.f;
}

CPASAnimParm CCreatureAnimRemapper::RemapTurnDirectionActiveTurn(const CStateManager& mgr,
                                                                 const CFSMParameterData::Parms& parms,
                                                                 uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = 1;
    if (const CCreatureNavigateBehaviorGOC* const component = CCreatureNavigateBehaviorGOC::CastToConstPtr(
            mgr.GetObjectManager().GetComponentById(GetBehNavToTargetId(mgr)))) {
      const CPathFindSearch& search = *component->GetPathfindingComponent(mgr)->GetSearch();
      if (search.GetWayPoints().size() != 0) {
        const CVector3f to = search.GetNextPoint().GetPointWR() - PlacementOf(mgr, mEntityId).mTranslation;
        value = CVector3f::Dot(to, PlacementOf(mgr, mEntityId).mTransform.GetColumn(0)) < 0.f ? 2 : 1;
      }
    }
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapTurnAngleActiveTurn(const CStateManager& mgr,
                                                             const CFSMParameterData::Parms& parms, uint index) const {
  float angle = parms[index].GetReal32Value();
  if (const CCreatureNavigateBehaviorGOC* const component = CCreatureNavigateBehaviorGOC::CastToConstPtr(
          mgr.GetObjectManager().GetComponentById(GetBehNavToTargetId(mgr)))) {
    const CPathFindSearch& search = *component->GetPathfindingComponent(mgr)->GetSearch();
    if (search.GetWayPoints().size() > 0) {
      const CVector3f to = search.GetNextPoint().GetPointWR() - PlacementOf(mgr, mEntityId).mTranslation;
      if (to.IsNormalizable()) {
        const CVector3f facing = PlacementOf(mgr, mEntityId).mTransform.GetColumn(2);
        angle = DegreesBetween(facing, to.AsNormalized());
      }
    }
  }
  return CPASAnimParm::FromReal32(angle);
}

CPASAnimParm CCreatureAnimRemapper::RemapTurnDirectionForwardLocomotionApproach(const CStateManager& mgr,
                                                                                const CFSMParameterData::Parms& parms,
                                                                                uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = 1;
    const CStateManagerObject& objects = mgr.GetObjectManager();
    if (const CCreatureNavigateBehaviorGOC* const component =
            CCreatureNavigateBehaviorGOC::CastToConstPtr(objects.GetComponentById(GetBehNavToTargetId(mgr)))) {
      const CPathFindSearch& search = *component->GetPathfindingComponent(mgr)->GetSearch();
      if (search.GetWayPoints().size() == 2) {
        const CGameObjectComponent* const target = objects.GetComponentById(component->GetOrientationTarget(mgr));
        if (target != nullptr && target->EntityGOC() != nullptr) {
          const CVector3f position = target->EntityGOC()->Placement().mTranslation;
          const CPathPoint& end = search.GetWayPoints()[1];
          const CVector3f path =
              WithoutHeight(end.GetPointWR() - search.GetWayPoints()[0].GetPointWR()).AsNormalizedOrZero();
          const CVector3f toTarget = WithoutHeight(position - end.GetPointWR()).AsNormalizedOrZero();
          value = SideOfTurn(path, toTarget);
        }
      }
    }
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapAngleForwardLocomotionApproach(const CStateManager& mgr,
                                                                        const CFSMParameterData::Parms& parms,
                                                                        uint index) const {
  const CStateManagerObject& objects = mgr.GetObjectManager();
  if (const CCreatureNavigateBehaviorGOC* const component =
          CCreatureNavigateBehaviorGOC::CastToConstPtr(objects.GetComponentById(GetBehNavToTargetId(mgr)))) {
    const CPathFindSearch& search = *component->GetPathfindingComponent(mgr)->GetSearch();
    if (search.GetWayPoints().size() == 2) {
      const CGameObjectComponent* const target = objects.GetComponentById(component->GetOrientationTarget(mgr));
      if (target != nullptr && target->EntityGOC() != nullptr) {
        const CVector3f position = target->EntityGOC()->Placement().mTranslation;
        const CPathPoint& end = search.GetWayPoints()[1];
        const CVector3f path =
            WithoutHeight(end.GetPointWR() - search.GetWayPoints()[0].GetPointWR()).AsNormalizedOrZero();
        const CVector3f toTarget = WithoutHeight(position - end.GetPointWR()).AsNormalizedOrZero();
        return CPASAnimParm::FromReal32(DegreesBetween(path, toTarget));
      }
    }
  }
  return CPASAnimParm::FromReal32(0.f);
}

CPASAnimParm CCreatureAnimRemapper::RemapTurnDirectionSkidTurn(const CStateManager& mgr,
                                                               const CFSMParameterData::Parms& parms,
                                                               uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = 1;
    if (const CCreatureNavigateBehaviorGOC* const component = CCreatureNavigateBehaviorGOC::CastToConstPtr(
            mgr.GetObjectManager().GetComponentById(GetBehNavToTargetId(mgr)))) {
      const CPathFindSearch& search = *component->GetPathfindingComponent(mgr)->GetSearch();
      const CPathFindSearch::TPoints& points = search.GetWayPoints();
      if (points.size() > 2) {
        const CVector3f position = PlacementOf(mgr, mEntityId).mTranslation;
        const bool skipFirst = NCreatureNavigate::PointsTooCloseForTurn(points[0].GetPointWR(), points[1].GetPointWR());
        const int last = skipFirst ? 3 : 2;
        if (last < points.size()) {
          const CVector3f corner = points[skipFirst ? 2 : 1].GetPointWR();
          const CVector3f end = points[last].GetPointWR();
          const CVector3f in = corner - position;
          const CVector3f out = end - corner;
          if (in.IsNormalizable() && out.IsNormalizable()) {
            value = SideOfTurn(in, out);
          }
        }
      }
    }
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapTurnAngleSkidTurn(const CStateManager& mgr,
                                                           const CFSMParameterData::Parms& parms, uint index) const {
  float angle = parms[index].GetReal32Value();
  if (const CCreatureNavigateBehaviorGOC* const component = CCreatureNavigateBehaviorGOC::CastToConstPtr(
          mgr.GetObjectManager().GetComponentById(GetBehNavToTargetId(mgr)))) {
    const CPathFindSearch& search = *component->GetPathfindingComponent(mgr)->GetSearch();
    const CPathFindSearch::TPoints& points = search.GetWayPoints();
    if (points.size() > 1) {
      const CVector3f facing = PlacementOf(mgr, mEntityId).mTransform.GetColumn(2);
      const CVector3f position = PlacementOf(mgr, mEntityId).mTranslation;
      const bool skipFirst = NCreatureNavigate::PointsTooCloseForTurn(points[0].GetPointWR(), points[1].GetPointWR());
      const int first = skipFirst ? 2 : 1;
      if (first < points.size()) {
        const CVector3f corner = points[first].GetPointWR();
        const CVector3f in = corner - position;
        if (in.IsNormalizable()) {
          static const float skTurnAround = 167.5f; // the name is a guess
          const float toCorner = DegreesBetween(facing, in);
          const int last = skipFirst ? 3 : 2;
          if (toCorner > skTurnAround) {
            angle = toCorner;
          } else if (last < points.size()) {
            const CVector3f out = points[last].GetPointWR() - corner;
            if (out.IsNormalizable()) {
              angle = DegreesBetween(in, out);
            }
          }
        }
      }
    }
  }
  return CPASAnimParm::FromReal32(angle);
}

CPASAnimParm CCreatureAnimRemapper::RemapStepDirection(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                                       uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = 1;
    if (const CCreatureNavigateBehaviorGOC* const component = CCreatureNavigateBehaviorGOC::CastToConstPtr(
            mgr.GetObjectManager().GetComponentById(GetBehNavToTargetId(mgr)))) {
      const CPathFindSearch& search = *component->GetPathfindingComponent(mgr)->GetSearch();
      if (search.GetWayPoints().size() == 2) {
        CVector3f step = search.GetWayPoints()[1].GetPointWR() - search.GetWayPoints()[0].GetPointWR();
        if (step.IsNormalizable()) {
          step.Normalize();
          const CTransform4f& xf = PlacementOf(mgr, mEntityId).mTransform;
          const float forward = CVector3f::Dot(xf.GetColumn(2), step);
          if (forward > 0.70710677f) {
            value = 1;
          } else if (forward < -0.70710677f) {
            value = 2;
          } else {
            value = CVector3f::Dot(step, xf.GetColumn(0)) < 0.f ? 4 : 3;
          }
        }
      }
    }
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapTurnDirection(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                                       uint index) const {
  int value = parms[index].GetEnumValue();
  if (value == 0) {
    value = 1;
    if (const CAnimationControllerGOC* const component = CAnimationControllerGOC::CastToConstPtr(
            mgr.GetObjectManager().GetComponentById(GetAnimControllerId(mgr)))) {
      const CVector3f facing = component->GetAnimationController().GetTargetFacing();
      if (facing.IsNormalizable()) {
        value = component->GetAnimationController().GetAngleFromDesiredDirection(facing).AsRadians() > 0.f ? 1 : 2;
      }
    }
  }
  return CPASAnimParm::FromEnum(value);
}

CPASAnimParm CCreatureAnimRemapper::RemapTurnAngle(const CStateManager& mgr, const CFSMParameterData::Parms& parms,
                                                   uint index) const {
  float angle = parms[index].GetReal32Value();
  if (const CAnimationControllerGOC* const component =
          CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(GetAnimControllerId(mgr)))) {
    const CVector3f facing = component->GetAnimationController().GetTargetFacing();
    if (facing.IsNormalizable()) {
      angle = __builtin_fabsf(component->GetAnimationController().GetAngleFromDesiredDirection(facing).AsDegrees());
    }
  }
  return CPASAnimParm::FromReal32(angle);
}
