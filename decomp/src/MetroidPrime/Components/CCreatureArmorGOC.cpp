#include "MetroidPrime/Components/CCreatureArmorGOC.hpp"

#include "Kyoto/Animation/CAnimNotify.hpp"
#include "Kyoto/CStringCRC32.hpp"
#include "Kyoto/FileSystem/NGameFile.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CAnimationUserEventRouter.hpp"
#include "MetroidPrime/CContactResult.hpp"
#include "MetroidPrime/CDamageDescriptor.hpp"
#include "MetroidPrime/CDamageInfo.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureHealthGOC.hpp"
#include "MetroidPrime/Components/CCreatureRulesGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CTakeDamageGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NDamageType.hpp"
#include "MetroidPrime/NDamageUtil.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureArmor.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueEventCriteria.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/CRenderCharacterModel.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserve_more.hpp"

static const NScriptMsg::EScriptEvent skSE_ArmorDamaged = {0xd2dc9a6f};
static const NScriptMsg::EScriptEvent skSE_ArmorDestroyed = {0x670c316f};
static const NScriptMsg::EScriptEvent skSE_ArmorRestored = {0xa9f5d1ee};
static const NScriptMsg::EScriptEvent skSE_ArmorDamagedByAttackType = {0x6d64c1ae};
static const NScriptMsg::EScriptEvent skSE_ArmorNotDamaged = {0xb005125c};
static const ETypedefInterfaceType skDataEnumCriteria = ETypedefInterfaceType(0xa62a133d);
static const int kUE_DestroyArmor = 0x4f38;
static const int kUE_RestoreArmor = 0x4f39;
// The contact types that damage armor, that destroy it at once, and that don't get through it.
static const ulong skArmorDamageTypes = 0x140000000;
static const ulong skArmorDestroyedType = 0x100000000;
static const ulong skNotDamagedType = 0x8000;

inline void CCreatureArmorGOC::HideArmor(CStateManager& mgr) {
  const CStringCRC32 name = CStringCRC32::CreateFromString(Properties< SLdrCreatureArmor >().x8_.data());
  CAnimationControllerGOC* const animation =
      const_cast< CAnimationControllerGOC* >(GetAnimationControllerComponent(mgr));
  if (CRenderCharacterModel* const model = animation->RenderMethod()->AsRenderCharacterModel()) {
    model->SelectModelByNameHashCRC(name.GetValue());
    animation->SetRestoreSkinOnReset(true);
  }
}

COMPONENT_CASTS_SOURCE(CCreatureArmorGOC, 0x1f969d66)

COMPONENT_TYPE_SOURCE(CCreatureArmorGOC, 0x1f969d66)

void CCreatureArmorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreatureArmorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreatureArmorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x5f310478:
    OnAction_DestroyArmor(mgr, msg);
    break;
  case 0xb82aa680:
    OnAction_DestroyArmorNoReaction(mgr, msg);
    break;
  case 0xa752bae:
    OnAction_RestoreArmor(mgr, msg);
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
  }
}

void CCreatureArmorGOC::OnAction_DestroyArmor(CStateManager& mgr, const CScriptMsg& msg) {
  DestroyArmor(mgr);
}

void CCreatureArmorGOC::OnAction_DestroyArmorNoReaction(CStateManager& mgr, const CScriptMsg& msg) {
  mArmor = 0.f;
  mHitSeverity = 4;
  mReactToArmorDamage = false;
  HideArmor(mgr);
}

void CCreatureArmorGOC::OnAction_RestoreArmor(CStateManager& mgr, const CScriptMsg& msg) {
  RestoreArmor(mgr);
}

CCreatureArmorGOC::CCreatureArmorGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mDamageVulnerability(Properties< SLdrCreatureArmor >().mDamageVulnerability)
, mArmor(float(Properties< SLdrCreatureArmor >().x98_))
, mAnimationControllerId(kInvalidUniqueId)
, mCreatureRulesId(kInvalidUniqueId)
, mCreatureHealthId(kInvalidUniqueId)
, mHitSeverity(1)
, mHealthDamagePrevented(0.f)
, mReactToArmorDamage(true) {}

CCreatureArmorGOC::~CCreatureArmorGOC() {}

void CCreatureArmorGOC::DestroyArmor(CStateManager& mgr) {
  mArmor = 0.f;
  mHitSeverity = 4;
  QueueScriptMsgs(skSE_ArmorDestroyed, mgr);
  const CContactResult contact(CDamageInfo(), TContactTypes(0xc0000000), kInvalidUniqueId, kInvalidUniqueId);
  const_cast< CCreatureRulesGOC* >(GetCreatureRulesComponent(mgr))->AddContactResult(contact);
}

void CCreatureArmorGOC::SetArmorVisibility(CStateManager& mgr, bool visible) {
  if (visible) {
    CAnimationControllerGOC* const animation =
        const_cast< CAnimationControllerGOC* >(GetAnimationControllerComponent(mgr));
    if (CRenderCharacterModel* const model = animation->RenderMethod()->AsRenderCharacterModel()) {
      model->RestoreDefaultModel();
      animation->SetRestoreSkinOnReset(false);
    }
  } else {
    HideArmor(mgr);
  }
}

void CCreatureArmorGOC::RestoreArmor(CStateManager& mgr) {
  mArmor = float(Properties< SLdrCreatureArmor >().x98_);
  mHitSeverity = 1;
  mReactToArmorDamage = true;
  const_cast< CAnimationControllerGOC* >(GetAnimationControllerComponent(mgr))->RestoreDefaultSkin();
  QueueScriptMsgs(skSE_ArmorRestored, mgr);
}

void CCreatureArmorGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  RestoreArmor(mgr);
  mHealthDamagePrevented = 0.f;
}

const bool CCreatureArmorGOC::IsHurtBy(const CDamageDescriptor& damage) const {
  return mDamageVulnerability.IsHurtBy(damage);
}

CDamageResult CCreatureArmorGOC::GetDamageResult(const CStateManager& mgr, const CDamageInfo& damage) const {
  CDamageResult result = {GetEntityUniqueId(), CDamageResult::kR_None, 0.f};
  if (0.f < mArmor) {
    if (mDamageVulnerability.IsHurtBy(damage)) {
      const float amount =
          CMath::FastMin(mArmor, NDamageUtil::GetTotalDamage(mDamageVulnerability.GetDamageTypeAmount(damage)));
      result = CDamageResult{GetEntityUniqueId(), CDamageResult::kR_Damaged, amount};
    }
  } else {
    result = GetCreatureHealthComponent(mgr)->GetDamageResult(mgr, damage, rstl::optional_object< CDamageResult >());
  }
  return result;
}

const CCreatureHealthGOC* CCreatureArmorGOC::GetCreatureHealthComponent(const CStateManager& mgr) const {
  return CCreatureHealthGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mCreatureHealthId));
}

void CCreatureArmorGOC::OnDamageResult(CStateManager& mgr, const TUniqueId attacker, const CDamageInfo& damage,
                                       const CDamageResult& result) {
  if (0.f < mArmor && result.mResult == CDamageResult::EResult(1)) {
    QueueScriptMsgs(skSE_ArmorNotDamaged, mgr);
  }
}

void CCreatureArmorGOC::ApplyContactDamage(CStateManager& mgr, const CContactResult& contact) {
  if (!(0.f < mArmor)) {
    return;
  }
  if ((contact.GetTypes().GetBits() & skArmorDamageTypes) != 0) {
    const NDamageType::TDamageAmount amounts = mDamageVulnerability.GetDamageTypeAmount(contact.mDamageInfo);
    if ((contact.GetTypes().GetBits() & skArmorDestroyedType) != 0) {
      mArmor = 0.f;
    } else {
      mArmor -= CMath::FastMin(mArmor, NDamageUtil::GetTotalDamage(amounts));
    }
    mHitSeverity = mArmor > 0.f ? 2 : 3;
    for (const TArmorDamagedCallback callback : mArmorDamagedCallbacks) {
      callback(mgr, amounts, mArmor, contact.mDamageInfo.GetOriginatorId(), contact.mDamageInfo, kInvalidUniqueId);
    }
    QueueScriptMsgs(mArmor > 0.f ? skSE_ArmorDamaged : skSE_ArmorDestroyed, mgr);
    {
      const SConnectionRange connections = GetConnectionRange(skSE_ArmorDamagedByAttackType, skDataEnumCriteria);
      SConnectionRange::const_iterator connection = connections.begin();
      const SConnectionRange::const_iterator end = connections.end();
      for (; connection != end; ++connection) {
        if (static_cast< const SLdrDataEnumValueEventCriteria& >(*connection->mCriteria).x8_ ==
            contact.mDamageInfo.GetWeaponType()) {
          QueueScriptMessagesForConnection(mgr, *connection, rstl::rc_ptr< const SLdrActionPayload >(),
                                           NScriptMsg::SOriginator(GetUniqueId()));
        }
      }
    }
    const CDamageResult prevented = GetCreatureHealthComponent(mgr)->GetDamageResult(
        mgr, contact.mDamageInfo, rstl::optional_object< CDamageResult >());
    if (0.f < prevented.mDamage) {
      mHealthDamagePrevented += prevented.mDamage;
    }
  } else if ((contact.GetTypes().GetBits() & skNotDamagedType) != 0) {
    QueueScriptMsgs(skSE_ArmorNotDamaged, mgr);
  }
}

bool CCreatureArmorGOC::DamageWillDestroyArmor(const CDamageInfo& damage) const {
  return 0.f < mArmor && mArmor <= NDamageUtil::GetTotalDamage(mDamageVulnerability.GetDamageTypeAmount(damage));
}

void CCreatureArmorGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("ArmorExists"), {this, &CCreatureArmorGOC::ArmorExists}},
      {FSM_NAME("ShouldReactToArmorDamage"), {this, &CCreatureArmorGOC::ShouldReactToArmorDamage}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("DisableArmorReaction"), {this, &CCreatureArmorGOC::DisableArmorReaction}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
}

bool CCreatureArmorGOC::ArmorExists(CStateManager& mgr, const CFSMProperties& properties) const {
  return 0.f < mArmor;
}

bool CCreatureArmorGOC::ShouldReactToArmorDamage(CStateManager& mgr, const CFSMProperties& properties) const {
  return mReactToArmorDamage;
}

void CCreatureArmorGOC::DisableArmorReaction(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  mReactToArmorDamage = false;
}

void CCreatureArmorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (!CacheRequiredComponents()) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  const_cast< CCreatureHealthGOC* >(GetCreatureHealthComponent(mgr))
      ->ConnectIsHurtByFunctorToDamageHook({this, &CCreatureArmorGOC::IsHurtBy});
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, *EntityGOC(), kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureArmorGOC::ConnectFSM}, CFSMControllerGOC::EConnectFSMPriority(1));
  }
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureArmorGOC::Reset});
  }
  if (CTakeDamageGOC* const takeDamage = FindComponent< CTakeDamageGOC >(mgr, *EntityGOC(), kGOC_TakeDamage)) {
    takeDamage->ConnectDamaged({this, &CCreatureArmorGOC::OnDamageResult});
  }
  AddAnimationUserEventHandlers(mgr);
}

bool CCreatureArmorGOC::CacheRequiredComponents() {
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
  mCreatureRulesId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureRules));
  mCreatureHealthId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureHealth));
  return mAnimationControllerId != kInvalidUniqueId && mCreatureRulesId != kInvalidUniqueId &&
         mCreatureHealthId != kInvalidUniqueId;
}

void CCreatureArmorGOC::AddAnimationUserEventHandlers(CStateManager& mgr) {
  CAnimationUserEventRouter& router =
      const_cast< CAnimationControllerGOC* >(GetAnimationControllerComponent(mgr))->UserEventRouter();
  router.AddHandler(kUE_DestroyArmor, {this, &CCreatureArmorGOC::HandleDestroyArmor});
  router.AddHandler(kUE_RestoreArmor, {this, &CCreatureArmorGOC::HandleRestoreArmor});
}

void CCreatureArmorGOC::ConnectArmorDamaged(const TArmorDamagedCallback& callback) {
  rstl::reserve_more(mArmorDamagedCallbacks, 1);
  mArmorDamagedCallbacks.push_back(callback);
}

void CCreatureArmorGOC::HandleDestroyArmor(CStateManager& mgr, const CAnimUserNotify& notify) {
  DestroyArmor(mgr);
}

void CCreatureArmorGOC::HandleRestoreArmor(CStateManager& mgr, const CAnimUserNotify& notify) {
  RestoreArmor(mgr);
}

const CAnimationControllerGOC* CCreatureArmorGOC::GetAnimationControllerComponent(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId));
}

const CCreatureRulesGOC* CCreatureArmorGOC::GetCreatureRulesComponent(const CStateManager& mgr) const {
  return CCreatureRulesGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mCreatureRulesId));
}

COMPONENT_CONSTRUCT(CCreatureArmorGOC)
COMPONENT_SIZE(CCreatureArmorGOC)
