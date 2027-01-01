#include "MetroidPrime/Components/CTakeDamageGOC.hpp"

#include "Kyoto/CDataEnumBitField.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/CDamageInfo.hpp"
#include "MetroidPrime/CDamageResult.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CTouchManager.hpp"
#include "MetroidPrime/Cameras/NCameraData.hpp"
#include "MetroidPrime/Components/CChainLightningGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/IDamageResponderGOC.hpp"
#include "MetroidPrime/Components/ITouchableGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NDamageType.hpp"
#include "MetroidPrime/NDamageUtil.hpp"
#include "MetroidPrime/SGOComponentInfo.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDamageInfoPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrHealPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTakeDamage.hpp"
#include "rstl/reserve_more.hpp"

static const NScriptMsg::EScriptEvent skDamageOverTimeStarted = {0x8b404bac};
static const NScriptMsg::EScriptEvent skDamageOverTimeStopped = {0x4416cfc1};
static const NScriptMsg::EScriptLink skSL_DamageResponder = {0x4954a807};

// Damage with one of these flags no component answers to and nothing resists.
static const uint skUnstoppable = 3;

// What the damage hook has not seen; the name is a guess.
static const CDamageResult::EResult skReflected = CDamageResult::EResult(1);

COMPONENT_CASTS_SOURCE(CTakeDamageGOC, 0xbde4ab05)

COMPONENT_TYPE_SOURCE(CTakeDamageGOC, 0xbde4ab05)

COMPONENT_INTERFACE_SOURCE(CTakeDamageGOC, 0xbde4ab05)

void CTakeDamageGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0xbf9b2587:
    OnAction_Heal(mgr, msg, *reinterpret_cast< const SLdrHealPayload* >(msg.GetPayload().get()));
    break;
  case 0x40cedda1:
    OnAction_ApplyKillDamage(mgr, msg);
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
  case 0x696164d5:
    OnAction_ApplyDamage(mgr, msg, *reinterpret_cast< const SLdrDamageInfoPayload* >(msg.GetPayload().get()));
    break;
  }
}

void CTakeDamageGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mDamageHook = nullptr;
  mThinkSlot.Disconnect();
}

void CTakeDamageGOC::OnAction_ApplyKillDamage(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    return;
  }
  const NDamageUtil::SDamageParameters parms(msg.GetOriginator().mId, GetEntityUniqueId(),
                                             NDamageUtil::SDamageParameters::kK_Direct);
  CDamageResult result = {kInvalidUniqueId, CDamageResult::kR_None, 0.f};
  ApplyKillDamage(mgr, parms, result);
}

void CTakeDamageGOC::OnAction_ApplyDamage(CStateManager& mgr, const CScriptMsg& msg,
                                          const SLdrDamageInfoPayload& payload) {
  if (!IsReallyActive()) {
    return;
  }
  const NDamageUtil::SDamageParameters parms(msg.GetOriginator().mId, GetEntityUniqueId(),
                                             NDamageUtil::SDamageParameters::kK_Direct);
  CDamageResult result = {kInvalidUniqueId, CDamageResult::kR_None, 0.f};
  ApplyDamage(mgr, parms, CDamageInfo(payload.mDamageInfo), result);
}

// An amount, or a part of the most there can be, or as much as it takes to have that part.
void CTakeDamageGOC::OnAction_Heal(CStateManager& mgr, const CScriptMsg& msg, const SLdrHealPayload& payload) {
  if (!IsReallyActive() || mDamageHook == nullptr) {
    return;
  }
  int amount;
  if (payload.x10_) {
    const int max = mDamageHook->GetMaxHP(mgr);
    if (payload.x11_) {
      const int wanted = int(AsReal(payload.xc_) * float(mDamageHook->GetMaxHP(mgr)));
      amount = wanted - mDamageHook->GetRemainingHP(mgr);
    } else {
      amount = int(AsReal(payload.xc_) * float(max));
    }
  } else {
    amount = payload.x8_;
  }
  const int most = payload.x12_ ? 0x7fffffff : mDamageHook->GetMaxHP(mgr);
  mDamageHook->Heal(mgr, amount < 0 ? 0 : most < amount ? most : amount);
}

CTakeDamageGOC::CTakeDamageGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CTakeDamageGOC::Think)
, mDamageHook(nullptr)
, mChainLightningId(kInvalidUniqueId) {}

void CTakeDamageGOC::Think(CStateManager& mgr, float dt) {
  TUniqueId originator = kInvalidUniqueId;
  for (rstl::vector< NDamageUtil::CDamageOverTime >::iterator it = mDamageOverTime.begin();
       it != mDamageOverTime.end();) {
    originator = it->GetOriginatorId();
    if (it->Update(mgr, *this, dt)) {
      ++it;
    } else {
      it = mDamageOverTime.erase(it);
    }
  }
  if (mDamageOverTime.empty()) {
    QueueScriptMsgs(skDamageOverTimeStopped, mgr, NScriptMsg::SOriginator(originator));
    mThinkSlot.SetActive(false);
  }
}

CTakeDamageGOC::~CTakeDamageGOC() {}

void CTakeDamageGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  CacheComponents();
}

void CTakeDamageGOC::CacheComponents() {
  mChainLightningId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(0x6027b2ce));
}

void CTakeDamageGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
}

void CTakeDamageGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (Properties< SLdrTakeDamage >().x8_ && !IsReallyActive()) {
    mDamageOverTime.clear();
    mThinkSlot.SetActive(false);
  }
}

NGeneration::EResetResult CTakeDamageGOC::ResetForGeneration(CStateManager& mgr,
                                                             const NGeneration::SGenerateOptions& options) {
  CacheComponents();
  FindLinkedComponents(mgr.ObjectManager(), skSL_DamageResponder, EComponentInterfaceType(0x7328c8eb),
                       mDamageResponders);
  mDamageOverTime.clear();
  mDamagedCallbacks.clear();
  return NGeneration::EResetResult(0);
}

void CTakeDamageGOC::ApplyKillDamage(CStateManager& mgr, const NDamageUtil::SDamageParameters& parms,
                                     CDamageResult& result) {
  // Set at the first call, like the damage; the name is a guess.
  struct SSourceFlags {
    inline explicit SSourceFlags(uint value) : mValue(value) {}
    uint mValue;
  };
  static const SSourceFlags skKillFlags(10);
  static const float skAmount[5] = {1.f, 0.f, 0.f, 0.f, 0.f};
  static const CDamageInfo skKillDamage(CDamageDescriptor::EDamageSource(5),
                                        reinterpret_cast< const NDamageType::TDamageAmount& >(skAmount), NDamageType::AttackType_Generic(),
                                        CDataEnumValue::Invalid(), skKillFlags.mValue, 2, 0);
  ApplyDamage(mgr, parms, skKillDamage, result);
}

void CTakeDamageGOC::ApplyDamage(CStateManager& mgr, const NDamageUtil::SDamageParameters& parms,
                                 const CDamageInfo& info, CDamageResult& result) {
  if (!IsReallyActive()) {
    return;
  }
  CDamageInfo used(info);
  // A component may have other damage done instead. What nothing can stop counts as such.
  bool changed = false;
  int response = 1;
  IDamageResponderGOC* responder = nullptr;
  if ((info.GetSourceFlags() & skUnstoppable) != 0) {
    used.SetRespectsVulnerability(false);
    changed = true;
  } else {
    for (const TUniqueId& id : mDamageResponders) {
      IDamageResponderGOC* const component =
          static_cast< IDamageResponderGOC* >(mgr.ObjectManager().ComponentById(id));
      if (component == nullptr || !component->IsReallyActive()) {
        continue;
      }
      rstl::optional_object< CDamageInfo > other;
      IDamageResponderGOC* its = nullptr;
      response = component->GetDamageResponse(mgr, parms, info, other, &its);
      if (response != 1 && other.valid()) {
        used = *other;
        used.SetRespectsVulnerability(false);
        changed = true;
        responder = its;
        break;
      }
    }
  }

  if (mDamageHook != nullptr) {
    if (response == 2 && changed) {
      result.mTargetId = GetEntityUniqueId();
      result.mResult = skReflected;
      result.mDamage = 0.f;
    } else if (!used.RespectsVulnerability() || !changed || info.GetX149()) {
      mDamageHook->ApplyDamage(mgr, parms, used, result);
    }
    if (result.mResult == CDamageResult::kR_None && mDamageHook->CanReflect(mgr, used)) {
      result.mTargetId = GetEntityUniqueId();
      result.mResult = skReflected;
      result.mDamage = 0.f;
    }
    if (parms.mKind == NDamageUtil::SDamageParameters::kK_Blocker) {
      return;
    }
    bool lasts = false;
    if (Properties< SLdrTakeDamage >().x8_ && (result.mResult | 2) == 2) {
      rstl::optional_object< NDamageUtil::CDamageOverTime > damage = info.GetDamageOverTime();
      if (damage.valid() && HasDamageResponse(mgr, damage->GetDamageDescriptor())) {
        lasts = true;
        if (RefreshDamageOverTime(parms.mOriginatorId, damage)) {
          damage->SetOriginatorId(parms.mOriginatorId);
          AddDamageOverTime(mgr, *damage);
        }
      }
    }
    if (!lasts && uint(result.mResult) <= 1) {
      mDamageHook->DeflectDamage(mgr, parms, info);
    }
  }

  if (changed || result.mResult == CDamageResult::kR_Damaged) {
    if (CChainLightningGOC* const lightning = GetChainLightningGOC(mgr)) {
      lightning->StartChainLightning(mgr, used, 0);
    }
  }
  if (responder != nullptr && changed) {
    responder->NotifyDamageResult(mgr, parms, info, result);
  }
  NCameraData::determine_combat_screen_shake(mgr, info, result);
  NotifyDamaged(mgr, parms.mOriginatorId, info, result);
}

void CTakeDamageGOC::ConnectDamaged(const TDamagedCallback& callback) {
  rstl::reserve_more(mDamagedCallbacks, 1);
  mDamagedCallbacks.push_back(callback);
}

bool CTakeDamageGOC::HasDamageResponse(const CStateManager& mgr, const CDamageDescriptor& damage) const {
  for (const TUniqueId& id : mDamageResponders) {
    const IDamageResponderGOC* const component =
        static_cast< const IDamageResponderGOC* >(mgr.GetObjectManager().GetComponentById(id));
    if (component != nullptr && component->IsReallyActive() && component->HasDamageResponse(mgr, damage)) {
      return true;
    }
  }
  return mDamageHook != nullptr && mDamageHook->IsHurtBy(mgr, damage);
}

bool CTakeDamageGOC::RefreshDamageOverTime(TUniqueId originator,
                                           const rstl::optional_object< NDamageUtil::CDamageOverTime >& damage) {
  for (NDamageUtil::CDamageOverTime& mine : mDamageOverTime) {
    if (mine.GetOriginatorId() == originator || (mine.GetType().IsValid() && mine.GetType() == damage->GetType())) {
      mine.Refresh(damage);
      return false;
    }
  }
  return true;
}

void CTakeDamageGOC::AddDamageOverTime(const CStateManager& mgr, const NDamageUtil::CDamageOverTime& damage) {
  if (mDamageOverTime.empty()) {
    QueueScriptMsgs(skDamageOverTimeStarted, mgr, NScriptMsg::SOriginator(damage.GetOriginatorId()));
  }
  rstl::reserve_more(mDamageOverTime, 1);
  mDamageOverTime.push_back(damage);
  mThinkSlot.SetActive(true);
}

void CTakeDamageGOC::NotifyDamaged(CStateManager& mgr, TUniqueId originator, const CDamageInfo& info,
                                   const CDamageResult& result) {
  for (const TDamagedCallback& callback : mDamagedCallbacks) {
    callback(mgr, originator, info, result);
  }
}

CContactResult CTakeDamageGOC::ProcessContact(CStateManager& mgr, const CContactResult& mine,
                                              const CContactResult& other) {
  const NDamageUtil::SDamageParameters parms(other.x168_, mine.x168_, NDamageUtil::SDamageParameters::kK_Direct);
  CDamageInfo info(mine.mDamageInfo);
  info.SetDamageAmount(NDamageType::get_zero_damage());
  int response = 1;
  for (const TUniqueId& id : mDamageResponders) {
    IDamageResponderGOC* const component = static_cast< IDamageResponderGOC* >(mgr.ObjectManager().ComponentById(id));
    if (component == nullptr || !component->IsReallyActive()) {
      continue;
    }
    rstl::optional_object< CDamageInfo > instead;
    IDamageResponderGOC* its = nullptr;
    response = component->GetDamageResponse(mgr, parms, mine.mDamageInfo, instead, &its);
    if (response != 1 && instead.valid()) {
      info = *instead;
      info.SetRespectsVulnerability(false);
      break;
    }
  }
  CContactResult result(mine);
  result.SetDamageInfo(info);
  if (response == 2) {
    result.mTypes.Set(EContactType(15), true);
  }
  mContactManager.ProcessContact(mgr, result, other);
  return result;
}

int CTakeDamageGOC::GetRemainingHP(const CStateManager& mgr) const {
  return mDamageHook != nullptr ? mDamageHook->GetRemainingHP(mgr) : 0;
}

int CTakeDamageGOC::GetMaxHP(const CStateManager& mgr) const {
  return mDamageHook != nullptr ? mDamageHook->GetMaxHP(mgr) : 0;
}

bool CTakeDamageGOC::IsAlive(const CStateManager& mgr) const {
  return mDamageHook == nullptr || mDamageHook->IsAlive(mgr);
}

bool CTakeDamageGOC::IsHurtBy(const CStateManager& mgr, const CDamageDescriptor& damage) const {
  if (mDamageHook == nullptr) {
    return false;
  }
  if ((damage.GetSourceFlags() & skUnstoppable) != 0) {
    return true;
  }
  for (const TUniqueId& id : mDamageResponders) {
    const IDamageResponderGOC* const component =
        static_cast< const IDamageResponderGOC* >(mgr.GetObjectManager().GetComponentById(id));
    if (component != nullptr && component->IsReallyActive() && component->HasDamageResponse(mgr, damage)) {
      return true;
    }
  }
  return mDamageHook->IsHurtBy(mgr, damage);
}

void CTakeDamageGOC::ConnectDamageHook(ITakeDamageHook& hook) { mDamageHook = &hook; }

CChainLightningGOC* CTakeDamageGOC::GetChainLightningGOC(const CStateManager& mgr) const {
  return const_cast< CChainLightningGOC* >(
      CChainLightningGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mChainLightningId)));
}

void CTakeDamageGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  FindLinkedComponents(mgr.ObjectManager(), skSL_DamageResponder, EComponentInterfaceType(0x7328c8eb),
                       mDamageResponders);
  if (Properties< SLdrTakeDamage >().xa_) {
    return;
  }
  // The only thing of the object that touches also takes its damage.
  rstl::vector< TUniqueId > ids;
  EntityGOC()->GetAllComponentsByInterfaceType(mgr.ObjectManager(), EComponentInterfaceType(0x3f069be4), ids);
  if (ids.size() == 1) {
    CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(ids[0]);
    if (component != nullptr && component->GetInterfaceType() == EComponentInterfaceType(0x3f069be4)) {
      static_cast< ITouchableGOC* >(component)->SelfTouchTags().TrySetBitValue(mgr.TouchManager()->GetDamageTag(), true);
    }
  }
}

COMPONENT_CONSTRUCT(CTakeDamageGOC)
COMPONENT_SIZE(CTakeDamageGOC)
