#include "MetroidPrime/Components/CCreatureHealthGOC.hpp"

#include "Kyoto/Animation/CAnimNotify.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CAnimationController.hpp"
#include "MetroidPrime/CAnimationUserEventRouter.hpp"
#include "MetroidPrime/CContactResult.hpp"
#include "MetroidPrime/CDamageDescriptor.hpp"
#include "MetroidPrime/CDamageInfo.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Cameras/NCameraData.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCharacterPrimitivesGOC.hpp"
#include "MetroidPrime/Components/CCollisionLogicGOC.hpp"
#include "MetroidPrime/Components/CCreatureEvadeBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureMovementGOC.hpp"
#include "MetroidPrime/Components/CCreatureRulesGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CGibManagerGOC.hpp"
#include "MetroidPrime/Components/CProjectileGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CRespawnGOC.hpp"
#include "MetroidPrime/Components/CRuleSetManagerGOC.hpp"
#include "MetroidPrime/Components/CTakeDamageGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/Components/IDamageResponderGOC.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithIntegerData.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/NCreature.hpp"
#include "MetroidPrime/NCreatureEffects.hpp"
#include "MetroidPrime/NCreatureUtils.hpp"
#include "MetroidPrime/NDamageType.hpp"
#include "MetroidPrime/NDamageUtil.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealEventCriteria.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethod.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/reserve_by_doubling.hpp"
#include "rstl/reserve_more.hpp"

const NScriptMsg::EScriptLink CCreatureHealthGOC::skSL_HealthPhases = {0xeab739a0};

static const NScriptMsg::EScriptEvent skSE_Dying = {0x98974086};
static const NScriptMsg::EScriptEvent skSE_GenerateDeathEffects = {0x917af9dc};
static const NScriptMsg::EScriptEvent skSE_KilledByPlayer = {0xa262c5a8};
static const NScriptMsg::EScriptEvent skSE_DamagedByAttackType = {0x6296e682};
static const NScriptMsg::EScriptEvent skSE_HealthBelow = {0x6a74b2a};
static const NScriptMsg::EScriptEvent skSE_Damaged = {0x7a42259d};
static const NScriptMsg::EScriptEvent skSE_DamagedByContact = {0xca12b731};
static const NScriptMsg::EScriptEvent skSE_NotDamagedByContact = {0xf92e1a1f};
static const NScriptMsg::EScriptEvent skSE_NotDamagedByPlayerContact = {0xc31ed3d7};
static const NScriptMsg::EScriptEvent skSE_Revived = {0x30fe5592};
static const NScriptMsg::EScriptLink skSL_DamageResponders = {0xc912fcaf};
static const EComponentInterfaceType skDamageResponderInterface = EComponentInterfaceType(0x7328c8eb);
static const ETypedefInterfaceType skDataEnumCriteria = ETypedefInterfaceType(0xa62a133d);
static const ETypedefInterfaceType skRealCriteria = ETypedefInterfaceType(0x72268f18);
static const CColor4f skNoFlash(0.f, 0.f, 0.f, 1.f);
// By damage type.
static const rstl::string skDamageTypeEffects[] = {
    rstl::string(rstl::string_l("PhysicalDamage")), rstl::string(rstl::string_l("FireDamage")),
    rstl::string(rstl::string_l("IceDamage")), rstl::string(rstl::string_l("LightningDamage")),
    rstl::string(rstl::string_l("LavaDamage"))};

template < typename T, typename... Args >
static inline void CallAll(const rstl::vector< T >& callbacks, Args&&... args) {
  for (typename rstl::vector< T >::const_iterator callback = callbacks.begin(); callback != callbacks.end();
       ++callback) {
    (*callback)(args...);
  }
}

static inline CEntityGOC* EntityOf(CGameObjectComponent* component) {
  return component != nullptr ? component->EntityGOC() : nullptr;
}

// What sent a projectile, for one; otherwise the object itself.
static inline const CEntityGOC* SenderOf(const CStateManager& mgr, const CEntityGOC* entity) {
  if (const CProjectileGOC* const projectile = FindComponent< CProjectileGOC >(mgr, *entity, kGOC_Projectile)) {
    return EntityOf(
        const_cast< CGameObjectComponent* >(mgr.GetObjectManager().GetComponentById(projectile->GetOriginatorId())));
  }
  return entity;
}

inline bool CCreatureHealthGOC::IsAlive() const {
  return !mDead && !close_enough(mHealth, 0.f);
}

inline void CCreatureHealthGOC::UseVulnerability(const uint index) {
  const SLdrCreatureHealth& data = Properties< SLdrCreatureHealth >();
  if (index < uint(data.x80_.size())) {
    mDamageVulnerability.RecalculateData(data.x80_[index].mDamageVulnerability, CDamageVulnerability::kI_Reset);
  }
}

inline void CCreatureHealthGOC::FindActionOnDeath(CStateManager& mgr) {
  if (const CRespawnGOC* const respawn = FindComponent< CRespawnGOC >(mgr, *EntityGOC(), kGOC_Respawn)) {
    mActionOnDeath = respawn->GetData().x48_ ? 0 : 1;
  }
}

CCreatureDamageHook::~CCreatureDamageHook() {}

void CCreatureDamageHook::ConnectIsHurtByFunctor(const TIsHurtByCallback& callback) {
  MakeRoomForOne(mIsHurtBy);
  mIsHurtBy.push_back(callback);
}

void CCreatureDamageHook::ApplyDamage(CStateManager& mgr, const NDamageUtil::SDamageParameters& parms,
                                      const CDamageInfo& info, CDamageResult& result) {
  if (IsHurtBy(mgr, info)) {
    rstl::growable_reserved_vector< CCharacterPrimitiveSet::SCharacterPrimitiveSetIds, 32 > ids;
    mCollisionLogic->ApplyDamage(mgr, parms, info, result, ids);
  }
}

void CCreatureDamageHook::Heal(CStateManager& mgr, const int amount) {
  if (!mHealth->IsDead() && 0 < amount && !close_enough(mHealth->GetHealth(), 0.f)) {
    mHealth->SetHealth(mgr, float(GetRemainingHP(mgr) + amount), false);
  }
}

void CCreatureDamageHook::DeflectDamage(CStateManager& mgr, const NDamageUtil::SDamageParameters& parms,
                                        const CDamageInfo& info) {
  if (!IsHurtBy(mgr, info)) {
    mHealth->DeflectDamage(mgr, info);
  }
}

bool CCreatureDamageHook::IsHurtBy(const CStateManager& mgr, const CDamageDescriptor& damage) const {
  bool hurt = mHealth->DamageVulnerability().IsHurtBy(damage);
  for (const TIsHurtByCallback& callback : mIsHurtBy) {
    hurt |= callback(damage);
  }
  return hurt;
}
bool CCreatureDamageHook::CanReflect(const CStateManager& mgr, const CDamageDescriptor& damage) const {
  return mHealth->DamageVulnerability().GetResponseForDamage(damage) == CDamageVulnerability::kR_Reflect;
}
int CCreatureDamageHook::GetRemainingHP(const CStateManager& mgr) const {
  return int(mHealth->GetHealth() + 0.5f);
}
int CCreatureDamageHook::GetMaxHP(const CStateManager& mgr) const {
  return mHealth->GetMaxHealth();
}
bool CCreatureDamageHook::IsAlive(const CStateManager& mgr) const {
  return !mHealth->IsDead() && !close_enough(mHealth->GetHealth(), 0.f);
}

COMPONENT_CASTS_SOURCE(CCreatureHealthGOC, 0x81519976)

COMPONENT_TYPE_SOURCE(CCreatureHealthGOC, 0x81519976)

const NScriptMsg::EScriptEvent CCreatureHealthGOC::skSE_Dead = {0x5cfa1595};

void CCreatureHealthGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive());
}

void CCreatureHealthGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CCreatureHealthGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

void CCreatureHealthGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0xdc447d40:
    OnAction_DieInstantly(mgr, msg);
    break;
  case 0x4e33461:
    OnAction_Die(mgr, msg);
    break;
  case 0x830ba2b:
    OnAction_RestoreDefaultVulnerability(mgr, msg);
    break;
  case 0xf797943:
    OnAction_DisableInvulnerability(mgr, msg);
    break;
  case 0x3471316a:
    OnAction_UseAlternateVulnerability(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0x749be953:
    OnAction_EnableInvulnerability(mgr, msg);
    break;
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

void CCreatureHealthGOC::OnAction_Die(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    CallAll(mDieScriptActionCallbacks, mgr);
  }
}

void CCreatureHealthGOC::OnAction_DieInstantly(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    CallAll(mDieInstantlyScriptActionCallbacks, mgr);
  }
}

void CCreatureHealthGOC::OnAction_UseAlternateVulnerability(CStateManager& mgr, const CScriptMsg& msg,
                                                            const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    for (const SLdrDamageVulnerabilityWithDataEnum& item : Properties< SLdrCreatureHealth >().x80_) {
      if (item.x0_ == payload.mValue) {
        mDamageVulnerability.RecalculateData(item.mDamageVulnerability, CDamageVulnerability::kI_Reset);
        return;
      }
    }
  }
}

void CCreatureHealthGOC::OnAction_RestoreDefaultVulnerability(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    RestoreDefaultVulnerability();
  }
}

void CCreatureHealthGOC::OnAction_EnableInvulnerability(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mInvulnerable = 1;
  }
}

void CCreatureHealthGOC::OnAction_DisableInvulnerability(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mInvulnerable = 0;
  }
}

CCreatureHealthGOC::CCreatureHealthGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mThinkSlot(this, &CCreatureHealthGOC::Think)
, mAnimationControllerId(kInvalidUniqueId)
, mTakeDamageId(kInvalidUniqueId)
, mMovementId(kInvalidUniqueId)
, mGibManagerId(kInvalidUniqueId)
, mCollisionLogicId(kInvalidUniqueId)
, mDamageVulnerability(Properties< SLdrCreatureHealth >().mDamageVulnerability)
, mHitEffects(THitEffectAllocator(mHitEffectMemory))
, mDamageTypeEffects()
, mDamageMultiplier(Properties< SLdrCreatureHealth >().xfc_)
, mFlashColor(Properties< SLdrCreatureHealth >().xa8_)
, mFlashTime(0.f)
, mHealth(float(Properties< SLdrCreatureHealth >().xf8_))
, mLastDamageFrame(0)
, mActionOnDeath(Properties< SLdrCreatureHealth >().mActionOnDeath)
, x1014_(-2)
, mDeathEffect(-2)
, mDeflectEffect(-2)
, x1020_(1)
, mDead(Properties< SLdrCreatureHealth >().xf8_ < 1)
, x1025_(false)
, mInKnockback(false)
, mFlashes(Properties< SLdrCreatureHealth >().x113_)
, mDeathEffectsEnabled(true)
, mNeedsPlayer(false)
, mOncePerFrame(false)
, mInvulnerable(Properties< SLdrCreatureHealth >().x111_)
, x102c_(false)
, x102d_(false)
, mInstantKill(false)
, mStartGibs(false)
, x1030_(false)
, x1031_(false)
, x1032_(false)
, mShielded(Properties< SLdrCreatureHealth >().x110_) {}

void CCreatureHealthGOC::Think(CStateManager& mgr, float dt) {
  UpdateModelColor(mgr);
}

CCreatureHealthGOC::~CCreatureHealthGOC() {}

void CCreatureHealthGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (!CacheRequiredComponentIds(mgr)) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  CacheOptionalComponentIds();
  // The game moves this one; the plain operator copies one of the same type.
  mDamageHook.operator= < CCreatureDamageHook >(rstl::strong_ptr< CCreatureDamageHook >(
      NEW CCreatureDamageHook(*this, const_cast< CCollisionLogicGOC* >(GetCollisionLogicGOC(mgr)))));
  const_cast< CTakeDamageGOC* >(GetTakeDamageGOC(mgr))->ConnectDamageHook(*mDamageHook);
  FindActionOnDeath(mgr);
  FindLinkedComponents(mgr.GetObjectManager(), skSL_DamageResponders, skDamageResponderInterface, mDamageResponders);
  InitializeHitEffectTables();
  mGibManagerId = mgr.GameData()->GetGibManagerId();
  ConnectCreatureFunctors(mgr);
  AddAnimationUserEventHandlers(mgr);
}

bool CCreatureHealthGOC::CacheRequiredComponentIds(CStateManager& mgr) {
  const CTakeDamageGOC* const damage = FindComponent< CTakeDamageGOC >(mgr, *EntityGOC(), kGOC_TakeDamage);
  if (damage == nullptr) {
    return false;
  }
  mTakeDamageId = damage->GetUniqueId();
  const CAnimationControllerGOC* const controller =
      FindComponent< CAnimationControllerGOC >(mgr, *EntityGOC(), kGOC_AnimationController);
  if (controller == nullptr) {
    return false;
  }
  mAnimationControllerId = controller->GetUniqueId();
  const CCollisionLogicGOC* const collision =
      FindComponent< CCollisionLogicGOC >(mgr, *EntityGOC(), kGOC_CollisionLogic);
  if (collision == nullptr) {
    return false;
  }
  mCollisionLogicId = collision->GetUniqueId();
  return true;
}

void CCreatureHealthGOC::CacheOptionalComponentIds() {
  mMovementId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureMovement));
}

void CCreatureHealthGOC::InitializeHitEffectTables() {
  for (int& effect : mDamageTypeEffects) {
    effect = -2;
  }
}

void CCreatureHealthGOC::ConnectCreatureFunctors(CStateManager& mgr) {
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, *EntityGOC(), kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureHealthGOC::ConnectFSM}, CFSMControllerGOC::EConnectFSMPriority(1));
  }
  if (CCreatureEvadeBehaviorGOC* const evadeBehavior =
          FindComponent< CCreatureEvadeBehaviorGOC >(mgr, *EntityGOC(), kGOC_CreatureEvadeBehavior)) {
    evadeBehavior->ConnectCanEvade({this, &CCreatureHealthGOC::CanEvade});
  }
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureHealthGOC::Reset});
  }
}

void CCreatureHealthGOC::AddAnimationUserEventHandlers(CStateManager& mgr) {
  CAnimationUserEventRouter& router =
      const_cast< CAnimationControllerGOC* >(GetAnimationControllerGOC(mgr))->UserEventRouter();
  router.AddHandler(0x4e2f, {this, &CCreatureHealthGOC::HandleDie});
  router.AddHandler(0x4e59, {this, &CCreatureHealthGOC::HandleUseAlternateDamageVulnerabilities});
  router.AddHandler(0x4e5a, {this, &CCreatureHealthGOC::HandleUseAlternateDamageVulnerabilities});
  router.AddHandler(0x4e5b, {this, &CCreatureHealthGOC::HandleUseAlternateDamageVulnerabilities});
  router.AddHandler(0x4e5c, {this, &CCreatureHealthGOC::HandleUseAlternateDamageVulnerabilities});
  router.AddHandler(0x4e5d, {this, &CCreatureHealthGOC::HandleUseAlternateDamageVulnerabilities});
  router.AddHandler(0x4e61, {this, &CCreatureHealthGOC::HandleStopUsingAlternateDamageVulnerabilities});
  router.AddHandler(0x4e7c, {this, &CCreatureHealthGOC::HandleShieldEvents});
  router.AddHandler(0x4e7d, {this, &CCreatureHealthGOC::HandleShieldEvents});
}

NGeneration::EResetResult CCreatureHealthGOC::ResetForGeneration(CStateManager& mgr,
                                                                 const NGeneration::SGenerateOptions& options) {
  if (!CacheRequiredComponentIds(mgr)) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return NGeneration::kRR_Ready;
  }
  CacheOptionalComponentIds();
  FindActionOnDeath(mgr);
  FindLinkedComponents(mgr.GetObjectManager(), skSL_DamageResponders, skDamageResponderInterface, mDamageResponders);
  InitializeHitEffectTables();
  Reset(mgr, NResetObject::SResetContext(0));
  return NGeneration::kRR_Ready;
}

void CCreatureHealthGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  const SLdrCreatureHealth& data = Properties< SLdrCreatureHealth >();
  mFlashTime = 0.f;
  mFlashColor = data.xa8_;
  mHealth = float(data.xf8_);
  mDead = close_enough(mHealth, 0.f);
  x1025_ = false;
  mInKnockback = false;
  mFlashes = data.x113_;
  mDeathEffectsEnabled = true;
  mNeedsPlayer = false;
  mOncePerFrame = false;
  mInvulnerable = false;
  x102c_ = false;
  x102d_ = false;
  mInstantKill = false;
  mStartGibs = false;
  x1020_ = 1;
  mDyingPosition.clear();
  x1030_ = false;
  x1031_ = false;
  x1032_ = false;
  mShielded = data.x110_;
  ResetModelColor(mgr);
  RestoreDefaultVulnerability();
}

void CCreatureHealthGOC::ConnectDamaged(const TDamagedCallback& callback) {
  rstl::reserve_more(mDamagedCallbacks, 1);
  mDamagedCallbacks.push_back(callback);
}

void CCreatureHealthGOC::ConnectNotDamagedByContact(const TNotDamagedByContactCallback& callback) {
  rstl::reserve_more(mNotDamagedByContactCallbacks, 1);
  mNotDamagedByContactCallbacks.push_back(callback);
}

void CCreatureHealthGOC::ConnectNotDamagedByPlayerContact(const TNotDamagedByPlayerContactCallback& callback) {
  rstl::reserve_more(mNotDamagedByPlayerContactCallbacks, 1);
  mNotDamagedByPlayerContactCallbacks.push_back(callback);
}

void CCreatureHealthGOC::ConnectDying(const TDyingCallback& callback) {
  rstl::reserve_more(mDyingCallbacks, 1);
  mDyingCallbacks.push_back(callback);
}

void CCreatureHealthGOC::ConnectDead(const TDeadCallback& callback) {
  rstl::reserve_more(mDeadCallbacks, 1);
  mDeadCallbacks.push_back(callback);
}

void CCreatureHealthGOC::ConnectDieScriptAction(const TDieScriptActionCallback& callback) {
  rstl::reserve_more(mDieScriptActionCallbacks, 1);
  mDieScriptActionCallbacks.push_back(callback);
}

void CCreatureHealthGOC::ConnectDieInstantlyScriptAction(const TDieInstantlyScriptActionCallback& callback) {
  rstl::reserve_more(mDieInstantlyScriptActionCallbacks, 1);
  mDieInstantlyScriptActionCallbacks.push_back(callback);
}

void CCreatureHealthGOC::ConnectGenerateDeathEffects(const TGenerateDeathEffectsCallback& callback) {
  rstl::reserve_more(mGenerateDeathEffectsCallbacks, 1);
  mGenerateDeathEffectsCallbacks.push_back(callback);
}

void CCreatureHealthGOC::ConnectKilledByPlayer(const TKilledByPlayerCallback& callback) {
  rstl::reserve_more(mKilledByPlayerCallbacks, 1);
  mKilledByPlayerCallbacks.push_back(callback);
}

void CCreatureHealthGOC::ConnectAdjustDamageResult(const TAdjustDamageResultCallback& callback,
                                                   EAdjustDamageResultPriority priority) {
  rstl::reserve_by_doubling(mAdjustDamageResultCallbacks, ulong(long(mAdjustDamageResultCallbacks.size()) + 1), 1);
  mAdjustDamageResultCallbacks.push_back(CSortedFunctor< TAdjustDamageResultCallback >(priority, callback));
  rstl::sort(mAdjustDamageResultCallbacks.begin(), mAdjustDamageResultCallbacks.end());
}

void CCreatureHealthGOC::ResetModelColor(CStateManager& mgr) {
  if (GetAnimationControllerGOC(mgr)->RenderMethod() != nullptr) {
    GetAnimationControllerGOC(mgr)->RenderMethod()->SetColorEffect(IRenderMethod::kCE_Effect2, skNoFlash);
  }
}

bool CCreatureHealthGOC::ApplyDamage(CStateManager& mgr, const TUniqueId attacker, const CDamageInfo& damage,
                                     const TUniqueId hit, const rstl::optional_object< CDamageResult >& result) {
  if ((mNeedsPlayer && mgr.GameData()->GetPlayer() == nullptr) ||
      (mOncePerFrame && mLastDamageFrame == mgr.GetFrameCount()) || x1025_) {
    return false;
  }
  if (int(damage.GetDamageSource()) == 6) {
    x1025_ = true;
  }
  mInstantKill = (damage.GetSourceFlags() & 1) != 0;
  const bool applied = !mDead;
  if (applied) {
    const float before = mHealth;
    const CDamageResult done = GetDamageResult(mgr, damage, result);
    const float old = mHealth;
    mHealth = CMath::FastMax(0.f, old - done.mDamage);
    mLastDamageFrame = mgr.GetFrameCount();
    if (mInstantKill) {
      mDead = true;
    }
    if (mFlashes && (0.f < done.mDamage || (mInvulnerable && 0.f < GetDamageAmount(mgr, damage)))) {
      const SLdrCreatureHealth& data = Properties< SLdrCreatureHealth >();
      StartColorAdditive(mgr, data.xa8_, data.x108_);
    }
    NotifyDamaged(mgr, mHealth, old, attacker, damage, hit);
    if (!close_enough(before, 0.f) && close_enough(mHealth, 0.f)) {
      NotifyDying(mgr);
      if (GetKilledByPlayer(mgr, attacker, damage)) {
        NotifyKilledByPlayer(mgr);
      }
    }
  }
  if (!mInstantKill) {
    StartHitEffect(mgr, damage, applied);
  }
  return applied;
}

CDamageResult CCreatureHealthGOC::GetDamageResult(const CStateManager& mgr, const CDamageInfo& damage,
                                                  const rstl::optional_object< CDamageResult >& result) const {
  CDamageResult::EResult kind = CDamageResult::kR_None;
  CDamageResult out = {kInvalidUniqueId, CDamageResult::kR_None, 0.f};
  if (result.valid()) {
    out = *result;
  } else {
    float amount = 0.f;
    if (!IsAlive()) {
      kind = CDamageResult::kR_NoEffect;
    } else if (damage.HasX8Bits()) {
      kind = CDamageResult::kR_Killed;
      amount = mHealth;
    } else if (mInvulnerable) {
      kind = CDamageResult::kR_Damaged;
    } else {
      amount = GetDamageAmount(mgr, damage);
      kind = close_enough(mHealth, amount) ? CDamageResult::kR_Killed : CDamageResult::kR_Damaged;
    }
    out = CDamageResult{GetEntityUniqueId(), kind, amount};
  }
  for (const CSortedFunctor< TAdjustDamageResultCallback >& callback : mAdjustDamageResultCallbacks) {
    if (callback.GetFunctor()(mgr, out) == NCommonFunctors::EChainResult(1)) {
      break;
    }
  }
  if (out.mResult == CDamageResult::kR_Killed && out.mDamage < mHealth) {
    out = CDamageResult{GetEntityUniqueId(), kind, mHealth};
  }
  return out;
}

void CCreatureHealthGOC::SetIsDead(const bool dead) {
  mDead = dead;
}

float CCreatureHealthGOC::GetDamageAmount(const CStateManager& mgr, const CDamageInfo& damage) const {
  float amount = mDamageMultiplier * mDamageVulnerability.GetDamageAmount(damage);
  if (damage.GetIgnoreOffscreenDamage() == 2) {
    if (!NEntityUtils::IsOnScreenAndVisible(mgr, *EntityGOC())) {
      const CEntityGOC* sender = EntityOf(
          const_cast< CGameObjectComponent* >(mgr.GetObjectManager().GetComponentById(damage.GetOriginatorId())));
      if (sender != nullptr) {
        sender = SenderOf(mgr, sender);
      }
      if (sender == nullptr || !NEntityUtils::IsOnScreenAndVisible(mgr, *sender)) {
        amount = 0.f;
      }
    }
  } else if (damage.GetIgnoreOffscreenDamage() == 1) {
    if (!NEntityUtils::IsOnScreenAndVisible(mgr, *EntityGOC())) {
      amount = 0.f;
    }
  }
  const SLdrCreatureHealth& data = Properties< SLdrCreatureHealth >();
  if (data.x112_ && amount >= data.x104_) {
    return mHealth;
  }
  return CMath::FastMin(mHealth, amount);
}

void CCreatureHealthGOC::StartColorAdditive(CStateManager& mgr, const CColor4f& color, const float duration) {
  if (GetAnimationControllerGOC(mgr)->RenderMethod() != nullptr) {
    mFlashTime = duration;
    mFlashColor = color;
  }
}

void CCreatureHealthGOC::NotifyDamaged(CStateManager& mgr, const float health, const float before,
                                       const TUniqueId attacker, const CDamageInfo& damage, const TUniqueId hit) {
  {
    const SConnectionRange connections = GetConnectionRange(skSE_DamagedByAttackType, skDataEnumCriteria);
    SConnectionRange::const_iterator connection = connections.begin();
    const SConnectionRange::const_iterator end = connections.end();
    for (; connection != end; ++connection) {
      if (static_cast< const SLdrDataEnumValueEventCriteria& >(*connection->mCriteria).x8_ == damage.GetWeaponType()) {
        QueueScriptMessagesForConnection(mgr, *connection, rstl::rc_ptr< const SLdrActionPayload >(),
                                         NScriptMsg::SOriginator(GetUniqueId()));
      }
    }
  }
  {
    const SConnectionRange connections = GetConnectionRange(skSE_HealthBelow, skRealCriteria);
    SConnectionRange::const_iterator connection = connections.begin();
    const SConnectionRange::const_iterator end = connections.end();
    for (; connection != end; ++connection) {
      const float limit = AsReal(static_cast< const SLdrRealEventCriteria& >(*connection->mCriteria).x8_);
      if (health <= limit && limit < before) {
        QueueScriptMessagesForConnection(mgr, *connection, rstl::rc_ptr< const SLdrActionPayload >(),
                                         NScriptMsg::SOriginator(EntityGOC()->GetUniqueId()));
      }
    }
  }
  rstl::optional_object< CDamageVulnerability > vulnerability;
  if (const CCharacterPrimitivesGOC* const primitives =
          FindComponent< CCharacterPrimitivesGOC >(mgr, *EntityGOC(), kGOC_CharacterPrimitives)) {
    vulnerability = primitives->GetOptionalVulnerability(hit);
  }
  const NDamageType::TDamageAmount amounts =
      (vulnerability.valid() ? *vulnerability : mDamageVulnerability).GetDamageTypeAmount(damage, mDamageMultiplier);
  CallAll(mDamagedCallbacks, mgr, amounts, health, attacker, damage, hit);
  const NDamageUtil::SDamageParameters parameters(attacker, EntityGOC()->GetUniqueId(),
                                                  NDamageUtil::SDamageParameters::kK_Direct);
  for (const TUniqueId id : mDamageResponders) {
    IDamageResponderGOC* const responder = static_cast< IDamageResponderGOC* >(mgr.ObjectManager().ComponentById(id));
    if (responder != nullptr && responder->IsReallyActive()) {
      rstl::optional_object< CDamageInfo > response;
      IDamageResponderGOC* by = nullptr;
      responder->GetDamageResponse(mgr, parameters, damage, response, &by);
    }
  }
  QueueScriptMsgs(skSE_Damaged, mgr);
  if (damage.GetDamageSource() == CDamageDescriptor::kDS_Unknown3) {
    QueueScriptMsgs(skSE_DamagedByContact, mgr);
  }
}

void CCreatureHealthGOC::NotifyDying(CStateManager& mgr) {
  NCreatureUtils::QueueScriptMsgsAndNotify(skSE_Dying, mgr, *this);
  CallAll(mDyingCallbacks, mgr);
  mDyingPosition = EntityGOC()->Placement().mTranslation;
}

bool CCreatureHealthGOC::GetKilledByPlayer(const CStateManager& mgr, const TUniqueId attacker,
                                           const CDamageInfo& damage) const {
  const CEntityGOC* entity =
      EntityOf(const_cast< CGameObjectComponent* >(mgr.GetObjectManager().GetComponentById(attacker)));
  if (entity == nullptr) {
    entity = EntityOf(
        const_cast< CGameObjectComponent* >(mgr.GetObjectManager().GetComponentById(damage.GetOriginatorId())));
    if (entity == nullptr) {
      return false;
    }
  }
  entity = SenderOf(mgr, entity);
  return entity != nullptr && entity->IsPlayer();
}

void CCreatureHealthGOC::NotifyKilledByPlayer(CStateManager& mgr) {
  QueueScriptMsgs(skSE_KilledByPlayer, mgr);
  CallAll(mKilledByPlayerCallbacks, mgr);
}

void CCreatureHealthGOC::StartHitEffect(CStateManager& mgr, const CDamageInfo& damage, const bool applied) {
  const CDamageDescriptor descriptor = damage;
  CChar& character = GetAnimationControllerGOC(mgr)->GetAnimationController().GetChar();
  if (descriptor.GetWeaponType().IsValid()) {
    const CRuleSetManagerGOC* const rules = CRuleSetManagerGOC::CastToConstPtr(
        mgr.GetObjectManager().GetComponentById(mgr.GameData()->GetRuleSetManagerId()));
    if (rules != nullptr) {
      const rstl::string& name = rules->GetRuleSetData().GetOtherAttackTypeName(descriptor.GetWeaponType());
      if (mHitEffects.find(descriptor.GetWeaponType()) == mHitEffects.end()) {
        mHitEffects[descriptor.GetWeaponType()] = -2;
      }
      NCreature::StartEffect(mHitEffects[descriptor.GetWeaponType()], name, character, true, nullptr);
    }
  }
  const NDamageType::TDamageAmount& amounts = damage.GetDamageAmount();
  const NDamageType::TDamageAmount& multipliers = mDamageVulnerability.GetMultipliers();
  for (int i = 1; i < 5; ++i) {
    if (0.f < amounts[i] && 0.f < multipliers[i]) {
      NCreature::StartEffect(mDamageTypeEffects[i], skDamageTypeEffects[i], character, true, nullptr);
      break;
    }
  }
  CDamageResult result = {kInvalidUniqueId, CDamageResult::kR_None, 0.f};
  if (applied) {
    result = CDamageResult{EntityGOC()->GetUniqueId(), IsAlive() ? CDamageResult::kR_Damaged : CDamageResult::kR_Killed,
                           0.f};
  } else if (mDead) {
    result = CDamageResult{EntityGOC()->GetUniqueId(), CDamageResult::kR_NoEffect, 0.f};
  }
  NCameraData::determine_combat_screen_shake(mgr, damage, result);
}

void CCreatureHealthGOC::ApplyContactDamage(CStateManager& mgr, const CContactResult& contact,
                                            const CContactResult& other) {
  if ((contact.GetTypes().GetBits() & CContactResult::skDamagedContactTypes.GetBits()) != 0) {
    // What the contact has there is a result of damage.
    const rstl::optional_object< CDamageResult >& result =
        reinterpret_cast< const rstl::optional_object< CDamageResult >& >(contact.x150_);
    if (ApplyDamage(mgr, contact.x168_, contact.mDamageInfo, contact.x178_, result)) {
      CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(contact.x168_);
      if (component != nullptr && component->EntityGOC() != nullptr && component->EntityGOC()->HasAnyFlag(0x100)) {
        if (CCreatureRulesGOC* const rules =
                FindComponent< CCreatureRulesGOC >(mgr, *component->EntityGOC(), kGOC_CreatureRules)) {
          rules->NotifyAppliedDamage(mgr, EntityGOC()->GetUniqueId(), contact.mDamageInfo);
        }
      }
    }
  } else if ((contact.GetTypes().GetBits() >> 24 & 1) != 0) {
    CallAll(mNotDamagedByContactCallbacks, mgr);
    QueueScriptMsgs(skSE_NotDamagedByContact, mgr);
    if (contact.mDamageInfo.GetDamageSource() == CDamageDescriptor::kDS_Unknown3) {
      CallAll(mNotDamagedByPlayerContactCallbacks, mgr);
      QueueScriptMsgs(skSE_NotDamagedByPlayerContact, mgr);
    }
  }
}

bool CCreatureHealthGOC::IsDying() const {
  return !mDead && close_enough(mHealth, 0.f);
}

bool CCreatureHealthGOC::IsDying(CStateManager& mgr, const CFSMProperties& properties) const {
  return !mDead && close_enough(mHealth, 0.f);
}

bool CCreatureHealthGOC::Die(CStateManager& mgr) {
  if (0.f < mHealth) {
    mHealth = 0.f;
    NotifyDying(mgr);
    return true;
  }
  return false;
}

bool CCreatureHealthGOC::InstantKill(CStateManager& mgr) {
  if (mDead) {
    return false;
  }
  mDead = true;
  mInstantKill = true;
  if (0.f < mHealth) {
    mHealth = 0.f;
    NotifyDying(mgr);
  }
  return true;
}

bool CCreatureHealthGOC::IsHurtBy(const CDamageDescriptor& damage) const {
  return mDamageVulnerability.IsHurtBy(damage);
}

bool CCreatureHealthGOC::CanReflect(const CDamageDescriptor& damage) const {
  return mDamageVulnerability.GetResponseForDamage(damage) == CDamageVulnerability::kR_Reflect;
}

void CCreatureHealthGOC::DeflectDamage(CStateManager& mgr, const CDamageInfo& damage) {
  const SLdrCreatureHealth& data = Properties< SLdrCreatureHealth >();
  if (!data.xe0_.empty()) {
    NCreature::StartEffect(mDeflectEffect, data.xe0_,
                           GetAnimationControllerGOC(mgr)->GetAnimationController().GetChar(), true, nullptr);
  }
}

void CCreatureHealthGOC::UpdateIsDead() {
  mDead = close_enough(mHealth, 0.f);
}

void CCreatureHealthGOC::UpdateIsDead(CStateManager& mgr, const CFSMProperties& properties, const float dt) {
  UpdateIsDead();
}

void CCreatureHealthGOC::Dying(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties,
                               const float dt) {
  if (msg == EFSMStateMsg(1)) {
    CAnimationController& controller =
        const_cast< CAnimationControllerGOC* >(GetAnimationControllerGOC(mgr))->AnimationController();
    if (mStartGibs) {
      controller.BreakLoop();
    } else {
      controller.ResetBreakLoop();
    }
  } else if (msg == EFSMStateMsg(0)) {
    RequestCallbackFromGibManager(mgr, {this, &CCreatureHealthGOC::StartGib});
  }
  const_cast< CAnimationControllerGOC* >(GetAnimationControllerGOC(mgr))
      ->AnimationController()
      .LoopingAnimation(mgr, msg, properties, dt);
}

void CCreatureHealthGOC::RequestCallbackFromGibManager(CStateManager& mgr,
                                                       const TFunctorR< void, CStateManager& >& callback) {
  if (CGibManagerGOC* const gibs = CGibManagerGOC::CastToPtr(mgr.ObjectManager().ComponentById(mGibManagerId))) {
    gibs->RequestGib(GetUniqueId(), callback);
  }
}

void CCreatureHealthGOC::StartGib(CStateManager& mgr) {
  mStartGibs = 1;
}

void CCreatureHealthGOC::FinalizeDeath(CStateManager& mgr) {
  NotifyDead(mgr);
  if (mDeathEffectsEnabled) {
    NotifyGenerateDeathEffects(mgr);
  }
  if (mActionOnDeath == 1) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
}

void CCreatureHealthGOC::FinalizeDeath(CStateManager& mgr, const CFSMProperties& properties, const float dt) {
  FinalizeDeath(mgr);
}

void CCreatureHealthGOC::NotifyDead(CStateManager& mgr) {
  NCreatureUtils::QueueScriptMsgsAndNotify(skSE_Dead, mgr, *this);
  CallAll(mDeadCallbacks, mgr);
  if (!mInstantKill && mDeathEffectsEnabled) {
    StartDeathEffect(mgr);
  }
}

void CCreatureHealthGOC::NotifyGenerateDeathEffects(CStateManager& mgr) {
  QueueScriptMsgs(skSE_GenerateDeathEffects, mgr);
  CallAll(mGenerateDeathEffectsCallbacks, mgr);
}

void CCreatureHealthGOC::SetHealth(CStateManager& mgr, const float health, const bool instantKill) {
  if (mHealth != health) {
    mHealth = health;
    if (close_enough(health, 0.f)) {
      mInstantKill = instantKill;
      NotifyDying(mgr);
    }
  }
}

void CCreatureHealthGOC::Revive(CStateManager& mgr) {
  mHealth = float(Properties< SLdrCreatureHealth >().xf8_);
  mDead = false;
  QueueScriptMsgs(skSE_Revived, mgr);
}

int CCreatureHealthGOC::GetHealthAsInt() const {
  return int(mHealth + 0.5f);
}

int CCreatureHealthGOC::GetMaxHealth() const {
  return Properties< SLdrCreatureHealth >().xf8_;
}

void CCreatureHealthGOC::MakeVisible(CStateManager& mgr) {
  CCreatureMovementGOC* const movement = const_cast< CCreatureMovementGOC* >(GetCreatureMovementGOC(mgr));
  if (movement == nullptr || !mDyingPosition.valid()) {
    return;
  }
  const CVector3f position = EntityGOC()->Placement().mTranslation;
  const rstl::optional_object< CFrustumPlanes::SClippedSegment > segment =
      mgr.DisplayManager()->GetCameraFrustumForVisibility(mgr)->ClipLineSegment(*mDyingPosition, position);
  if (segment.valid() && !close_enough(position, segment->mEnd, 0.0001f)) {
    CTransform4f xf = EntityGOC()->Placement().mTransform;
    xf.SetTranslation(segment->mEnd);
    movement->Teleport(mgr, xf, CPhysicsObject::kRP_No);
  }
}

void CCreatureHealthGOC::StartDeathEffect(CStateManager& mgr) {
  NCreature::StartEffect(mDeathEffect, Properties< SLdrCreatureHealth >().xc8_,
                         GetAnimationControllerGOC(mgr)->GetAnimationController().GetChar(), true, nullptr);
}

void CCreatureHealthGOC::UpdateModelColor(CStateManager& mgr) {
  if (0.f < mFlashTime && GetAnimationControllerGOC(mgr)->RenderMethod() != nullptr) {
    const float duration = Properties< SLdrCreatureHealth >().x108_;
    mFlashTime = CMath::FastMax(0.f, mFlashTime - mgr.TimeDilation()->GetTimeStep());
    const float left = CMath::FastMin(mFlashTime * FastReciprocalF(duration <= 0.001f ? 0.001f : duration), 1.f);
    const CColor4f color = CColor4f::Lerp(skNoFlash, mFlashColor, left);
    GetAnimationControllerGOC(mgr)->RenderMethod()->SetColorEffect(IRenderMethod::kCE_Effect2, color);
  }
}

void CCreatureHealthGOC::StartDamageFlash(CStateManager& mgr) {
  if (mFlashes) {
    const SLdrCreatureHealth& data = Properties< SLdrCreatureHealth >();
    StartColorAdditive(mgr, data.xa8_, data.x108_);
  }
}

void CCreatureHealthGOC::StartNoDamageFlash(CStateManager& mgr, const CFSMProperties& properties, const float dt) {
  const SLdrCreatureHealth& data = Properties< SLdrCreatureHealth >();
  if (data.x114_) {
    StartColorAdditive(mgr, data.xb8_, data.x10c_);
  }
}

void CCreatureHealthGOC::SetAlternateDamageVulnerability(const uint index) {
  UseVulnerability(index);
}

void CCreatureHealthGOC::SetAlternateDamageVulnerability(CStateManager& mgr, const CFSMProperties& properties,
                                                         const float dt) {
  if (const SLdrFSMEditorFunctionWithIntegerData* const data =
          SLdrFSMEditorFunctionWithIntegerData::GetProperties(properties)) {
    UseVulnerability(uint(data->xc_));
  }
}

void CCreatureHealthGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("IsDeadOrDying"), {this, &CCreatureHealthGOC::IsDeadOrDying}},
      {FSM_NAME("IsDead"), {this, &CCreatureHealthGOC::IsDead}},
      {FSM_NAME("IsDying"), {this, &CCreatureHealthGOC::IsDying}},
      {FSM_NAME("IsShielded"), {this, &CCreatureHealthGOC::IsShielded}},
      {FSM_NAME("IsInstantKill"), {this, &CCreatureHealthGOC::IsInstantKill}},
      {FSM_NAME("ShouldStartGibs"), {this, &CCreatureHealthGOC::ShouldStartGibs}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("InstantKillSelf"), {this, &CCreatureHealthGOC::InstantKillSelf}},
      {FSM_NAME("UpdateIsDead"), {this, &CCreatureHealthGOC::UpdateIsDead}},
      {FSM_NAME("FinalizeDeath"), {this, &CCreatureHealthGOC::FinalizeDeath}},
      {FSM_NAME("DisableDeathEffects"), {this, &CCreatureHealthGOC::DisableDeathEffects}},
      {FSM_NAME("RestoreScriptDataDamageVulnerability"),
       {this, &CCreatureHealthGOC::RestoreScriptDataDamageVulnerability}},
      {FSM_NAME("SetAlternateDamageVulnerability"), {this, &CCreatureHealthGOC::SetAlternateDamageVulnerability}},
      {FSM_NAME("StartNoDamageFlash"), {this, &CCreatureHealthGOC::StartNoDamageFlash}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
  const SFSMStateConnection states[] = {
      {FSM_NAME("Dead"), {this, &CCreatureHealthGOC::Dead}},
      {FSM_NAME("Dying"), {this, &CCreatureHealthGOC::Dying}},
  };
  machine.ConnectStates(states, sizeof(states) / sizeof(states[0]));
}

bool CCreatureHealthGOC::IsDeadOrDying(CStateManager& mgr, const CFSMProperties& properties) const {
  return mDead || close_enough(mHealth, 0.f);
}

bool CCreatureHealthGOC::IsDead(CStateManager& mgr, const CFSMProperties& properties) const {
  return mDead;
}

bool CCreatureHealthGOC::IsShielded(CStateManager& mgr, const CFSMProperties& properties) const {
  return mShielded;
}

bool CCreatureHealthGOC::IsInstantKill(CStateManager& mgr, const CFSMProperties& properties) const {
  return mInstantKill;
}

bool CCreatureHealthGOC::ShouldStartGibs(CStateManager& mgr, const CFSMProperties& properties) const {
  return mStartGibs;
}

void CCreatureHealthGOC::InstantKillSelf(CStateManager& mgr, const CFSMProperties& properties, const float dt) {
  InstantKill(mgr);
}

void CCreatureHealthGOC::DisableDeathEffects(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  mDeathEffectsEnabled = 0;
}

void CCreatureHealthGOC::RestoreScriptDataDamageVulnerability(CStateManager& mgr, const CFSMProperties& properties,
                                                              const float dt) {
  RestoreDefaultVulnerability();
}

void CCreatureHealthGOC::Dead(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties,
                              const float dt) {}

const bool CCreatureHealthGOC::CanEvade() const {
  return IsAlive();
}

const CTakeDamageGOC* CCreatureHealthGOC::GetTakeDamageGOC(const CStateManager& mgr) const {
  return CTakeDamageGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTakeDamageId));
}

const CAnimationControllerGOC* CCreatureHealthGOC::GetAnimationControllerGOC(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId));
}

const CCreatureMovementGOC* CCreatureHealthGOC::GetCreatureMovementGOC(const CStateManager& mgr) const {
  return CCreatureMovementGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mMovementId));
}

const CCollisionLogicGOC* CCreatureHealthGOC::GetCollisionLogicGOC(const CStateManager& mgr) const {
  return CCollisionLogicGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mCollisionLogicId));
}

void CCreatureHealthGOC::HandleDie(CStateManager& mgr, const CAnimUserNotify& notify) {
  if (0.f < mHealth) {
    mHealth = 0.f;
    NotifyDying(mgr);
  }
}

void CCreatureHealthGOC::HandleUseAlternateDamageVulnerabilities(CStateManager& mgr, const CAnimUserNotify& notify) {
  if (notify.GetValue() == 2) {
    RestoreDefaultVulnerability();
  } else {
    UseVulnerability(uint(notify.GetType() - 0x4e59));
  }
}

void CCreatureHealthGOC::HandleStopUsingAlternateDamageVulnerabilities(CStateManager& mgr,
                                                                       const CAnimUserNotify& notify) {
  RestoreDefaultVulnerability();
}

void CCreatureHealthGOC::HandleShieldEvents(CStateManager& mgr, const CAnimUserNotify& notify) {
  if (notify.GetType() == 0x4e7d) {
    mShielded = notify.GetValue() == 2;
  } else if (notify.GetType() == 0x4e7c) {
    mShielded = uint(notify.GetValue()) < 2;
  }
}

void CCreatureHealthGOC::ConnectIsHurtByFunctorToDamageHook(const TIsHurtByFunctorToDamageHookCallback& callback) {
  mDamageHook->ConnectIsHurtByFunctor(callback);
}

COMPONENT_CONSTRUCT(CCreatureHealthGOC)
COMPONENT_SIZE(CCreatureHealthGOC)
