#include "MetroidPrime/Components/CAttackManagerGOC.hpp"

#include "Kyoto/CRandom16.hpp"
#include "MetroidPrime/CAttackEncounter.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAiTargetGOC.hpp"
#include "MetroidPrime/Components/CCreatureDeployActionBehaviorGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/GameObjectSmallLists.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAttackManager.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMinMaxRealActionPayload.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/optional_object.hpp"

enum EAttackManagerTargetType { // the names are guesses
  kTT_TargetTypes,
  kTT_LinkedTarget,
};

static const NScriptMsg::EScriptLink skSL_Target = {0xffe34d6f};
static const NScriptMsg::EScriptLink skSL_NextManager = {0xf067576};
static const NScriptMsg::EScriptAction skSA_Activate = {'ACTV'};
static const NScriptMsg::EScriptEvent skSE_EncounterBegin = {0x27f843d5};
static const NScriptMsg::EScriptEvent skSE_EncounterEnd = {0x4162ec2};

COMPONENT_CASTS_SOURCE(CAttackManagerGOC, 0x3da7da05)

COMPONENT_TYPE_SOURCE(CAttackManagerGOC, 0x3da7da05)

COMPONENT_INTERFACE_SOURCE(CAttackManagerGOC, 0x3da7da05)

void CAttackManagerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x104b13e7:
    OnAction_Reset(mgr, msg);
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
  case 0x8fddfdb7:
    OnAction_SetTokenDistributionTimeDelay(mgr, msg, PayloadOf< SLdrMinMaxRealActionPayload >(msg));
    break;
  case 0xb4ea7625:
    OnAction_SelectTokenSet(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  }
}

COMPONENT_CONSTRUCT(CAttackManagerGOC)
COMPONENT_SIZE(CAttackManagerGOC)

CAttackManagerGOC::CAttackManagerGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mBeforeThinkSlot(this, &CAttackManagerGOC::BeforeThink)
, mAfterThinkSlot(this, &CAttackManagerGOC::AfterThink)
, mTokenSet(0)
, mTarget(kInvalidUniqueId) {
  mEncounters.reserve(1);
  const SLdrAttackManager& properties = GetProperties();
  mScoringCriteria.reserve(properties.xe8_.size());
  for (const rstl::rc_ptr< SLdrIAttackManagerScoringCriterion >& criterion : properties.xe8_) {
    mScoringCriteria.push_back(rstl::rc_ptr< IAttackManagerScoringCriterion >(
        IAttackManagerScoringCriterion::BuildFromScriptData(criterion).release()));
  }
}

CAttackManagerGOC::~CAttackManagerGOC() {}

void CAttackManagerGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  SetTokenDistributionTime(GetProperties().mMinMaxDouble);
}

void CAttackManagerGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  const bool active = IsReallyActive();
  EntityGOC()->GetArea()->BeforeThink().Connect(mBeforeThinkSlot);
  mBeforeThinkSlot.SetActive(active);
  EntityGOC()->GetArea()->AfterThink().Connect(mAfterThinkSlot);
  mAfterThinkSlot.SetActive(active);
}

void CAttackManagerGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (int(GetProperties().mAttackManagerTargetType) == kTT_LinkedTarget) {
    if (const CEntityGOC* const target =
            NGOCUtils::GetRepresentativeEntity(FindLinkedObject(mgr.ObjectManager(), skSL_Target), mgr)) {
      mTarget = target->GetUniqueId();
    }
  }
  if (IsReallyActive()) {
    EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_AttackManagers)->AddObject(mgr.ObjectManager(), *this, false);
  }
}

void CAttackManagerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg&) {
  const bool active = IsReallyActive();
  mBeforeThinkSlot.SetActive(active);
  mAfterThinkSlot.SetActive(active);
  IGameObjectSmallList* const managers = EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_AttackManagers);
  if (active) {
    managers->UpdateObjectInList(mgr.ObjectManager(), *this, NGameObjectList::EUpdate(1));
  } else {
    managers->RemoveObject(*this);
    NotifyUsersOfDeactivation(mgr);
    Reset(mgr);
  }
}

void CAttackManagerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg&) {
  mBeforeThinkSlot.Disconnect();
  mAfterThinkSlot.Disconnect();
  if (IGameObjectSmallList* const managers = EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_AttackManagers)) {
    managers->RemoveObject(*this);
  }
  for (const rstl::ncrc_ptr< CAttackEncounter >& encounter : mEncounters) {
    if (encounter) {
      if (const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(TAreaId(encounter->GetAreaId()))) {
        area->RemoveStateNotificationCallback(
            CGameArea::TStateCallback(this, &CAttackManagerGOC::AreaStateChangedCallback));
      }
    }
  }
}

void CAttackManagerGOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg&) {
  Reset(mgr);
}

void CAttackManagerGOC::OnAction_SelectTokenSet(CStateManager&, const CScriptMsg&,
                                                const SLdrDataEnumValueActionPayload& payload) {
  uint index = 0;
  for (const SLdrCreatureActionTokenSetArray& set : GetProperties().x110_) {
    if (set.x0_ == payload.mValue) {
      mTokenSet = index;
      return;
    }
    ++index;
  }
}

void CAttackManagerGOC::OnAction_SetTokenDistributionTimeDelay(CStateManager&, const CScriptMsg&,
                                                               const SLdrMinMaxRealActionPayload& payload) {
  SetTokenDistributionTime(payload.mMinMaxDouble);
}

void CAttackManagerGOC::BeforeThink(CStateManager& mgr, float dt) {
  for (rstl::ncrc_ptr< CAttackEncounter > encounter : mEncounters) {
    encounter->Update(mgr, dt);
  }
}

void CAttackManagerGOC::AfterThink(CStateManager& mgr, float dt) {
  for (const rstl::ncrc_ptr< CAttackEncounter >& encounter : mEncounters) {
    encounter->UpdateActiveStatus(mgr, dt);
  }
  const auto isOver = [](const rstl::ncrc_ptr< CAttackEncounter >& encounter) { return !encounter->IsActive(); };
  mEncounters.erase(rstl::remove_if(mEncounters.begin(), mEncounters.end(), isOver), mEncounters.end());
}

void CAttackManagerGOC::AreaStateChangedCallback(CStateManager&, CGameArea& area, NGameArea::EAreaStateChange change) {
  if (change == 3) {
    ForceDeactivateEncounter(area.GetId());
  }
}

void CAttackManagerGOC::ForceDeactivateEncounter(TAreaId area) {
  for (rstl::ncrc_ptr< CAttackEncounter > encounter : mEncounters) {
    encounter->ForceInactive(area);
  }
}

void CAttackManagerGOC::NotifyUsersOfDeactivation(CStateManager& mgr) {
  TUniqueId next = kInvalidUniqueId;
  if (CGameObjectComponent* const manager = mgr.ObjectManager().ComponentById(
          FindLinkedComponent(mgr.ObjectManager(), skSL_NextManager, EComponentInterfaceType(0x3da7da05)))) {
    if (manager->GetComponentType() == EGOComponentType(0x3da7da05)) {
      next = manager->GetUniqueId();
      QueueScriptMsg(CScriptMsg::Create(skSA_Activate, GetUniqueId(), manager->GetEntityUniqueId(),
                                        rstl::rc_ptr< const SLdrActionPayload >(), NScriptMsg::skNoEvent));
    }
  }
  mDeactivated.Send(mgr, next);
}

void CAttackManagerGOC::Reset(CStateManager& mgr) {
  mTokenSet = 0;
  SetTokenDistributionTime(GetProperties().mMinMaxDouble);
  for (rstl::ncrc_ptr< CAttackEncounter > encounter : mEncounters) {
    encounter->Reset(mgr);
  }
}

void CAttackManagerGOC::ResetForArea(CStateManager& mgr, TAreaId area) {
  if (const rstl::ncrc_ptr< CAttackEncounter > encounter = GetEncounterForArea(area)) {
    encounter->Reset(mgr);
  }
}

rstl::ncrc_ptr< CAttackEncounter > CAttackManagerGOC::GetEncounterForArea(TAreaId area) const {
  for (const rstl::ncrc_ptr< CAttackEncounter >& encounter : mEncounters) {
    if (encounter->GetAreaId() == area) {
      return encounter;
    }
  }
  return rstl::ncrc_ptr< CAttackEncounter >();
}

rstl::ncrc_ptr< CAttackEncounter > CAttackManagerGOC::GetOrCreateEncounterForArea(CStateManager& mgr, TAreaId area) {
  if (const rstl::ncrc_ptr< CAttackEncounter > known = GetEncounterForArea(area)) {
    return known;
  }
  MakeRoomForOne(mEncounters);
  const rstl::ncrc_ptr< CAttackEncounter > encounter = rstl::make_ncrc_ptr< CAttackEncounter >(*this, area);
  mEncounters.push_back(encounter);
  OnEncounterBegin(mgr, area);
  return encounter;
}

void CAttackManagerGOC::OnEncounterBegin(CStateManager& mgr, TAreaId id) {
  QueueScriptMsgs(skSE_EncounterBegin, mgr);
  if (const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(id)) {
    area->AddStateNotificationCallback(
        CGameArea::TStateCallback(this, &CAttackManagerGOC::AreaStateChangedCallback));
  }
}

void CAttackManagerGOC::OnEncounterEnd(CStateManager& mgr, TAreaId id) {
  QueueScriptMsgs(skSE_EncounterEnd, mgr);
  if (const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(id)) {
    area->RemoveStateNotificationCallback(
        CGameArea::TStateCallback(this, &CAttackManagerGOC::AreaStateChangedCallback));
  }
}

TUniqueId CAttackManagerGOC::FindBestAttackManager(CStateManager& mgr, const CEntityGOC& attacker, const CEntityGOC& target,
                                                   TAreaId id) {
  if (kInvalidAreaUniqueId == id) {
    return kInvalidUniqueId;
  }
  TUniqueId manager = FindBestAttackManagerInArea(mgr, attacker, target, id);
  if (kInvalidUniqueId == manager) {
    if (const rstl::ncrc_ptr< const CGameArea > area = mgr.AreaManager()->GetArea(id)) {
      if (const CGameArea* const parent = area->GetParentArea(mgr)) {
        manager = FindBestAttackManager(mgr, attacker, target, parent->GetId());
      }
    }
  }
  return manager;
}

TUniqueId CAttackManagerGOC::FindBestAttackManagerInArea(CStateManager& mgr, const CEntityGOC& attacker,
                                                         const CEntityGOC& target, TAreaId id) {
  const rstl::ncrc_ptr< const CGameArea > area = mgr.AreaManager()->GetArea(id);
  if (const TAttackManagerList* const managers =
          static_cast< const TAttackManagerList* >(area->GetGameObjectSmallList(NGameObjectList::kSL_AttackManagers))) {
    bool hasOwn = false;
    for (const CAttackManagerGOC* manager = managers->GetObjects().first(); manager != nullptr;
         manager = manager->mLinkAttackManager.mNext) {
      if (int(manager->GetProperties().mAttackManagerTargetType) == kTT_LinkedTarget && target.IsReallyActive() &&
          target.GetUniqueId() == manager->mTarget) {
        if (manager->IsAttackerEligible(mgr, attacker)) {
          return manager->GetUniqueId();
        }
        hasOwn = true;
      }
    }
    if (hasOwn) {
      // The others are not for a target with a manager of its own.
      return kInvalidUniqueId;
    }
    for (const CAttackManagerGOC* manager = managers->GetObjects().first(); manager != nullptr;
         manager = manager->mLinkAttackManager.mNext) {
      if (int(manager->GetProperties().mAttackManagerTargetType) != kTT_LinkedTarget &&
          manager->IsAttackerEligible(mgr, attacker) && manager->IsTargetEligible(mgr, target)) {
        return manager->GetUniqueId();
      }
    }
  }
  return kInvalidUniqueId;
}

bool CAttackManagerGOC::IsTargetEligible(CStateManager& mgr, const CEntityGOC& target) const {
  if (!target.IsReallyActive()) {
    return false;
  }
  const SLdrAttackManager& properties = GetProperties();
  switch (int(properties.mAttackManagerTargetType)) {
  case kTT_LinkedTarget:
    return target.GetUniqueId() == mTarget;
  case kTT_TargetTypes: {
    const TUniqueId id = target.GetFirstComponentByComponentType(EGOComponentType(0x9e20d0af));
    if (kInvalidUniqueId != id) {
      if (const CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(id)) {
        return static_cast< const CAiTargetGOC* >(component)->GetTargetTypes().AnyMatchingSetBits(properties.x70_);
      }
    }
    return false;
  }
  default:
    return false;
  }
}

bool CAttackManagerGOC::IsAttackerEligible(CStateManager& mgr, const CEntityGOC& attacker) const {
  if (!attacker.IsReallyActive()) {
    return false;
  }
  rstl::optional_object< CDataEnumBitField > types;
  CDataEnumValue faction = CDataEnumValue::Invalid();
  if (const CCreatureDeployActionBehaviorGOC* const behavior =
          FindComponent< CCreatureDeployActionBehaviorGOC >(mgr, attacker, 0x949e5bbe)) {
    types = behavior->GetProperties().x40_;
    faction = behavior->GetProperties().xa8_;
  }
  const SLdrAttackManager& properties = GetProperties();
  if ((properties.xd8_.IsValid() || faction.IsValid()) && !(properties.xd8_ == faction)) {
    return false;
  }
  return !types.valid() || properties.x8_.AnyMatchingSetBits(*types);
}

void CAttackManagerGOC::RequestToken(CStateManager& mgr, const NCreatureAction::SActionTokenRequest& request) {
  GetOrCreateEncounterForArea(mgr, request.mArea)->RequestToken(request);
}

void CAttackManagerGOC::CancelRequest(const NCreatureAction::SActionTokenRequester& requester) {
  if (const rstl::ncrc_ptr< CAttackEncounter > encounter = GetEncounterForArea(requester.mArea)) {
    encounter->RemoveRequest(requester.mCreature, requester.mToken);
  }
}

bool CAttackManagerGOC::RequestExists(const NCreatureAction::SActionTokenRequester& requester) const {
  if (const rstl::ncrc_ptr< CAttackEncounter > encounter = GetEncounterForArea(requester.mArea)) {
    return encounter->RequestExists(requester.mCreature, requester.mToken);
  }
  return false;
}

void CAttackManagerGOC::ReleaseToken(TAreaId area, int token) {
  if (IsReallyActive()) {
    if (const rstl::ncrc_ptr< CAttackEncounter > encounter = GetEncounterForArea(area)) {
      encounter->ReleaseToken(token);
    }
  }
}

const CDataEnumValue& CAttackManagerGOC::GetTokenType(TAreaId area, int token) const {
  if (const rstl::ncrc_ptr< CAttackEncounter > encounter = GetEncounterForArea(area)) {
    return encounter->GetTokenType(token);
  }
  return CDataEnumValue::Invalid();
}

bool CAttackManagerGOC::IsTokenAvailable(NCreatureAction::SActionTokenQuery query) const {
  return GetNumAvailableTokens(query) != 0;
}

int CAttackManagerGOC::GetNumAvailableTokens(const NCreatureAction::SActionTokenQuery& query) const {
  if (const rstl::ncrc_ptr< CAttackEncounter > encounter = GetEncounterForArea(query.mArea)) {
    return encounter->GetNumAvailableTokens(query.mToken);
  }
  return GetNumAvailableTokens(query.mToken);
}

int CAttackManagerGOC::GetNumAvailableTokens(const CDataEnumValue& token) const {
  int count = 0; // the last one counts
  for (const SLdrCreatureActionTokenSet& tokens : GetTokenScriptDataArray().x8_) {
    if (tokens.mCreatureActionToken.x0_ == token) {
      count = tokens.x10_;
    }
  }
  return count;
}

const SLdrCreatureActionTokenSetArray& CAttackManagerGOC::GetTokenScriptDataArray() const {
  return GetProperties().x110_[mTokenSet];
}

const SLdrCreatureActionToken& CAttackManagerGOC::GetTokenScriptData(const NCreatureAction::SActionToken& token) {
  return GetProperties().x110_[token.mSet].x8_[token.mIndex].mCreatureActionToken;
}
