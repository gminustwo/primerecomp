#include "MetroidPrime/CEntityMP1.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NEntityUtilsMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"

CEntityInfoMP1::CEntityInfoMP1(IMP1EntityBaseGOC* owner, EScriptObjectType type) : mOwner(owner) {}

CEntityMP1::CEntityMP1(const CEntityInfoMP1& info)
: mOwner(info.GetOwner())
, mUniqueId(mOwner != nullptr ? mOwner->GetUniqueId() : kInvalidUniqueId)
, mAreaId(mOwner != nullptr ? mOwner->EntityGOC()->GetAreaId() : kInvalidAreaUniqueId)
, mActive(false)
, mInGraveyard(false)
, mNotInArea(mAreaId == TAreaId(-1)) {
  if (mOwner != nullptr) {
    mOwner->SetEntityMP1(this);
    CEntityMP1* self = this;
    self->SetActive(mOwner->IsReallyActive());
  }
}

void CEntityMP1::SetOwnerGOC(IMP1EntityBaseGOC& owner) {
  mOwner = &owner;
  owner.SetEntityMP1(this);
  mUniqueId = mOwner->GetUniqueId();
  mAreaId = mOwner->EntityGOC()->GetAreaId();
  SetActive(mOwner->IsReallyActive());
  mNotInArea = mAreaId == TAreaId(-1);
}

void CEntityMP1::OnAreaIdChanged(CStateManager& mgr, TAreaId area) {}

CEntityMP1::~CEntityMP1() {}

void CEntityMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  switch (msg) {
  case kSM_Activate:
    if (!mActive) {
      SetActive(true);
      SendScriptMsgs(kSS_Active, mgr, kSM_None);
    }
    break;
  case kSM_Deactivate:
    if (mActive) {
      SetActive(false);
      SendScriptMsgs(kSS_Inactive, mgr, kSM_None);
    }
    break;
  case kSM_ToggleActive:
    AcceptScriptMsg(mActive ? kSM_Deactivate : kSM_Activate, sender, mgr);
    break;
  default:
    break;
  }
}

void CEntityMP1::SendScriptMsgs(EScriptObjectState state, CStateManager& mgr,
                                EScriptObjectMessage msg) {
  if (mOwner != nullptr) {
    mOwner->TranslateAndSendScriptMessages(state, mgr, msg);
  }
}

void CEntityMP1::Think(float dt, CStateManager& mgr) {}

void CEntityMP1::SendActive(CStateManager& mgr, bool active) {
  if (mActive != active) {
    GameLogicMP1(mgr).DeliverScriptMsg(this, mUniqueId, active ? kSM_Activate : kSM_Deactivate);
  }
}

void CEntityMP1::SetActive(bool active) {
  mActive = active;
  mOwner->mEntityActive = active;
}

TAreaId CEntityMP1::GetAreaIdForPersistence() const { return mNotInArea ? TAreaId(-1) : mAreaId; }

TUniqueId CEntityMP1::CheckConnectedObject_if(const CStateManager& mgr, EScriptObjectState state,
                                              EScriptObjectMessage msg,
                                              const CValidEntityPredicate& predicate) const {
  return kInvalidUniqueId;
}

const SConnectionList& CEntityMP1::GetConnectionList() const { return mOwner->GetConnections(); }

NScriptMsg::EScriptAction
CEntityMP1::__TranslateScriptMessageToAction_SELF(EScriptObjectMessage msg, bool b) const {
  return mOwner->TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage
CEntityMP1::__TranslateScriptActionToMessage_SELF(NScriptMsg::EScriptAction action, bool b) const {
  return mOwner->TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CEntityMP1::TranslateScriptStateToEvent(EScriptObjectState state,
                                                                 bool force) const {
  if (force || mOwner->CanTranslateScriptStateToEvent(state)) {
    return mOwner->TranslateScriptStateToEvent(state);
  }
  return NScriptMsg::skNoEvent;
}

EScriptObjectState CEntityMP1::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return mOwner->TranslateScriptEventToState(event);
}

bool CEntityMP1::IsMP1Connection(const CStateManager& mgr, const SConnection& connection,
                                 EScriptObjectState state, EScriptObjectMessage msg,
                                 bool force) const {
  return connection.mEvent == TranslateScriptStateToEvent(state, force) &&
         connection.mAction ==
             NEntityUtilsMP1::TranslateScriptMessageToAction(mgr, connection, msg, false);
}

bool CEntityMP1::IsMP1State(const SConnection& connection, EScriptObjectState state,
                            bool force) const {
  return connection.mEvent == TranslateScriptStateToEvent(state, force);
}

CGameArea* CEntityMP1::Area() { return mOwner->EntityGOC()->GetArea(); }

const CGameArea* CEntityMP1::GetArea() const { return mOwner->EntityGOC()->GetArea(); }

void* CEntityMP1::TypesMatch(int type) const {
  return type == kTI_CEntityMP1 ? const_cast< CEntityMP1* >(this) : nullptr;
}
