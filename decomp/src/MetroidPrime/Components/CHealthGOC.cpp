#include "MetroidPrime/Components/CHealthGOC.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CDamageInfo.hpp"
#include "MetroidPrime/CDamageResult.hpp"
#include "MetroidPrime/CPhaseDriverUtil.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/NDamageUtil.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAttackTypeEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrHealth.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_TakeDamage = {0x2d514ad0};
static const NScriptMsg::EScriptLink skSL_PhaseResponder = {0x8f04c951};
static const NScriptMsg::EScriptEvent skSE_Damaged = {0xe23d9649};
static const NScriptMsg::EScriptEvent skSE_DamagedByOriginator = {0xbe8cbeda};
static const NScriptMsg::EScriptEvent skSE_DamagedByType0Only = {0xbeb18d79};
static const NScriptMsg::EScriptEvent skSE_DamagedByType1 = {0x5a7bdf35};
static const NScriptMsg::EScriptEvent skSE_DamagedByType2 = {0xf89c98e3};
static const NScriptMsg::EScriptEvent skSE_DamagedByType3 = {0x39e6125d};
static const NScriptMsg::EScriptEvent skSE_DamagedByAttackType = {0xca9863b0};
static const NScriptMsg::EScriptEvent skSE_DeflectedAttackType = {0xd9ab37b9};
static const NScriptMsg::EScriptEvent skSE_Killed = {0x15fafc1b};
static const NScriptMsg::EScriptEvent skSE_KilledByOriginator = {0x4e9c8dd5};
static const NScriptMsg::EScriptAction skSA_DeactivateGameObject = {'ICTV'};

static const ETypedefInterfaceType skAttackTypeCriteria = ETypedefInterfaceType(0xa62a133d);

namespace {
// Hands an object's damage to its health. The name is a guess.
class CHealthDamageHook : public CTakeDamageGOC::ITakeDamageHook {
public:
  inline CHealthDamageHook(CHealthGOC& health)
  : mHealth(&health) {}

  void ApplyDamage(CStateManager& mgr, const NDamageUtil::SDamageParameters& parms, const CDamageInfo& info,
                   CDamageResult& result) override {
    if (!info.RespectsVulnerability() || IsHurtBy(mgr, info)) {
      mHealth->ProcessAndNotifyDamage(mgr, parms, info, result);
    }
  }
  void Heal(CStateManager& mgr, int amount) override { mHealth->Heal(mgr, float(amount)); }
  void DeflectDamage(CStateManager& mgr, const NDamageUtil::SDamageParameters& parms, const CDamageInfo& info) override {
    if (!IsHurtBy(mgr, info)) {
      mHealth->DeflectDamage(mgr, info);
    }
  }
  bool IsHurtBy(const CStateManager& mgr, const CDamageDescriptor& damage) const override {
    return mHealth->IsHurtBy(damage);
  }
  bool CanReflect(const CStateManager& mgr, const CDamageDescriptor& damage) const override {
    return mHealth->CanReflect(damage);
  }
  int GetRemainingHP(const CStateManager& mgr) const override { return mHealth->GetRemainingHP(mgr); }
  int GetMaxHP(const CStateManager& mgr) const override { return mHealth->GetMaxHP(mgr); }
  bool IsAlive(const CStateManager& mgr) const override { return mHealth->IsAlive(mgr); }

private:
  CHealthGOC* mHealth;
};
} // namespace

COMPONENT_CASTS_SOURCE(CHealthGOC, 0x6e89be7)

COMPONENT_TYPE_SOURCE(CHealthGOC, 0x6e89be7)

COMPONENT_INTERFACE_SOURCE(CHealthGOC, 0x6e89be7)

CHealthGOC::CHealthGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mHealth(AsReal(Properties< SLdrHealth >().xa8_))
, mVulnerability(Properties< SLdrHealth >().mDamageVulnerability)
, mInvulnerable(Properties< SLdrHealth >().xac_) {}

CHealthGOC::~CHealthGOC() {}

void CHealthGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x7072ac:
    OnAction_DisableInvulnerability(mgr, msg);
    break;
  case 0x20be6e2a:
    OnAction_Reset(mgr, msg);
    break;
  case 0x38086fc4:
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
  case 0xc2352153:
    OnAction_UseAlternateDamageVulnerability(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0xef167bf8:
    OnAction_RestoreDefaultDamageVulnerability(mgr, msg);
    break;
  }
}

void CHealthGOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsActive()) {
    ResetToMaxHP(mgr);
  }
}

void CHealthGOC::OnAction_EnableInvulnerability(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsActive()) {
    mInvulnerable = true;
  }
}

void CHealthGOC::OnAction_DisableInvulnerability(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsActive()) {
    mInvulnerable = false;
  }
}

void CHealthGOC::OnAction_UseAlternateDamageVulnerability(CStateManager& mgr, const CScriptMsg& msg,
                                                          const SLdrDataEnumValueActionPayload& payload) {
  if (IsActive()) {
    UseAlternateDamageVulnerability(payload.mValue);
  }
}

void CHealthGOC::OnAction_RestoreDefaultDamageVulnerability(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsActive()) {
    mVulnerability.RecalculateData(Properties< SLdrHealth >().mDamageVulnerability, CDamageVulnerability::kI_Reset);
  }
}

void CHealthGOC::UseAlternateDamageVulnerability(const CDataEnumValue& name) {
  for (const SLdrDamageVulnerabilityWithDataEnum& alternate : Properties< SLdrHealth >().x80_) {
    if (alternate.x0_ == name) {
      mVulnerability.RecalculateData(alternate.mDamageVulnerability, CDamageVulnerability::kI_Reset);
      return;
    }
  }
}

void CHealthGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  if (CTakeDamageGOC* const damage = CTakeDamageGOC::CastToPtr(
          mgr.ObjectManager().ComponentById(FindLinkedObject(mgr.GetObjectManager(), skSL_TakeDamage)))) {
    damage->DisconnectDamageHook();
  }
  if (mPhaseUtil.get() != nullptr) {
    mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
    mPhaseUtil.reset();
  }
}

void CHealthGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  CTakeDamageGOC* const damage = CTakeDamageGOC::CastToPtr(
      mgr.ObjectManager().ComponentById(FindLinkedObject(mgr.GetObjectManager(), skSL_TakeDamage)));
  if (damage != nullptr) {
    // The game moves this one; the plain operator copies one of the same type.
    mDamageHook.operator= < CTakeDamageGOC::ITakeDamageHook >(
        rstl::strong_ptr< CTakeDamageGOC::ITakeDamageHook >(NEW CHealthDamageHook(*this)));
    damage->ConnectDamageHook(*mDamageHook);
  } else if (!Properties< SLdrHealth >().xae_) {
    mgr.ObjectManager().DeleteComponentRequest(GetUniqueId());
  }
  RebuildPhaseUtil(mgr);
  UpdatePhaseResponders(mgr);
}

void CHealthGOC::RebuildPhaseUtil(CStateManager& mgr) {
  if (HasLinkedObject(mgr.GetObjectManager(), skSL_PhaseResponder)) {
    if (mPhaseUtil.get() == nullptr) {
      mPhaseUtil = rstl::single_ptr< CPhaseDriverUtil >(NEW CPhaseDriverUtil());
    }
    mPhaseUtil->ClearCachedEntries();
    mPhaseUtil->AddCacheEntriesByLink(mgr, *this, skSL_PhaseResponder);
    if (IsActive()) {
      mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, true, -1, CPhaseDriverUtil::TTags());
      mPhaseUtil->ResetCachedEntries(mgr, *this, CPhaseDriverUtil::TTags());
      mPhaseUtil->SetPhaseOnCachedEntries(mgr, *this, GetPhase(), OriginatorOf(*this), -1, CPhaseDriverUtil::TTags());
    }
  } else if (mPhaseUtil.get() != nullptr) {
    mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
  }
}

void CHealthGOC::UpdatePhaseResponders(CStateManager& mgr) {
  if (mPhaseUtil.get() != nullptr) {
    mPhaseUtil->SetPhaseOnCachedEntries(mgr, *this, GetPhase(), OriginatorOf(*this), -1, CPhaseDriverUtil::TTags());
  }
}

void CHealthGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (mPhaseUtil.get() == nullptr) {
    return;
  }
  if (IsActive()) {
    mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, true, -1, CPhaseDriverUtil::TTags());
    mPhaseUtil->SetPhaseOnCachedEntries(mgr, *this, GetPhase(), msg.GetOriginator(), -1, CPhaseDriverUtil::TTags());
  } else {
    mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
  }
}

float CHealthGOC::GetPhase() const {
  const float most = AsReal(Properties< SLdrHealth >().xa8_);
  return !(most > 0.f) ? 0.f : mHealth * FastReciprocalF(most);
}

void CHealthGOC::ResetToMaxHP(CStateManager& mgr) {
  SetCurrentHealth(mgr, AsReal(Properties< SLdrHealth >().xa8_));
}

void CHealthGOC::SetCurrentHealth(CStateManager& mgr, float health) {
  health = CMath::FastMax(0.f, health);
  if (mHealth != health) {
    mHealth = health;
    UpdatePhaseResponders(mgr);
  }
}

void CHealthGOC::Heal(CStateManager& mgr, float amount) {
  if (amount > 0.f && IsAlive(mgr)) {
    SetCurrentHealth(mgr, mHealth + amount);
  }
}

int CHealthGOC::GetRemainingHP(const CStateManager& mgr) const {
  return int(CMath::CeilingF(mHealth));
}

int CHealthGOC::GetMaxHP(const CStateManager& mgr) const {
  return int(CMath::CeilingF(AsReal(Properties< SLdrHealth >().xa8_)));
}

bool CHealthGOC::IsAtMaxHP() const {
  return __builtin_fabsf(mHealth - AsReal(Properties< SLdrHealth >().xa8_)) < 0.00001f;
}

bool CHealthGOC::IsAlive(const CStateManager& mgr) const {
  return int(CMath::CeilingF(mHealth)) > 0;
}

bool CHealthGOC::IsHurtBy(const CDamageDescriptor& damage) const {
  return mVulnerability.IsHurtBy(damage);
}

bool CHealthGOC::CanReflect(const CDamageDescriptor& damage) const {
  return mVulnerability.GetResponseForDamage(damage) == CDamageVulnerability::kR_Reflect;
}

void CHealthGOC::DeflectDamage(CStateManager& mgr, const CDamageInfo& damage) {
  const NScriptMsg::SOriginator originator(GetUniqueId());
  const SConnectionRange connections = GetConnectionRange(skSE_DeflectedAttackType, skAttackTypeCriteria);
  SConnectionRange::const_iterator connection = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; connection != end; ++connection) {
    if (static_cast< const SLdrAttackTypeEventCriteria& >(*connection->mCriteria).x8_ == damage.GetWeaponType()) {
      QueueScriptMessagesForConnection(mgr, *connection, rstl::rc_ptr< const SLdrActionPayload >(), originator);
    }
  }
}

void CHealthGOC::ProcessAndNotifyDamage(CStateManager& mgr, const NDamageUtil::SDamageParameters& parms,
                                        const CDamageInfo& damage, CDamageResult& result) {
  if (!IsActive() || (damage.RespectsVulnerability() && !mVulnerability.IsHurtBy(damage))) {
    return;
  }
  const float before = mHealth;
  float health = 0.f;
  if (!damage.HasX8Bits()) {
    float amount = 0.f;
    if (damage.RespectsVulnerability()) {
      amount = mVulnerability.GetDamageAmount(damage);
    } else {
      for (const float each : damage.GetDamageAmount()) {
        amount += each;
      }
    }
    health = CMath::FastMax(0.f, mHealth - amount);
  }
  if (parms.mKind == NDamageUtil::SDamageParameters::kK_Blocker) {
    result.mTargetId = GetEntityUniqueId();
    result.mResult = health <= 0.f && before > 0.f ? CDamageResult::kR_NowDead : CDamageResult::kR_Damaged;
    result.mDamage = before - health;
    return;
  }
  if (!mInvulnerable) {
    SetCurrentHealth(mgr, health);
  }
  QueueScriptMsgs(skSE_Damaged, mgr);
  NScriptMsg::SOriginator source(parms.mOriginatorId);
  source.mTransform = damage.GetTransform();
  QueueScriptMsgs(skSE_DamagedByOriginator, mgr, source);
  if (damage.GetDamageTypes().GetBits() == 1) {
    QueueScriptMsgs(skSE_DamagedByType0Only, mgr);
  } else {
    if (damage.GetDamageTypes().Has(NDamageType::kDT_Unknown1)) {
      QueueScriptMsgs(skSE_DamagedByType1, mgr);
    }
    if (damage.GetDamageTypes().Has(NDamageType::kDT_Unknown2)) {
      QueueScriptMsgs(skSE_DamagedByType2, mgr);
    }
    if (damage.GetDamageTypes().Has(NDamageType::kDT_Unknown3)) {
      QueueScriptMsgs(skSE_DamagedByType3, mgr);
    }
  }
  const NScriptMsg::SOriginator originator(GetUniqueId());
  const SConnectionRange connections = GetConnectionRange(skSE_DamagedByAttackType, skAttackTypeCriteria);
  SConnectionRange::const_iterator connection = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; connection != end; ++connection) {
    if (static_cast< const SLdrAttackTypeEventCriteria& >(*connection->mCriteria).x8_ == damage.GetWeaponType()) {
      QueueScriptMessagesForConnection(mgr, *connection, rstl::rc_ptr< const SLdrActionPayload >(), originator);
    }
  }
  CDamageResult::EResult kind = CDamageResult::kR_Damaged;
  if (before > 0.f && mHealth <= 0.f) {
    QueueScriptMsgs(skSE_Killed, mgr);
    QueueScriptMsgs(skSE_KilledByOriginator, mgr, NScriptMsg::SOriginator(parms.mOriginatorId));
    if (Properties< SLdrHealth >().xad_) {
      QueueScriptMsgToGameObject(skSA_DeactivateGameObject, rstl::rc_ptr< const SLdrActionPayload >());
    }
    kind = CDamageResult::kR_NowDead;
  }
  const float change = before - mHealth;
  result.mTargetId = GetEntityUniqueId();
  result.mResult = kind;
  result.mDamage = change;
}

COMPONENT_CONSTRUCT(CHealthGOC)
COMPONENT_SIZE(CHealthGOC)
