#include "MetroidPrime/Components/CCreatureIceDamageGOC.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CAnimationController.hpp"
#include "MetroidPrime/CAnimationControllerProxy.hpp"
#include "MetroidPrime/CAnimationMovementHandler.hpp"
#include "MetroidPrime/CDamageDescriptor.hpp"
#include "MetroidPrime/CDamageResult.hpp"
#include "MetroidPrime/CDamageVulnerability.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureHealthGOC.hpp"
#include "MetroidPrime/Components/CCreatureMovementGOC.hpp"
#include "MetroidPrime/Components/CCreatureRulesGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CTakeDamageGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NCreature.hpp"
#include "MetroidPrime/NCreatureEffects.hpp"
#include "MetroidPrime/NDamageType.hpp"
#include "MetroidPrime/NDamageUtil.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureHealth.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureIceDamage.hpp"
#include "rstl/string.hpp"

static const NScriptMsg::EScriptEvent skFrozenSolid = {0xb1e908a6};
static const NScriptMsg::EScriptEvent skNoLongerFrozen = {0x19c737a4};
static const NScriptMsg::EScriptEvent skThawStarted = {0x3d4b08b5};
static const NScriptMsg::EScriptEvent skThawEnded = {0x7b2b20af};
static const NScriptMsg::EScriptEvent skShattered = {0x70902147};
static const NScriptMsg::EScriptEvent skHitGroundHard = {0x66158e8a};
static const float skSlowestPlaybackRate = 1.f / 64.f;

static inline const rstl::string& FrostEffectName(const int index) {
  static const rstl::string skNames[] = {rstl::string_l("Freezing1"), rstl::string_l("Freezing2"),
                                         rstl::string_l("Freezing3"), rstl::string_l("Freezing4"),
                                         rstl::string_l("Freezing5")};
  return skNames[index];
}

COMPONENT_CASTS_SOURCE(CCreatureIceDamageGOC, 0x86692789)

COMPONENT_TYPE_SOURCE(CCreatureIceDamageGOC, 0x86692789)

void CCreatureIceDamageGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  }
}

void CCreatureIceDamageGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive());
}

void CCreatureIceDamageGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CCreatureIceDamageGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

CCreatureIceDamageGOC::CCreatureIceDamageGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mThinkSlot(this, &CCreatureIceDamageGOC::Think)
, mLogic(IHitReactionLogic::BuildFromScriptData(
      InterfaceOf< SLdrIHitReactionLogic >(Properties< SLdrCreatureIceDamage >().x90_)))
, mAnimationControllerId(kInvalidUniqueId)
, mTakeDamageId(kInvalidUniqueId)
, mHealthId(kInvalidUniqueId)
, mMovementId(kInvalidUniqueId)
, mAttackerTransform(CTransform4f::skIdentity)
, mOldMovementFlags(0)
, mContactZone(NContactUtils::EContactZone(-1))
, mKnockbackDirection(0.f, 0.f, 0.f)
, mFrostCount(0)
, mFrostEffects(5, -2)
, mCold(0.f)
, mState(kIS_None)
, mFrozenTime(0.f)
, mFallSpeed(0.f)
, mPlaybackRate(1.f)
, mShouldFreeze(false)
, mShouldThaw(false) {}

void CCreatureIceDamageGOC::Think(CStateManager& mgr, const float dt) {
  UpdateIceState(mgr, dt);
}

CCreatureIceDamageGOC::~CCreatureIceDamageGOC() {}

void CCreatureIceDamageGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (CacheRequiredComponents()) {
    ConnectFunctors(mgr);
  } else {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
}

bool CCreatureIceDamageGOC::CacheRequiredComponents() {
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
  mTakeDamageId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_TakeDamage));
  mHealthId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureHealth));
  mMovementId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureMovement));
  return mAnimationControllerId != kInvalidUniqueId && mTakeDamageId != kInvalidUniqueId &&
         mHealthId != kInvalidUniqueId && mMovementId != kInvalidUniqueId;
}

void CCreatureIceDamageGOC::ConnectFunctors(CStateManager& mgr) {
  const CEntityGOC& entity = *EntityGOC();
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, entity, kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureIceDamageGOC::Reset});
  }
  const_cast< CCreatureHealthGOC* >(HealthGOC(mgr))->ConnectDamaged({this, &CCreatureIceDamageGOC::HandleDamaged});
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, entity, kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureIceDamageGOC::ConnectFSM},
                                  CFSMControllerGOC::EConnectFSMPriority(1));
  }
  if (CCreatureRulesGOC* const rules = FindComponent< CCreatureRulesGOC >(mgr, entity, kGOC_CreatureRules)) {
    rules->ConnectKnockbackReaction({this, &CCreatureIceDamageGOC::CacheKnockbackInfo});
    rules->ConnectCalculateIceDamageContactZone({this, &CCreatureIceDamageGOC::CalculateContactZone});
  }
}

NGeneration::EResetResult CCreatureIceDamageGOC::ResetForGeneration(CStateManager& mgr,
                                                                    const NGeneration::SGenerateOptions& options) {
  if (CacheRequiredComponents()) {
    Reset(mgr, NResetObject::SResetContext(0));
  } else {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
  return NGeneration::EResetResult(0);
}

void CCreatureIceDamageGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  mCold = 0.f;
  mState = kIS_None;
  mFrozenTime = 0.f;
  mShouldFreeze = false;
  mShouldThaw = false;
  mOldMovementFlags = 0;
  mContactZone = NContactUtils::EContactZone(-1);
  mAttackerTransform = CTransform4f::skIdentity;
  mKnockbackDirection = CVector3f(0.f, 0.f, 0.f);
  mDamageInfo.clear();
  mFallSpeed = 0.f;
  mPlaybackRate = 1.f;
  ResetFrost(mgr);
}

void CCreatureIceDamageGOC::UpdateIceState(CStateManager& mgr, const float dt) {
  switch (mState) {
  case kIS_None:
    if (mCold >= Properties< SLdrCreatureIceDamage >().mElementalShotInfo.x0_) {
      Freeze(mgr);
    } else if (!close_enough(mCold, 0.f)) {
      mState = kIS_Cooling;
    }
    break;
  case kIS_Cooling:
    if (mCold >= Properties< SLdrCreatureIceDamage >().mElementalShotInfo.x0_) {
      Freeze(mgr);
    } else if (close_enough(mCold, 0.f)) {
      Thaw(mgr);
    }
    break;
  case kIS_Frozen: {
    mFrozenTime += dt;
    if (mFrozenTime >= Properties< SLdrCreatureIceDamage >().x180_) {
      Thaw(mgr);
      break;
    }
    mPlaybackRate *= 0.25f;
    const CVector3f velocity = CreatureMovementGOC(mgr)->GetVelocityWR(mgr);
    if (close_enough(velocity.GetY(), 0.f) && !close_enough(mFallSpeed, 0.f)) {
      CDamageInfo damage(Properties< SLdrCreatureIceDamage >().mDamageInfo);
      NDamageType::TDamageAmount amount = damage.GetDamageAmount();
      NDamageType::ScaleDamageTypeAmount(amount, mFallSpeed);
      damage.SetDamageAmount(amount);
      if (mFallSpeed > Properties< SLdrCreatureIceDamage >().x188_) {
        damage.AddSourceFlags(8);
        QueueScriptMsgs(skHitGroundHard, mgr);
      }
      const_cast< CCreatureHealthGOC* >(HealthGOC(mgr))
          ->ApplyDamage(mgr, GetUniqueId(), damage, kInvalidUniqueId, rstl::optional_object< CDamageResult >());
    }
    mFallSpeed = -velocity.GetY();
    break;
  }
  case kIS_Thawing:
    mPlaybackRate = rstl::min_val(rstl::max_val(mPlaybackRate * 1.5f, skSlowestPlaybackRate), 1.f);
    if (mPlaybackRate == 1.f) {
      mState = kIS_None;
    }
    break;
  }
  if (mPlaybackRate > 0.f && mPlaybackRate < 1.f) {
    CAnimationControllerGOC* const animation = const_cast< CAnimationControllerGOC* >(AnimationControllerGOC(mgr));
    if (mPlaybackRate < skSlowestPlaybackRate) {
      animation->Character()->SetPauseAnimation(true);
      mPlaybackRate = 0.f;
    } else {
      animation->AnimationController().MultiplyPlaybackRateForTimeScaling(mPlaybackRate);
    }
  }
}

void CCreatureIceDamageGOC::Freeze(CStateManager& mgr) {
  CCreatureHealthGOC* const health = const_cast< CCreatureHealthGOC* >(HealthGOC(mgr));
  CCreatureMovementGOC* const movement = const_cast< CCreatureMovementGOC* >(CreatureMovementGOC(mgr));
  mShouldFreeze = health->IsDying() ? false : !health->IsDead();
  mState = kIS_Frozen;
  mFrozenTime = 0.f;
  mShouldThaw = false;
  health->DamageVulnerability().RecalculateData(Properties< SLdrCreatureIceDamage >().mDamageVulnerability,
                                                CDamageVulnerability::EInitialize(1));
  movement->Stop(mgr);
  if (!movement->IsGravityEnabled(mgr)) {
    movement->SetGravityEnabled(mgr, true);
  }
  movement->SetGravity(mgr, Properties< SLdrCreatureIceDamage >().x184_);
}

void CCreatureIceDamageGOC::Thaw(CStateManager& mgr) {
  mShouldFreeze = false;
  mShouldThaw = true;
  mFrozenTime = 0.f;
  mCold = 0.f;
  mState = kIS_Thawing;
  ResetFrost(mgr);
  const_cast< CCreatureHealthGOC* >(HealthGOC(mgr))->RestoreDefaultVulnerability();
  const_cast< CCreatureMovementGOC* >(CreatureMovementGOC(mgr))->ResetGravityAndMovementMode(mgr);
  mPlaybackRate = rstl::max_val(mPlaybackRate, skSlowestPlaybackRate);
  const_cast< CAnimationControllerGOC* >(AnimationControllerGOC(mgr))
      ->AnimationController()
      .GetChar()
      .SetPauseAnimation(false);
}

const CCreatureMovementGOC* CCreatureIceDamageGOC::GetCreatureMovementGOC(const CStateManager& mgr) const {
  return CCreatureMovementGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mMovementId));
}

const CCreatureHealthGOC* CCreatureIceDamageGOC::HealthGOC(CStateManager& mgr) {
  return CCreatureHealthGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mHealthId));
}

const CAnimationControllerGOC* CCreatureIceDamageGOC::AnimationControllerGOC(CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId));
}

const CCreatureMovementGOC* CCreatureIceDamageGOC::CreatureMovementGOC(CStateManager& mgr) {
  return CCreatureMovementGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mMovementId));
}

void CCreatureIceDamageGOC::ResetFrost(CStateManager& mgr) {
  while (mFrostCount > 0) {
    --mFrostCount;
    NCreature::StopEffect(mFrostEffects[mFrostCount], rstl::string_l(""),
                          *const_cast< CAnimationControllerGOC* >(AnimationControllerGOC(mgr))->Character());
  }
  mFrostCount = 0;
}

void CCreatureIceDamageGOC::HandleDamaged(CStateManager& mgr, const rstl::array< float, 5 >& damage, const float health,
                                          const TUniqueId attacker, const CDamageInfo& info, const TUniqueId hit) {
  const int type = Properties< SLdrCreatureIceDamage >().mElementalShotInfo.mDamageType;
  if (!close_enough(damage[type], 0.f)) {
    mCold += damage[type];
    mPlaybackRate *= 0.5f;
    IncreaseFrost(mgr);
  } else if (!close_enough(damage[1], 0.f) || !close_enough(damage[3], 0.f)) {
    mCold = 0.f;
    if (mState == kIS_Cooling || mState == kIS_Frozen) {
      Thaw(mgr);
    }
  }
  if (mState != kIS_Frozen) {
    return;
  }
  const float total = NDamageUtil::GetTotalDamage(damage);
  if (!close_enough(health, 0.f) && !(total >= Properties< SLdrCreatureIceDamage >().x18c_) &&
      !HealthGOC(mgr)->IsDead()) {
    return;
  }
  QueueScriptMsgs(skShattered, mgr);
  const_cast< CCreatureHealthGOC* >(HealthGOC(mgr))->InstantKill(mgr);
}

void CCreatureIceDamageGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("Ice_ShouldFreeze"), {this, &CCreatureIceDamageGOC::ShouldFreeze}},
      {FSM_NAME("Ice_ShouldThaw"), {this, &CCreatureIceDamageGOC::ShouldThaw}},
      {FSM_NAME("Ice_IsFrozen"), {this, &CCreatureIceDamageGOC::IsFrozen}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMStateConnection states[] = {
      {FSM_NAME("Ice_Frozen"), {this, &CCreatureIceDamageGOC::Frozen}},
      {FSM_NAME("Ice_Thawing"), {this, &CCreatureIceDamageGOC::Thawing}},
  };
  machine.ConnectStates(states, sizeof(states) / sizeof(states[0]));
  const SFSMSubFlowConnection subFlows[] = {
      {FSM_NAME("IceReaction"), {this, &CCreatureIceDamageGOC::IceReaction}},
  };
  machine.ConnectSubFlows(subFlows, sizeof(subFlows) / sizeof(subFlows[0]));
}

void CCreatureIceDamageGOC::CacheKnockbackInfo(const CStateManager& mgr, const CVector3f& direction, const TUniqueId id,
                                               const NContactUtils::EContactZone zone, const CDamageInfo& damage) {
  mKnockbackDirection = direction;
  mContactZone = zone;
  mDamageInfo = damage;
  const CGameObjectComponent* const attacker = mgr.GetObjectManager().GetComponentByIdEvenIfInLimbo(id);
  mAttackerTransform = attacker != nullptr && attacker->EntityGOC() != nullptr
                           ? attacker->EntityGOC()->Placement().mTransform
                           : CTransform4f::skIdentity;
}

const NContactUtils::EContactZone CCreatureIceDamageGOC::CalculateContactZone(const CStateManager& mgr,
                                                                              const TUniqueId id,
                                                                              const NContactUtils::EContactZone zone,
                                                                              const CDamageDescriptor& damage) const {
  if (const IHitReactionLogic* const logic = mLogic.get()) {
    return logic->CalculateContactZone(*GetAnimationControllerGOC(mgr)->GetProxy(), *GetCreatureMovementGOC(mgr), mgr,
                                       id, zone, damage);
  }
  return NContactUtils::kCZ_Unknown3;
}

void CCreatureIceDamageGOC::IncreaseFrost(CStateManager& mgr) {
  if (NCreature::StartEffect(mFrostEffects[mFrostCount], FrostEffectName(mFrostCount),
                             *const_cast< CAnimationControllerGOC* >(AnimationControllerGOC(mgr))->Character(), false,
                             nullptr)) {
    mFrostCount = rstl::min_val(mFrostCount + 1, 4);
  }
}

const CCreatureHealthGOC* CCreatureIceDamageGOC::GetHealthGOC(const CStateManager& mgr) const {
  return CCreatureHealthGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mHealthId));
}

bool CCreatureIceDamageGOC::ShouldFreeze(CStateManager& mgr, const CFSMProperties& properties) const {
  return mShouldFreeze;
}

bool CCreatureIceDamageGOC::ShouldThaw(CStateManager& mgr, const CFSMProperties& properties) const {
  return mShouldThaw;
}

bool CCreatureIceDamageGOC::IsFrozen(CStateManager& mgr, const CFSMProperties& properties) const {
  return mState == 2;
}

void CCreatureIceDamageGOC::Frozen(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties,
                                   const float dt) {
  CAnimationControllerGOC* const animation = const_cast< CAnimationControllerGOC* >(AnimationControllerGOC(mgr));
  CAnimationController& controller = animation->AnimationController();
  switch (msg) {
  case kFSM_Activate:
    mShouldFreeze = false;
    mOldMovementFlags = animation->MovementHandler().GetFlags().GetBits();
    if (mLogic.get() != nullptr) {
      if (mLogic->ShouldUseProceduralKnockback()) {
        animation->MovementHandler().SetFlags(CAnimationMovementHandler::TMovementFlags(1));
      }
      if (mLogic.get() != nullptr && mLogic->ShouldSnapBasedOnContactZone(mContactZone) &&
          !(mAttackerTransform == CTransform4f::skIdentity)) {
        const CTransform4f& xf = EntityGOC()->Placement().mTransform;
        const CVector3f position = xf.GetTranslation();
        const CVector3f snap = NContactUtils::CalculateSnapVector(mContactZone, mKnockbackDirection, mDamageInfo, xf,
                                                                  mAttackerTransform, *this);
        if (snap != CVector3f(0.f, 0.f, 0.f)) {
          const_cast< CCreatureMovementGOC* >(CreatureMovementGOC(mgr))
              ->Teleport(mgr, CTransform4f::LookAt(position, snap + position, CVector3f::skUpVector, 1.9073486e-06f),
                         CPhysicsObject::ERetainPrevious(1));
        }
        mAttackerTransform = CTransform4f::skIdentity;
      }
    }
    QueueScriptMsgs(skFrozenSolid, mgr);
    break;
  case kFSM_Update:
    break;
  case kFSM_Deactivate:
    if (mOldMovementFlags != animation->MovementHandler().GetFlags().GetBits()) {
      animation->MovementHandler().SetFlags(CAnimationMovementHandler::TMovementFlags(mOldMovementFlags));
    }
    QueueScriptMsgs(skNoLongerFrozen, mgr);
    break;
  }
  controller.LoopingAnimation(mgr, msg, properties, dt);
}

void CCreatureIceDamageGOC::Thawing(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties,
                                    const float dt) {
  if (msg == kFSM_Activate) {
    mShouldThaw = false;
    QueueScriptMsgs(skThawStarted, mgr);
  } else if (msg == kFSM_Deactivate) {
    mState = kIS_None;
    QueueScriptMsgs(skThawEnded, mgr);
  }
  const_cast< CAnimationControllerGOC* >(AnimationControllerGOC(mgr))
      ->AnimationController()
      .OneShotAnimation(mgr, msg, properties, dt);
}

void CCreatureIceDamageGOC::IceReaction(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties,
                                        const float dt) {
  if (msg == kFSM_Deactivate) {
    if (mState == kIS_Frozen) {
      Thaw(mgr);
    }
    mShouldFreeze = false;
    mShouldThaw = false;
    mFrozenTime = 0.f;
    mCold = 0.f;
    mState = kIS_None;
    mPlaybackRate = 1.f;
  }
}

const CAnimationControllerGOC* CCreatureIceDamageGOC::GetAnimationControllerGOC(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId));
}

const CTakeDamageGOC* CCreatureIceDamageGOC::GetTakeDamageGOC(const CStateManager& mgr) const {
  return CTakeDamageGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTakeDamageId));
}

const CTakeDamageGOC* CCreatureIceDamageGOC::TakeDamageGOC(CStateManager& mgr) const {
  return CTakeDamageGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTakeDamageId));
}

COMPONENT_CONSTRUCT(CCreatureIceDamageGOC)
COMPONENT_SIZE(CCreatureIceDamageGOC)
