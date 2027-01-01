// The way from a state to the function that fills in its parameters. A file of its own, so that the functions in the table are
// the game's to the checker.
#include "MetroidPrime/CCreatureAnimRemapper.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationMountRiderGOC.hpp"
#include "MetroidPrime/Components/CCreatureBaseGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserve_more.hpp"

struct SStateIdLess {
  inline bool operator()(const CCreatureAnimRemapper::SRemapParametersEntry& entry, int state) const {
    return entry.mStateId < state;
  }
  inline bool operator()(int state, const CCreatureAnimRemapper::SRemapParametersEntry& entry) const {
    return state < entry.mStateId;
  }
};

// The states are hashes of their names, which aren't known.
CCreatureAnimRemapper::TRemapFunction
CCreatureAnimRemapper::FindRemapParametersFunction(NCreaturePasDefs::EAnimationState state) const {
  static bool sSorted = false;
  // The byte behind the table keeps its end apart from the variable that follows it, for the checker.
  static struct {
    SRemapParametersEntry mEntries[56];
    char mEnd;
  } sTable = {{
      {int(0x2f582746), &CCreatureAnimRemapper::RemapParametersActiveTurn},
      {int(0xf56646e4), &CCreatureAnimRemapper::RemapParametersArmorHitReaction},
      {int(0x4cd01a63), &CCreatureAnimRemapper::RemapParametersBumpReaction},
      {int(0xd4344b80), &CCreatureAnimRemapper::RemapParametersCarryObject},
      {int(0xaa137f61), &CCreatureAnimRemapper::RemapParametersChangeMovementContext},
      {int(0x4a3392f3), &CCreatureAnimRemapper::RemapParametersChangePosture},
      {int(0x2ca4b871), &CCreatureAnimRemapper::RemapParametersContactReaction},
      {int(0x2a4e7983), &CCreatureAnimRemapper::RemapParametersContactReactionSidestep},
      {int(0x0ab8ec99), &CCreatureAnimRemapper::RemapParametersCoverEnter},
      {int(0x7d9ea232), &CCreatureAnimRemapper::RemapParametersDespawn},
      {int(0xc52f2a4c), &CCreatureAnimRemapper::RemapParametersDirectionalLocomotion},
      {int(0xc74ad7cd), &CCreatureAnimRemapper::RemapParametersDirectionalLocomotionInto},
      {int(0xe7dee56b), &CCreatureAnimRemapper::RemapParametersDirectionalLocomotionOutOf},
      {int(0x4c031484), &CCreatureAnimRemapper::RemapParametersEvade},
      {int(0x7c19261e), &CCreatureAnimRemapper::RemapParametersJuke},
      {int(0xfc6ce68c), &CCreatureAnimRemapper::RemapParametersFall},
      {int(0x84f3ed8c), &CCreatureAnimRemapper::RemapParametersFidget},
      {int(0x79eff103), &CCreatureAnimRemapper::RemapParametersFlinchReaction},
      {int(0xf0f3386b), &CCreatureAnimRemapper::RemapParametersFollowSurfaceChangeForwardDirection},
      {int(0x5f278fdd), &CCreatureAnimRemapper::RemapParametersFollowSurfaceChangeSidestepDirection},
      {int(0x418c57af), &CCreatureAnimRemapper::RemapParametersFollowSurfaceForwards},
      {int(0xb7ef06a0), &CCreatureAnimRemapper::RemapParametersFollowSurfaceSidestep},
      {int(0xf54a9779), &CCreatureAnimRemapper::RemapParametersForwardLocomotion},
      {int(0x51b08df0), &CCreatureAnimRemapper::RemapParametersForwardLocomotionApproach},
      {int(0x06036cb0), &CCreatureAnimRemapper::RemapParametersForwardLocomotionArrival},
      {int(0xb4765ea8), &CCreatureAnimRemapper::RemapParametersForwardLocomotionChangeAnim},
      {int(0x4f2d6166), &CCreatureAnimRemapper::RemapParametersForwardLocomotionInto},
      {int(0x4c59f12a), &CCreatureAnimRemapper::RemapParametersHeckleScripted},
      {int(0x7a33b4ff), &CCreatureAnimRemapper::RemapParametersHitReaction},
      {int(0x48a61dbb), &CCreatureAnimRemapper::RemapParametersHitReaction_ToFlee},
      {int(0x6264170b), &CCreatureAnimRemapper::RemapParametersHurlReaction},
      {int(0x6e5593f5), &CCreatureAnimRemapper::RemapParametersHurlReactionFall},
      {int(0x794804a6), &CCreatureAnimRemapper::RemapParametersIdle},
      {int(0x9b5b6527), &CCreatureAnimRemapper::RemapParametersJump},
      {int(0x0dde6a1c), &CCreatureAnimRemapper::RemapParametersKnockbackProceduralCycle},
      {int(0xc6c01257), &CCreatureAnimRemapper::RemapParametersKnockbackReaction},
      {int(0xd50ca56e), &CCreatureAnimRemapper::RemapParametersKnockbackReactionWallSlide},
      {int(0x325abcef), &CCreatureAnimRemapper::RemapParametersLand},
      {int(0x1bf0c47d), &CCreatureAnimRemapper::RemapParametersLedgeAssist},
      {int(0x51f7ffcd), &CCreatureAnimRemapper::RemapParametersLeapAttackJump},
      {int(0x18ba169d), &CCreatureAnimRemapper::RemapParametersActionSequence},
      {int(0x8fc3c786), &CCreatureAnimRemapper::RemapParametersParkourJump},
      {int(0xaf4ef6cf), &CCreatureAnimRemapper::RemapParametersPathControlFlee},
      {int(0xb2fa3c6c), &CCreatureAnimRemapper::RemapParametersProne},
      {int(0x03e99516), &CCreatureAnimRemapper::RemapParametersRunningTurn},
      {int(0x21a59918), &CCreatureAnimRemapper::RemapParametersScriptedOneShotAnimation},
      {int(0xf3be47e8), &CCreatureAnimRemapper::RemapParametersScriptedJump},
      {int(0x134ce72d), &CCreatureAnimRemapper::RemapParametersShootVolley},
      {int(0x163762fc), &CCreatureAnimRemapper::RemapParametersSkidTurn},
      {int(0x2871defb), &CCreatureAnimRemapper::RemapParametersSpawn},
      {int(0xcfaa1dea), &CCreatureAnimRemapper::RemapParametersStep},
      {int(0x0ab1dabf), &CCreatureAnimRemapper::RemapParametersStepTurn},
      {int(0xb5527a5d), &CCreatureAnimRemapper::RemapParametersStunReactionOneShot},
      {int(0x80c82835), &CCreatureAnimRemapper::RemapParametersTurn},
      {int(0xdb4418db), &CCreatureAnimRemapper::RemapParametersTurnUsingAngle},
      {int(0x08729b8b), &CCreatureAnimRemapper::RemapParametersTurnUsingSpeed},
  }};
  SRemapParametersEntry* const functions = sTable.mEntries;
  const int count = 56;
  if (!sSorted) {
    rstl::sort(functions, functions + count);
    sSorted = true;
  }
  const SRemapParametersEntry* const end = functions + count;
  const SRemapParametersEntry* const it =
      rstl::binary_find< const SRemapParametersEntry* >(functions, end, int(state), SStateIdLess());
  return it != end ? it->mFunction : nullptr;
}

CCreatureAnimRemapper::TRemapFunctor
CCreatureAnimRemapper::FindRemapParametersFunctor(NCreaturePasDefs::EAnimationState state) const {
  if (mFunctors.size() != 0) {
    const SRemapParametersEntry* const end = mFunctors.data() + mFunctors.size();
    const SRemapParametersEntry* const it = rstl::binary_find(mFunctors.data(), end, int(state), SStateIdLess());
    if (it != end) {
      return it->mFunctor;
    }
  }
  return TRemapFunctor();
}

void CCreatureAnimRemapper::AddAnimationStateMappingFunctor(int stateId, const TRemapFunctor& functor) {
  rstl::reserve_more(mFunctors, 1);
  mFunctors.push_back(SRemapParametersEntry(stateId, functor));
  rstl::sort(mFunctors.begin(), mFunctors.end());
}

// A creature that rides on another moves as that one does.
const CFSMParameterData CCreatureAnimRemapper::RemapParameters(const CStateManager& mgr,
                                                         const CFSMParameterData& data) const {
  const CStateManagerObject& objects = mgr.GetObjectManager();
  if (const CAnimationMountRiderGOC* const rider =
          CAnimationMountRiderGOC::CastToConstPtr(objects.GetComponentById(GetMountRiderId(mgr)))) {
    const CGameObjectComponent* const mount = objects.GetComponentById(rider->GetMountId());
    if (mount != nullptr && mount->EntityGOC() != nullptr) {
      const TUniqueId id = mount->EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureBase));
      if (id != kInvalidUniqueId) {
        if (const CCreatureBaseGOC* const creature =
                static_cast< const CCreatureBaseGOC* >(const_cast< CStateManagerObject& >(objects).ComponentById(id))) {
          return creature->GetAnimRemapper().RemapParameters(mgr, data);
        }
      }
    }
  }
  const int state = data.GetStateId();
  if (const TRemapFunction function = FindRemapParametersFunction(NCreaturePasDefs::EAnimationState(state))) {
    return (this->*function)(mgr, state, data);
  }
  if (const TRemapFunctor functor = FindRemapParametersFunctor(NCreaturePasDefs::EAnimationState(state))) {
    return functor(mgr, state, data);
  }
  return data;
}
