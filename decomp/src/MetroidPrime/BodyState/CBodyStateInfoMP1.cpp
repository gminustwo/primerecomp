#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CPASAnimState.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/BodyState/CABSAimMP1.hpp"
#include "MetroidPrime/BodyState/CABSFlinchMP1.hpp"
#include "MetroidPrime/BodyState/CABSIdleMP1.hpp"
#include "MetroidPrime/BodyState/CABSReactionMP1.hpp"
#include "MetroidPrime/BodyState/CAdditiveBodyStateMP1.hpp"
#include "MetroidPrime/BodyState/CBSAttackMP1.hpp"
#include "MetroidPrime/BodyState/CBSCoverMP1.hpp"
#include "MetroidPrime/BodyState/CBSDieMP1.hpp"
#include "MetroidPrime/BodyState/CBSFallMP1.hpp"
#include "MetroidPrime/BodyState/CBSGenerateMP1.hpp"
#include "MetroidPrime/BodyState/CBSGetupMP1.hpp"
#include "MetroidPrime/BodyState/CBSGroundHitMP1.hpp"
#include "MetroidPrime/BodyState/CBSHurledMP1.hpp"
#include "MetroidPrime/BodyState/CBSJumpMP1.hpp"
#include "MetroidPrime/BodyState/CBSKnockBackMP1.hpp"
#include "MetroidPrime/BodyState/CBSLieOnGroundMP1.hpp"
#include "MetroidPrime/BodyState/CBSLocomotionMP1.hpp"
#include "MetroidPrime/BodyState/CBSLoopAttackMP1.hpp"
#include "MetroidPrime/BodyState/CBSLoopReactionMP1.hpp"
#include "MetroidPrime/BodyState/CBSProjectileAttackMP1.hpp"
#include "MetroidPrime/BodyState/CBSScriptedMP1.hpp"
#include "MetroidPrime/BodyState/CBSSlideMP1.hpp"
#include "MetroidPrime/BodyState/CBSStepMP1.hpp"
#include "MetroidPrime/BodyState/CBSTauntMP1.hpp"
#include "MetroidPrime/BodyState/CBSTurnMP1.hpp"
#include "MetroidPrime/BodyState/CBSWallHangMP1.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/pair.hpp"

CBodyStateInfoMP1::CBodyStateInfoMP1(CActorMP1& actor, EBodyType type)
: mState(pas::kAS_Invalid)
, mBodyController(nullptr)
, mAdditiveState(pas::kAS_AdditiveIdle)
, mMaximumPitch(0.f)
, mLocoAnimChangeAtEndOfAnimOnly(false) {
  const CPASDatabase& database = *static_cast< const CPASDatabase* >(
      actor.GetAnimationData()->GetRequiredActiveParamDataBase());
  for (int i = 0; uint(i) < uint(database.GetNumAnimStates()); ++i) {
    const uint id = database.GetAnimStateByIndex(i).GetStateId();
    CBodyStateMP1* state;
    switch (type) {
    case kBT_BiPedal:
      state = SetupBiPedalBodyStates(id, actor);
      break;
    case kBT_Flyer:
      state = SetupFlyerBodyStates(id, actor);
      break;
    case kBT_Pitchable:
      state = SetupPitchableFlyerBodyStates(id, actor);
      break;
    case kBT_Floater:
      state = SetupFloaterBodyStates(id, actor);
      break;
    case kBT_WallWalker:
      state = SetupWallWalkerBodyStates(id, actor);
      break;
    case kBT_AiMovedFlyer:
      state = SetupAiMovedFlyerBodyStates(id, actor);
      break;
    case kBT_Restricted:
    default:
      state = SetupRestrictedBodyStates(id, actor);
      break;
    }
    if (state) {
      mStates.insert(rstl::pair< uint, CBodyStateMP1* >(id, state));
    }
  }

  typedef rstl::pair< pas::EAnimationState, rstl::auto_ptr< CAdditiveBodyStateMP1 > > TAdditive;
  mAdditiveStates.reserve(4);
  mAdditiveStates.push_back(
      TAdditive(pas::kAS_AdditiveIdle, rstl::auto_ptr< CAdditiveBodyStateMP1 >(NEW CABSIdleMP1())));
  mAdditiveStates.push_back(
      TAdditive(pas::kAS_AdditiveAim, rstl::auto_ptr< CAdditiveBodyStateMP1 >(NEW CABSAimMP1())));
  mAdditiveStates.push_back(TAdditive(
      pas::kAS_AdditiveFlinch, rstl::auto_ptr< CAdditiveBodyStateMP1 >(NEW CABSFlinchMP1())));
  mAdditiveStates.push_back(TAdditive(
      pas::kAS_AdditiveReaction, rstl::auto_ptr< CAdditiveBodyStateMP1 >(NEW CABSReactionMP1())));
}

CBodyStateInfoMP1::~CBodyStateInfoMP1() {
  for (auto it = mStates.begin(); it != mStates.end(); ++it) {
    delete it->second;
  }
}

[[gnu::weak]] CBodyStateMP1* CBodyStateInfoMP1::SetupBiPedalBodyStates(uint state,
                                                                       CActorMP1& actor) const {
  switch (int(state)) {
  case pas::kAS_Fall:
    return NEW CBSFallMP1();
  case pas::kAS_Getup:
    return NEW CBSGetupMP1();
  case pas::kAS_LieOnGround:
    return NEW CBSLieOnGroundMP1(actor);
  case pas::kAS_Step:
    return NEW CBSStepMP1();
  case pas::kAS_Death:
    return NEW CBSDieMP1();
  case pas::kAS_Locomotion:
    return NEW CBSBiPedLocomotionMP1(actor);
  case pas::kAS_KnockBack:
    return NEW CBSKnockBackMP1();
  case pas::kAS_MeleeAttack:
    return NEW CBSAttackMP1();
  case pas::kAS_Turn:
    return NEW CBSTurnMP1();
  case pas::kAS_LoopAttack:
    return NEW CBSLoopAttackMP1();
  case pas::kAS_LoopReaction:
    return NEW CBSLoopReactionMP1();
  case pas::kAS_GroundHit:
    return NEW CBSGroundHitMP1();
  case pas::kAS_Generate:
    return NEW CBSGenerateMP1();
  case pas::kAS_Jump:
    return NEW CBSJumpMP1();
  case pas::kAS_Hurled:
    return NEW CBSHurledMP1();
  case pas::kAS_Slide:
    return NEW CBSSlideMP1();
  case pas::kAS_Taunt:
    return NEW CBSTauntMP1();
  case pas::kAS_Scripted:
    return NEW CBSScriptedMP1();
  case pas::kAS_ProjectileAttack:
    return NEW CBSProjectileAttackMP1();
  case pas::kAS_Cover:
    return NEW CBSCoverMP1();
  case pas::kAS_WallHang:
    return NEW CBSWallHangMP1();
  default:
    return nullptr;
  }
}

[[gnu::weak]] CBodyStateMP1* CBodyStateInfoMP1::SetupRestrictedBodyStates(uint state,
                                                                          CActorMP1& actor) const {
  switch (int(state)) {
  case pas::kAS_Fall:
    return NEW CBSFallMP1();
  case pas::kAS_Getup:
    return NEW CBSGetupMP1();
  case pas::kAS_LieOnGround:
    return NEW CBSLieOnGroundMP1(actor);
  case pas::kAS_Step:
    return NEW CBSStepMP1();
  case pas::kAS_Death:
    return NEW CBSDieMP1();
  case pas::kAS_Locomotion:
    return NEW CBSRestrictedLocomotionMP1(actor);
  case pas::kAS_KnockBack:
    return NEW CBSKnockBackMP1();
  case pas::kAS_MeleeAttack:
    return NEW CBSAttackMP1();
  case pas::kAS_Turn:
    return NEW CBSTurnMP1();
  case pas::kAS_LoopAttack:
    return NEW CBSLoopAttackMP1();
  case pas::kAS_LoopReaction:
    return NEW CBSLoopReactionMP1();
  case pas::kAS_GroundHit:
    return NEW CBSGroundHitMP1();
  case pas::kAS_Generate:
    return NEW CBSGenerateMP1();
  case pas::kAS_Jump:
    return NEW CBSJumpMP1();
  case pas::kAS_Hurled:
    return NEW CBSHurledMP1();
  case pas::kAS_Slide:
    return NEW CBSSlideMP1();
  case pas::kAS_Taunt:
    return NEW CBSTauntMP1();
  case pas::kAS_Scripted:
    return NEW CBSScriptedMP1();
  case pas::kAS_ProjectileAttack:
    return NEW CBSProjectileAttackMP1();
  case pas::kAS_Cover:
    return NEW CBSCoverMP1();
  default:
    return nullptr;
  }
}

[[gnu::weak]] CBodyStateMP1* CBodyStateInfoMP1::SetupFlyerBodyStates(uint state,
                                                                     CActorMP1& actor) const {
  switch (int(state)) {
  case pas::kAS_Fall:
    return NEW CBSFallMP1();
  case pas::kAS_Getup:
    return NEW CBSGetupMP1();
  case pas::kAS_LieOnGround:
    return NEW CBSLieOnGroundMP1(actor);
  case pas::kAS_Step:
    return NEW CBSStepMP1();
  case pas::kAS_Death:
    return NEW CBSDieMP1();
  case pas::kAS_Locomotion:
    return NEW CBSFlyerLocomotionMP1(actor, false);
  case pas::kAS_KnockBack:
    return NEW CBSKnockBackMP1();
  case pas::kAS_MeleeAttack:
    return NEW CBSAttackMP1();
  case pas::kAS_Turn:
    return NEW CBSFlyerTurnMP1();
  case pas::kAS_LoopAttack:
    return NEW CBSLoopAttackMP1();
  case pas::kAS_LoopReaction:
    return NEW CBSLoopReactionMP1();
  case pas::kAS_GroundHit:
    return NEW CBSGroundHitMP1();
  case pas::kAS_Generate:
    return NEW CBSGenerateMP1();
  case pas::kAS_Jump:
    return NEW CBSJumpMP1();
  case pas::kAS_Hurled:
    return NEW CBSHurledMP1();
  case pas::kAS_Slide:
    return NEW CBSSlideMP1();
  case pas::kAS_Taunt:
    return NEW CBSTauntMP1();
  case pas::kAS_Scripted:
    return NEW CBSScriptedMP1();
  case pas::kAS_ProjectileAttack:
    return NEW CBSProjectileAttackMP1();
  default:
    return nullptr;
  }
}

[[gnu::weak]] CBodyStateMP1*
CBodyStateInfoMP1::SetupPitchableFlyerBodyStates(uint state, CActorMP1& actor) const {
  switch (int(state)) {
  case pas::kAS_Fall:
    return NEW CBSFallMP1();
  case pas::kAS_Getup:
    return NEW CBSGetupMP1();
  case pas::kAS_LieOnGround:
    return NEW CBSLieOnGroundMP1(actor);
  case pas::kAS_Step:
    return NEW CBSStepMP1();
  case pas::kAS_Death:
    return NEW CBSDieMP1();
  case pas::kAS_Locomotion:
    return NEW CBSFlyerLocomotionMP1(actor, true);
  case pas::kAS_KnockBack:
    return NEW CBSKnockBackMP1();
  case pas::kAS_MeleeAttack:
    return NEW CBSAttackMP1();
  case pas::kAS_Turn:
    return NEW CBSFlyerTurnMP1();
  case pas::kAS_LoopAttack:
    return NEW CBSLoopAttackMP1();
  case pas::kAS_LoopReaction:
    return NEW CBSLoopReactionMP1();
  case pas::kAS_GroundHit:
    return NEW CBSGroundHitMP1();
  case pas::kAS_Generate:
    return NEW CBSGenerateMP1();
  case pas::kAS_Jump:
    return NEW CBSJumpMP1();
  case pas::kAS_Hurled:
    return NEW CBSHurledMP1();
  case pas::kAS_Slide:
    return NEW CBSSlideMP1();
  case pas::kAS_Taunt:
    return NEW CBSTauntMP1();
  case pas::kAS_Scripted:
    return NEW CBSScriptedMP1();
  case pas::kAS_ProjectileAttack:
    return NEW CBSProjectileAttackMP1();
  default:
    return nullptr;
  }
}

[[gnu::weak]] CBodyStateMP1* CBodyStateInfoMP1::SetupWallWalkerBodyStates(uint state,
                                                                          CActorMP1& actor) const {
  switch (int(state)) {
  case pas::kAS_Fall:
    return NEW CBSFallMP1();
  case pas::kAS_Getup:
    return NEW CBSGetupMP1();
  case pas::kAS_LieOnGround:
    return NEW CBSLieOnGroundMP1(actor);
  case pas::kAS_Step:
    return NEW CBSStepMP1();
  case pas::kAS_Death:
    return NEW CBSDieMP1();
  case pas::kAS_Locomotion:
    return NEW CBSWallWalkerLocomotionMP1(actor);
  case pas::kAS_KnockBack:
    return NEW CBSKnockBackMP1();
  case pas::kAS_MeleeAttack:
    return NEW CBSAttackMP1();
  case pas::kAS_Turn:
    return NEW CBSFlyerTurnMP1();
  case pas::kAS_LoopAttack:
    return NEW CBSLoopAttackMP1();
  case pas::kAS_LoopReaction:
    return NEW CBSLoopReactionMP1();
  case pas::kAS_GroundHit:
    return NEW CBSGroundHitMP1();
  case pas::kAS_Generate:
    return NEW CBSGenerateMP1();
  case pas::kAS_Jump:
    return NEW CBSJumpMP1();
  case pas::kAS_Hurled:
    return NEW CBSHurledMP1();
  case pas::kAS_Slide:
    return NEW CBSSlideMP1();
  case pas::kAS_Taunt:
    return NEW CBSTauntMP1();
  case pas::kAS_Scripted:
    return NEW CBSScriptedMP1();
  case pas::kAS_ProjectileAttack:
    return NEW CBSProjectileAttackMP1();
  default:
    return nullptr;
  }
}

[[gnu::weak]] CBodyStateMP1*
CBodyStateInfoMP1::SetupAiMovedFlyerBodyStates(uint state, CActorMP1& actor) const {
  switch (int(state)) {
  case pas::kAS_Fall:
    return NEW CBSFallMP1();
  case pas::kAS_Getup:
    return NEW CBSGetupMP1();
  case pas::kAS_LieOnGround:
    return NEW CBSLieOnGroundMP1(actor);
  case pas::kAS_Step:
    return NEW CBSStepMP1();
  case pas::kAS_Death:
    return NEW CBSDieMP1();
  case pas::kAS_Locomotion:
    return NEW CBSAiMovedFlyerLocomotionMP1(actor);
  case pas::kAS_KnockBack:
    return NEW CBSKnockBackMP1();
  case pas::kAS_MeleeAttack:
    return NEW CBSAttackMP1();
  case pas::kAS_Turn:
    return NEW CBSTurnMP1();
  case pas::kAS_LoopAttack:
    return NEW CBSLoopAttackMP1();
  case pas::kAS_LoopReaction:
    return NEW CBSLoopReactionMP1();
  case pas::kAS_GroundHit:
    return NEW CBSGroundHitMP1();
  case pas::kAS_Generate:
    return NEW CBSGenerateMP1();
  case pas::kAS_Jump:
    return NEW CBSJumpMP1();
  case pas::kAS_Hurled:
    return NEW CBSHurledMP1();
  case pas::kAS_Slide:
    return NEW CBSSlideMP1();
  case pas::kAS_Taunt:
    return NEW CBSTauntMP1();
  case pas::kAS_Scripted:
    return NEW CBSScriptedMP1();
  case pas::kAS_ProjectileAttack:
    return NEW CBSProjectileAttackMP1();
  default:
    return nullptr;
  }
}

[[gnu::weak]] CBodyStateMP1* CBodyStateInfoMP1::SetupFloaterBodyStates(uint state,
                                                                       CActorMP1& actor) const {
  switch (int(state)) {
  case pas::kAS_Fall:
    return NEW CBSFallMP1();
  case pas::kAS_Getup:
    return NEW CBSGetupMP1();
  case pas::kAS_LieOnGround:
    return NEW CBSLieOnGroundMP1(actor);
  case pas::kAS_Step:
    return NEW CBSStepMP1();
  case pas::kAS_Death:
    return NEW CBSDieMP1();
  case pas::kAS_Locomotion:
    return NEW CBSFloaterLocomotionMP1(actor);
  case pas::kAS_KnockBack:
    return NEW CBSKnockBackMP1();
  case pas::kAS_MeleeAttack:
    return NEW CBSAttackMP1();
  case pas::kAS_Turn:
    return NEW CBSTurnMP1();
  case pas::kAS_LoopAttack:
    return NEW CBSLoopAttackMP1();
  case pas::kAS_LoopReaction:
    return NEW CBSLoopReactionMP1();
  case pas::kAS_GroundHit:
    return NEW CBSGroundHitMP1();
  case pas::kAS_Generate:
    return NEW CBSGenerateMP1();
  case pas::kAS_Jump:
    return NEW CBSJumpMP1();
  case pas::kAS_Hurled:
    return NEW CBSHurledMP1();
  case pas::kAS_Slide:
    return NEW CBSSlideMP1();
  case pas::kAS_Taunt:
    return NEW CBSTauntMP1();
  case pas::kAS_Scripted:
    return NEW CBSScriptedMP1();
  case pas::kAS_ProjectileAttack:
    return NEW CBSProjectileAttackMP1();
  default:
    return nullptr;
  }
}

void CBodyStateInfoMP1::SetState(pas::EAnimationState state) {
  if (mStates.find(state) != mStates.end()) {
    mState = state;
  }
}

const CBodyStateMP1* CBodyStateInfoMP1::GetCurrentState() const {
  return mStates.find(mState)->second;
}

CBodyStateMP1* CBodyStateInfoMP1::GetCurrentState() { return mStates.find(mState)->second; }

bool CBodyStateInfoMP1::ApplyHeadTracking() const {
  if (mState == pas::kAS_Invalid) {
    return false;
  }
  return GetCurrentState()->ApplyHeadTracking();
}

void CBodyStateInfoMP1::SetAdditiveState(pas::EAnimationState state) {
  for (int i = 0; i < mAdditiveStates.size(); ++i) {
    if (mAdditiveStates[i].first == state) {
      mAdditiveState = state;
      return;
    }
  }
}

const CAdditiveBodyStateMP1* CBodyStateInfoMP1::GetCurrentAdditiveState() const {
  for (int i = 0; i < mAdditiveStates.size(); ++i) {
    if (mAdditiveStates[i].first == mAdditiveState) {
      return mAdditiveStates[i].second.get();
    }
  }
  return nullptr;
}

CAdditiveBodyStateMP1* CBodyStateInfoMP1::CurrentAdditiveState() {
  for (int i = 0; i < mAdditiveStates.size(); ++i) {
    if (mAdditiveStates[i].first == mAdditiveState) {
      return mAdditiveStates[i].second.get();
    }
  }
  return nullptr;
}

float CBodyStateInfoMP1::GetMaxSpeed() const {
  float speed = GetLocomotionSpeed(pas::kLA_Run);
  if (__builtin_fabsf(speed) < 0.00001f) {
    for (int i = 0; i < 8; ++i) {
      const float other = GetLocomotionSpeed(pas::ELocomotionAnim(i));
      speed = other > speed ? other : speed;
    }
  }
  return speed;
}

float CBodyStateInfoMP1::GetLocomotionSpeed(pas::ELocomotionAnim anim) const {
  auto it = mStates.find(pas::kAS_Locomotion);
  if (it != mStates.end()) {
    const CBSLocomotionMP1* state = static_cast< const CBSLocomotionMP1* >(it->second);
    if (state != nullptr && mBodyController != nullptr) {
      return state->GetLocomotionSpeed(mBodyController->GetLocomotionType(), anim);
    }
  }
  return 0.f;
}
