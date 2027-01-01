#include "MetroidPrime/IMP1EntityBaseGOC.hpp"

#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/CUniqueIdEnumerator.hpp"
#include "MetroidPrime/Cameras/CGameCameraMP1.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/SGOComponentInstanceData.hpp"
#include "MetroidPrime/TCastTo.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_Active = {'ACTV'};
static const NScriptMsg::EScriptEvent skSE_Inactive = {'ICTV'};
static const NScriptMsg::EScriptAction skSA_Activate = {'ACTV'};
static const NScriptMsg::EScriptAction skSA_Deactivate = {'ICTV'};
static const NScriptMsg::EScriptAction skSA_Delete = {'XDEL'};
static const int skTypeId = 0x71;
static const EComponentInterfaceType skInterfaceType = EComponentInterfaceType(0x9461a096);

IMP1EntityBaseGOC::IMP1EntityBaseGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mEntityMP1(nullptr)
, mIsAi(false)
, mIsCamera(false)
, mCanTouch(false)
, mInSortedLists(false)
, mBoundsWithoutRender(false)
, mEntityActive(false)
, mRenderActive(false) {}

IMP1EntityBaseGOC::~IMP1EntityBaseGOC() {}

EComponentInterfaceType IMP1EntityBaseGOC::GetInterfaceType() const { return skInterfaceType; }

void* IMP1EntityBaseGOC::TypesMatch(int type) const {
  return type == skTypeId ? const_cast< IMP1EntityBaseGOC* >(this) : CGameObjectComponent::TypesMatch(type);
}

CEntityMP1* IMP1EntityBaseGOC::EntityMP1() { return mEntityMP1; }

const CEntityMP1* IMP1EntityBaseGOC::GetEntityMP1() const { return mEntityMP1; }

void IMP1EntityBaseGOC::SetEntityMP1(CEntityMP1* entity) {
  mEntityMP1 = entity;
  if (entity != nullptr) {
    const bool active = entity->GetActive();
    mEntityActive = active;
    mRenderActive = active;
  }
}

void IMP1EntityBaseGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  CEntityMP1* const entity = mEntityMP1;
  mIsAi = GameLogicMP1(mgr).IsAi(entity);
  mIsCamera = TCastToPtr< CGameCameraMP1 >(*entity) != nullptr;
  entity->AcceptScriptMsg(kSM_Registered, GetUniqueId(), mgr);
}

void IMP1EntityBaseGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  mEntityMP1->AcceptScriptMsg(kSM_InitializedInArea, GetUniqueId(), mgr);
}

void IMP1EntityBaseGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void IMP1EntityBaseGOC::TranslateAndAcceptScriptMessage(const CScriptMsg& msg, CStateManager& mgr) {
  mEntityMP1->AcceptScriptMsg(TranslateScriptActionToMessage(msg.GetAction(), true), msg.GetSender(), mgr);
}

void IMP1EntityBaseGOC::TranslateAndSendScriptMessages(EScriptObjectState state, CStateManager& mgr,
                                                       EScriptObjectMessage msg) {
  if (!CanTranslateScriptStateToEvent(state)) {
    return;
  }
  const NScriptMsg::EScriptEvent event = TranslateScriptStateToEvent(state);
  if (NScriptMsg::skNoEvent == event) {
    return;
  }
  for (const SConnection& connection : GetConnections()) {
    if (connection.mEvent == event) {
      TranslateAndSendScriptMessagesForConnection(connection, mgr, msg);
    }
  }
  if (state != kSS_Active && state != kSS_Inactive) {
    return;
  }
  // The rest of the object goes along.
  const NScriptMsg::EScriptAction action = state == kSS_Active ? skSA_Activate : skSA_Deactivate;
  EntityGOC()->SetComponentActive(state == kSS_Active);
  EntityGOC()->SetGameObjectActive(state == kSS_Active);
  for (const TUniqueId id : EntityGOC()->GetComponentIds()) {
    CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(id);
    if (component == nullptr) {
      continue;
    }
    component->SetGameObjectActive(state == kSS_Active);
    if (id != GetUniqueId()) {
      component->AcceptScriptMsg(mgr, CScriptMsg::Create(action, GetUniqueId(), id,
                                                         rstl::rc_ptr< const SLdrActionPayload >(),
                                                         NScriptMsg::skNoEvent));
    }
  }
}

void IMP1EntityBaseGOC::TranslateAndSendScriptMessagesForConnection(const SConnection& connection, CStateManager& mgr,
                                                                    EScriptObjectMessage msg) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CUniqueIdEnumerator ids = mgr.GetObjectManager().GetUniqueIdListForConnection(connection.GetTarget());
  while (ids.HasNext()) {
    const TUniqueId id = ids.GetNext();
    const CScriptMsg scriptMsg =
        CScriptMsg::Create(connection.mAction, GetUniqueId(), id, connection.mPayload, connection.mEvent);
    if (!connection.mSend) {
      continue;
    }
    if (CEntityMP1* const target = logic.ObjectById(id)) {
      if (!(connection.mAction == target->GetOwnerGOC()->TranslateScriptMessageToAction(msg, false))) {
        const EScriptObjectMessage translated =
            target->GetOwnerGOC()->TranslateScriptActionToMessage(connection.mAction, true);
        if (translated != kSM_None) {
          logic.DeliverScriptMsg(target, GetUniqueId(), translated);
        }
      }
    } else {
      EntityGOC()->GetArea()->QueueScriptMsg(scriptMsg);
    }
  }
}

NScriptMsg::EScriptAction IMP1EntityBaseGOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return skSA_Activate;
  case kSM_Deactivate:
    return skSA_Deactivate;
  case kSM_Deleted:
    return skSA_Delete;
  default:
    return NScriptMsg::skNoAction;
  }
}

EScriptObjectMessage IMP1EntityBaseGOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                       bool b) const {
  switch (action.mValue) {
  case 'ACMP':
  case 'ACTV':
    return kSM_Activate;
  case 'ICMP':
  case 'ICTV':
    return kSM_Deactivate;
  case 'XDEL':
    return kSM_Deleted;
  default:
    return kSM_None;
  }
}

NScriptMsg::EScriptEvent IMP1EntityBaseGOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return skSE_Active;
  case kSS_Inactive:
    return skSE_Inactive;
  default:
    return NScriptMsg::skNoEvent;
  }
}

EScriptObjectState IMP1EntityBaseGOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 'ACTV':
    return kSS_Active;
  case 'ICTV':
    return kSS_Inactive;
  default:
    return kSS_Any;
  }
}

bool IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Any:
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Default:
    return true;
  default:
    return false;
  }
}

void IMP1EntityBaseGOC::PrePhysicsUpdate(CStateManager& mgr, float dt) {
  if (CPhysicsActorMP1* const actor = TCastToPtr< CPhysicsActorMP1 >(mEntityMP1)) {
    actor->PrePhysicsUpdate(mgr, dt);
  }
}

void IMP1EntityBaseGOC::PostPhysicsUpdate(CStateManager& mgr, float dt) {
  if (CPhysicsActorMP1* const actor = TCastToPtr< CPhysicsActorMP1 >(mEntityMP1)) {
    actor->PostPhysicsUpdate(mgr, dt);
  }
}

void IMP1EntityBaseGOC::TransformChanged(const CEntityGOC& entity) {
  if (CActorMP1* const actor = TCastToPtr< CActorMP1 >(mEntityMP1)) {
    actor->EntityGOCTransformChangedCallback(entity);
  }
}
