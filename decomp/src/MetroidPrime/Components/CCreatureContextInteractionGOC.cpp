#include "MetroidPrime/Components/CCreatureContextInteractionGOC.hpp"

#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CCreatureAccess.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/Components/CCreatureContextInteractionBehaviorGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/IGameObjectSmallList.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NCreatureConditionUtils.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContextInteractionStateEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContextInteractionStatePayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureContextInteraction.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/STypedefInterfaceProperties.hpp"
#include "rstl/reserve_more.hpp"

static const NScriptMsg::EScriptEvent skInteractionStateChanged = {0xc3c4dbfe}; // the names of the events are guesses
static const NScriptMsg::EScriptEvent skPartStarted = {0x01792c00};

static CCreatureContextInteractionGOC* InteractionOf(const CStateManager& mgr, const CEntityGOC& entity) {
  const TUniqueId id = entity.GetFirstComponentByInterfaceType(
      mgr.GetObjectManager(), EComponentInterfaceType(kGOC_CreatureContextInteraction));
  return static_cast< CCreatureContextInteractionGOC* >(
      const_cast< CGameObjectComponent* >(mgr.GetObjectManager().GetComponentById(id)));
}

// Its name comes when it is needed.
static inline CFSMHotSwapInfo SubFlowOf(const CObjectId& machine, const CObjectId& area) {
  return CFSMHotSwapInfo(rstl::string_l(""), machine, area);
}

static void HotSwapSubFlow(CStateManager& mgr, const CEntityGOC& entity, CFSMHotSwapInfo& subFlow,
                           const TSLdrVector< SLdrFSMVariableOverride >& overrides) {
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, entity, kGOC_FSMController)) {
    if (const CCreatureContextInteractionBehaviorGOC* const behavior =
            FindComponent< CCreatureContextInteractionBehaviorGOC >(mgr, entity,
                                                                    kGOC_CreatureContextInteractionBehavior)) {
      subFlow.SetSubFlow(behavior->GetProperties().x20_);
      subFlow.ForceHotSwapSubflow(mgr, *controller);
      controller->Controller().ApplyVariableOverrides(overrides);
    }
  }
}

COMPONENT_CASTS_SOURCE(CCreatureContextInteractionGOC, 0x931b692f)

COMPONENT_TYPE_SOURCE(CCreatureContextInteractionGOC, 0x931b692f)

COMPONENT_INTERFACE_SOURCE(CCreatureContextInteractionGOC, 0x931b692f)

void CCreatureContextInteractionGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x13e67ba2:
    OnAction_RequestInteractionPart(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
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
  case 0x565b8be0:
    OnAction_RequestEndContextInteraction(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0xd7504652:
    OnAction_SetInteractionPart(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0xfbf52c3f:
    OnAction_SetInteractionState(mgr, msg, PayloadOf< SLdrContextInteractionStatePayload >(msg));
    break;
  }
}

void CCreatureContextInteractionGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CCreatureContextInteractionGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_CreatureContextInteractions)->RemoveObject(*this);
  mThinkSlot.Disconnect();
}

void CCreatureContextInteractionGOC::OnAction_SetInteractionState(CStateManager& mgr, const CScriptMsg& msg,
                                                                  const SLdrContextInteractionStatePayload& payload) {
  SetInteractionState(mgr, NContextInteraction::EInteractionState(payload.mContextInteractionState));
}

void CCreatureContextInteractionGOC::OnAction_RequestEndContextInteraction(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    return;
  }
  if (CCreatureContextInteractionBehaviorGOC* const behavior = SourceBehavior(mgr)) {
    behavior->RequestEnd();
  }
}

void CCreatureContextInteractionGOC::OnAction_RequestInteractionPart(CStateManager& mgr, const CScriptMsg& msg,
                                                                     const SLdrDataEnumValueActionPayload& payload) {
  if (!IsReallyActive()) {
    return;
  }
  if (CCreatureContextInteractionBehaviorGOC* const behavior = SourceBehavior(mgr)) {
    behavior->RequestPart(payload.mValue);
  }
}

void CCreatureContextInteractionGOC::OnAction_SetInteractionPart(CStateManager& mgr, const CScriptMsg& msg,
                                                                 const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    mPart = payload.mValue;
  }
}

CCreatureContextInteractionGOC::CCreatureContextInteractionGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(this, &CCreatureContextInteractionGOC::Think)
, mState(NContextInteraction::kIS_None)
, mIndex(-1)
, mPart(CDataEnumValue::Invalid())
, mSource(kInvalidUniqueId)
, mUsedUp(false) {}

void CCreatureContextInteractionGOC::Think(CStateManager& mgr, float dt) {
  if (mLast.valid()) {
    mLast->mTime += dt;
  }
}

CCreatureContextInteractionGOC::~CCreatureContextInteractionGOC() {}

void CCreatureContextInteractionGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mSourceSubFlows.reserve(Properties< SLdrCreatureContextInteraction >().x8_.size());
  mSubFlows.reserve(Properties< SLdrCreatureContextInteraction >().x8_.size());
  mStartConditions.reserve(Properties< SLdrCreatureContextInteraction >().x8_.size());
  mAbortConditions.reserve(Properties< SLdrCreatureContextInteraction >().x8_.size());
  for (const SLdrCreatureContextInteractionDefinition& definition :
       Properties< SLdrCreatureContextInteraction >().x8_) {
    mSourceSubFlows.push_back(SubFlowOf(definition.x60_, EntityGOC()->GetAreaAssetId()));
    mSubFlows.push_back(SubFlowOf(definition.xb0_, EntityGOC()->GetAreaAssetId()));
    mSourceSubFlows.back().LockFSMTokens();
    mSubFlows.back().LockFSMTokens();
    mStartConditions.push_back(
        ICreatureCondition::BuildFromScriptData(InterfaceOf< SLdrICreatureCondition >(definition.x28_)));
    mAbortConditions.push_back(
        ICreatureCondition::BuildFromScriptData(InterfaceOf< SLdrICreatureCondition >(definition.x38_)));
  }
}

void CCreatureContextInteractionGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  NCreatureConditionUtils::InitializeConditionList(mgr, *EntityGOC(), mStartConditions);
  NCreatureConditionUtils::InitializeConditionList(mgr, *EntityGOC(), mAbortConditions);
  if (IsReallyActive()) {
    EntityGOC()
        ->GetArea()
        ->GameObjectSmallList(NGameObjectList::kSL_CreatureContextInteractions)
        ->AddObject(mgr.ObjectManager(), *this, NGameObjectList::kU_AlsoRemove);
  }
}

void CCreatureContextInteractionGOC::SetFunctorsActive(CStateManager& mgr, bool active) {
  mThinkSlot.SetActive(active);
}

void CCreatureContextInteractionGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  SetFunctorsActive(mgr, active);
  if (active) {
    mUsedUp = false;
  }
  IGameObjectSmallList* const list =
      EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_CreatureContextInteractions);
  if (active) {
    list->UpdateObjectInList(mgr.ObjectManager(), *this, NGameObjectList::kU_OnlyAdd);
  } else {
    list->RemoveObject(*this);
  }
}

void CCreatureContextInteractionGOC::SetInteractionState(CStateManager& mgr,
                                                         NContextInteraction::EInteractionState state) {
  if (mState == state) {
    return;
  }
  mState = state;
  const SConnectionRange connections = GetConnectionRange(skInteractionStateChanged, ETypedefInterfaceType(0x322bfeb1));
  SConnectionRange::const_iterator connection = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; connection != end; ++connection) {
    if (int(static_cast< const SLdrContextInteractionStateEventCriteria& >(*connection->mCriteria)
                .mContextInteractionState) == state) {
      QueueScriptMessagesForConnection(mgr, *connection, rstl::rc_ptr< const SLdrActionPayload >(),
                                       OriginatorOf(*this));
    }
  }
}

void CCreatureContextInteractionGOC::StartPart(CStateManager& mgr, const CDataEnumValue& part) {
  mPart = part;
  const NScriptMsg::SOriginator originator(EntityGOC()->GetUniqueId());
  const SConnectionRange connections = GetConnectionRange(skPartStarted, ETypedefInterfaceType(-0x59d5ecc3));
  SConnectionRange::const_iterator connection = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; connection != end; ++connection) {
    if (static_cast< const SLdrDataEnumValueEventCriteria& >(*connection->mCriteria).x8_ == part) {
      QueueScriptMessagesForConnection(mgr, *connection, rstl::rc_ptr< const SLdrActionPayload >(), originator);
    }
  }
}

void CCreatureContextInteractionGOC::ConnectShouldDisableInteraction(
    const TShouldDisableInteractionCallback& callback) {
  rstl::reserve_more(mShouldDisableCallbacks, 1);
  mShouldDisableCallbacks.push_back(callback);
}

bool CCreatureContextInteractionGOC::AreCreatureInteractionsAllowed(const CStateManager& mgr,
                                                                    const CEntityGOC& source) const {
  if (mState != NContextInteraction::kIS_None || ShouldDisableInteraction(mgr)) {
    return false;
  }
  const CCreatureContextInteractionBehaviorGOC* const behavior =
      FindComponent< CCreatureContextInteractionBehaviorGOC >(mgr, *EntityGOC(),
                                                              kGOC_CreatureContextInteractionBehavior);
  return behavior == nullptr || behavior->ShouldAllowInteraction(mgr, source);
}

bool CCreatureContextInteractionGOC::ShouldAbortInteraction(const CStateManager& mgr) const {
  if (!IsReallyActive() || mState == NContextInteraction::kIS_None) {
    return true;
  }
  if (mIndex != -1) {
    if (const ICreatureCondition* const condition = mAbortConditions[mIndex].get()) {
      const CUseConditionTarget target(*EntityGOC());
      const CGameObjectComponent* const source = mgr.GetObjectManager().GetComponentById(mSource);
      if (source != nullptr && source->EntityGOC() != nullptr &&
          condition->Passes(mgr, CCreatureAccess(*source->EntityGOC()), &target)) {
        return true;
      }
    }
  }
  return ShouldDisableInteraction(mgr);
}

CEntityGOC* CCreatureContextInteractionGOC::GetInteractionSource(const CStateManager& mgr) const {
  const CGameObjectComponent* const source = mgr.GetObjectManager().GetComponentById(mSource);
  return source != nullptr ? source->EntityGOC() : nullptr;
}

void CCreatureContextInteractionGOC::StartInteraction(CStateManager& mgr, CEntityGOC& source, int index) {
  CEntityGOC* const entity = EntityGOC();
  if (CCreatureContextInteractionBehaviorGOC* const behavior = FindComponent< CCreatureContextInteractionBehaviorGOC >(
          mgr, *entity, kGOC_CreatureContextInteractionBehavior)) {
    behavior->StartContextInteraction(GetUniqueId(), index);
  }
  SetInteractionState(mgr, NContextInteraction::kIS_Synchronizing);
  mIndex = index;
  mSource = source.GetUniqueId();
  HotSwapInteractionSubFlows(mgr, source, entity, index);
}

void CCreatureContextInteractionGOC::HotSwapInteractionSubFlows(CStateManager& mgr, CEntityGOC& source,
                                                                CEntityGOC* entity, int index) {
  const SLdrCreatureContextInteractionDefinition& definition =
      Properties< SLdrCreatureContextInteraction >().x8_[index];
  if (entity != nullptr && definition.xf2_) {
    HotSwapSubFlow(mgr, *entity, mSubFlows[index], definition.xc0_);
  }
  if (definition.xf1_) {
    HotSwapSubFlow(mgr, source, mSourceSubFlows[index], definition.x70_);
  }
}

int CCreatureContextInteractionGOC::FindAllValidContextInteractions(
    CStateManager& mgr, const CEntityGOC& source, int priority,
    rstl::vector< NContextInteraction::SInteractionInfo >& found) const {
  if (!AreCreatureInteractionsAllowed(mgr, source)) {
    return priority;
  }
  const CUseConditionTarget target(*EntityGOC());
  for (int i = 0; i < int(Properties< SLdrCreatureContextInteraction >().x8_.size()); ++i) {
    const int own = int(Properties< SLdrCreatureContextInteraction >().x8_[i].xe8_);
    if (!EnoughTimeHasPassedSinceLastInteraction(mgr, source, i) || !AreFSMAssetsReady(i) || own < 0 ||
        own < priority) {
      continue;
    }
    const ICreatureCondition* const condition = mStartConditions[i].get();
    if (condition != nullptr && condition->Passes(mgr, CCreatureAccess(source), &target)) {
      if (priority < own) {
        found.clear();
      }
      MakeRoomForOne(found);
      found.push_back(NContextInteraction::SInteractionInfo(GetUniqueId(), i));
      priority = own;
    }
  }
  return priority;
}

bool CCreatureContextInteractionGOC::EnoughTimeHasPassedSinceLastInteraction(const CStateManager& mgr,
                                                                             const CEntityGOC& source,
                                                                             int index) const {
  const SLdrCreatureContextInteractionDefinition& definition =
      Properties< SLdrCreatureContextInteraction >().x8_[index];
  const bool same = mLast.valid() && mLast->mSource == GetUniqueId() && mLast->mIndex == index;
  const SLdrMinMaxDouble& pause = same ? definition.x20_ : definition.x18_;
  if (mLast.valid()) {
    CRandom16 random(mLast->mFrame);
    if (mLast->mTime < random.RangeF(pause.mMin, pause.mMax)) {
      return false;
    }
  }
  const CCreatureContextInteractionGOC* const other = InteractionOf(mgr, source);
  if (other != nullptr && other->mLast.valid()) {
    CRandom16 random(other->mLast->mFrame);
    if (other->mLast->mTime < random.RangeF(pause.mMin, pause.mMax)) {
      return false;
    }
  }
  return true;
}

bool CCreatureContextInteractionGOC::AreFSMAssetsReady(int index) const {
  const SLdrCreatureContextInteractionDefinition& definition =
      Properties< SLdrCreatureContextInteraction >().x8_[index];
  return (!definition.xf1_ || mSourceSubFlows[index].AreFSMTokensLoaded()) &&
         (!definition.xf2_ || mSubFlows[index].AreFSMTokensLoaded());
}

bool CCreatureContextInteractionGOC::IsValidContextInteraction(const CStateManager& mgr, const CEntityGOC& source,
                                                               int index) const {
  if (!EnoughTimeHasPassedSinceLastInteraction(mgr, source, index) || !AreFSMAssetsReady(index) ||
      int(Properties< SLdrCreatureContextInteraction >().x8_[index].xe8_) < 0) {
    return false;
  }
  const ICreatureCondition* const condition = mStartConditions[index].get();
  if (condition == nullptr) {
    return false;
  }
  const CUseConditionTarget target(*EntityGOC());
  return condition->Passes(mgr, CCreatureAccess(source), &target);
}

bool CCreatureContextInteractionGOC::ReadyToStartSynchronization(const CStateManager& mgr) const {
  const CCreatureContextInteractionBehaviorGOC* const behavior =
      FindComponent< CCreatureContextInteractionBehaviorGOC >(mgr, *EntityGOC(),
                                                              kGOC_CreatureContextInteractionBehavior);
  if (behavior == nullptr || !behavior->IsInteracting()) {
    return false;
  }
  const CGameObjectComponent* const source = mgr.GetObjectManager().GetComponentById(mSource);
  if (source == nullptr || source->EntityGOC() == nullptr) {
    return false;
  }
  const CCreatureContextInteractionBehaviorGOC* const other = FindComponent< CCreatureContextInteractionBehaviorGOC >(
      mgr, *source->EntityGOC(), kGOC_CreatureContextInteractionBehavior);
  return other != nullptr && other->IsInteracting();
}

CCreatureContextInteractionGOC*
CCreatureContextInteractionGOC::CreatureContextInteractionGOC(CStateManager& mgr, CEntityGOC& entity) const {
  return InteractionOf(mgr, entity);
}

const CCreatureContextInteractionGOC*
CCreatureContextInteractionGOC::GetCreatureContextInteractionGOC(const CStateManager& mgr,
                                                                 const CEntityGOC& entity) const {
  return InteractionOf(mgr, entity);
}

void CCreatureContextInteractionGOC::EndInteraction(CStateManager& mgr) {
  if (mState == NContextInteraction::kIS_None) {
    return;
  }
  const rstl::optional_object< SLastInteraction > last(SLastInteraction(GetUniqueId(), mIndex, mgr.GetFrameCount()));
  mLast = last;
  mPart = CDataEnumValue::Invalid();
  if (CCreatureContextInteractionBehaviorGOC* const behavior = FindComponent< CCreatureContextInteractionBehaviorGOC >(
          mgr, *EntityGOC(), kGOC_CreatureContextInteractionBehavior)) {
    behavior->EndContextInteraction();
  }
  if (CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(mSource)) {
    if (CEntityGOC* const source = component->EntityGOC()) {
      if (CCreatureContextInteractionBehaviorGOC* const behavior =
              FindComponent< CCreatureContextInteractionBehaviorGOC >(mgr, *source,
                                                                      kGOC_CreatureContextInteractionBehavior)) {
        behavior->EndContextInteraction();
      }
      if (CCreatureContextInteractionGOC* const other = InteractionOf(mgr, *source->EntityGOC())) {
        other->mLast = last;
      }
    }
  }
  SetInteractionState(mgr, NContextInteraction::kIS_None);
  mIndex = -1;
  mSource = kInvalidUniqueId;
}

CEntityGOC* CCreatureContextInteractionGOC::InteractionSource(CStateManager& mgr) const {
  const CGameObjectComponent* const source = mgr.GetObjectManager().GetComponentById(mSource);
  return source != nullptr ? source->EntityGOC() : nullptr;
}

bool CCreatureContextInteractionGOC::GetSynchronizationTransform(const CStateManager& mgr, CTransform4f& xf) const {
  const SLdrCreatureContextInteractionDefinition* const definition = Definition();
  if (definition == nullptr) {
    return false;
  }
  const CGameObjectComponent* const component =
      definition->xf0_ ? this : mgr.GetObjectManager().GetComponentById(mSource);
  if (component == nullptr || component->EntityGOC() == nullptr) {
    return false;
  }
  const CEntityGOC& entity = *component->EntityGOC();
  if (const CCreatureContextInteractionBehaviorGOC* const behavior =
          FindComponent< CCreatureContextInteractionBehaviorGOC >(mgr, entity,
                                                                  kGOC_CreatureContextInteractionBehavior)) {
    xf = behavior->GetTransformForInteractionSource(mgr);
  } else {
    xf = entity.Placement().mTransform;
  }
  return true;
}

bool CCreatureContextInteractionGOC::ShouldStartInteractionAtSpawn() const {
  const SLdrCreatureContextInteractionDefinition* const definition = Definition();
  return definition != nullptr && definition->xf3_;
}

int CCreatureContextInteractionGOC::GetInterruptType() const {
  const SLdrCreatureContextInteractionDefinition* const definition = Definition();
  return definition != nullptr ? int(definition->mContextInteractionInterruptType) : -1;
}

inline CCreatureContextInteractionBehaviorGOC*
CCreatureContextInteractionGOC::SourceBehavior(CStateManager& mgr) const {
  const CGameObjectComponent* const source = mgr.ObjectManager().ComponentById(mSource);
  if (source == nullptr || source->EntityGOC() == nullptr) {
    return nullptr;
  }
  return FindComponent< CCreatureContextInteractionBehaviorGOC >(mgr, *source->EntityGOC(),
                                                                 kGOC_CreatureContextInteractionBehavior);
}

inline bool CCreatureContextInteractionGOC::ShouldDisableInteraction(const CStateManager& mgr) const {
  for (const TShouldDisableInteractionCallback& callback : mShouldDisableCallbacks) {
    if (callback(mgr)) {
      return true;
    }
  }
  return false;
}

inline const SLdrCreatureContextInteractionDefinition* CCreatureContextInteractionGOC::Definition() const {
  if (mIndex < 0 || mIndex >= int(Properties< SLdrCreatureContextInteraction >().x8_.size())) {
    return nullptr;
  }
  return &Properties< SLdrCreatureContextInteraction >().x8_[mIndex];
}

COMPONENT_CONSTRUCT(CCreatureContextInteractionGOC)
COMPONENT_SIZE(CCreatureContextInteractionGOC)
