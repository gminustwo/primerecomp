#include "MetroidPrime/Components/CUIListViewGOC.hpp"

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/SGOComponentInfo.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrListViewActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrUIListView.hpp"

COMPONENT_CASTS_SOURCE(CUIListViewGOC, 0x5445f685)

COMPONENT_TYPE_SOURCE(CUIListViewGOC, 0x5445f685)

COMPONENT_INTERFACE_SOURCE(CUIListViewGOC, 0x5445f685)

static const ETypedefInterfaceType skIntCriteria = ETypedefInterfaceType(0x0ceae520);
static const NScriptMsg::EScriptEvent skSE_SelectionChanged = {0xabfa7bb8}; // the names are guesses
static const NScriptMsg::EScriptEvent skSE_Decremented = {0x00b928bc};
static const NScriptMsg::EScriptEvent skSE_Incremented = {0x5e633f7d};
static const NScriptMsg::EScriptEvent skSE_ItemSelected = {0x498dc190};
static const NScriptMsg::EScriptEvent skSE_ItemDeselected = {0xfc7aaf70};
static const NScriptMsg::EScriptEvent skSE_ItemQueried = {0xdef807b8};

// Tells those that wait for this item.
static inline void SendItemEvent(CGameObjectComponent& list, const CStateManager& mgr, NScriptMsg::EScriptEvent event,
                                 int id) {
  const SConnectionRange connections = list.GetConnectionRange(event, skIntCriteria);
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; it != end; ++it) {
    if (int(static_cast< const SLdrIntEventCriteria& >(*it->mCriteria).x8_) == id) {
      list.QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), OriginatorOf(list));
    }
  }
}

void CUIListViewGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x1b82e133:
    OnAction_ChangeSelectionInt(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
  case 0x9cb09606:
    OnAction_ChangeSelectionReal(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 0xcf5497e4:
    OnAction_ChangeToFirstValid(mgr, msg);
    break;
  case 0x667fe4e4:
    OnAction_DecrementSelection(mgr, msg);
    break;
  case 0x068b2aa3:
    OnAction_IncrementSelection(mgr, msg);
    break;
  case 0x936fec05:
    OnAction_QuerySelection(mgr, msg);
    break;
  case 0x439023c1:
    OnAction_AddItem(mgr, msg, PayloadOf< SLdrListViewActionPayload >(msg));
    break;
  case 0xb3521a39:
    OnAction_RemoveItem(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
  case 0xbb04344b:
    OnAction_UpdateItem(mgr, msg, PayloadOf< SLdrListViewActionPayload >(msg));
    break;
  case 0x1a7a5ebe:
    OnAction_ClearList(mgr, msg);
    break;
  }
}

void CUIListViewGOC::OnAction_ChangeSelectionInt(CStateManager& mgr, const CScriptMsg& msg,
                                                 const SLdrIntActionPayload& payload) {
  ChangeSelection(mgr, int(payload.x8_), true);
}

void CUIListViewGOC::OnAction_ChangeSelectionReal(CStateManager& mgr, const CScriptMsg& msg,
                                                  const SLdrRealActionPayload& payload) {
  ChangeSelection(mgr, int(__builtin_floorf(payload.mValue + 0.5f)), true);
}

void CUIListViewGOC::OnAction_ChangeToFirstValid(CStateManager& mgr, const CScriptMsg& msg) {
  int smallest = 0x7fffffff;
  for (rstl::map< int, SLdrListItem >::const_iterator it = mItems.begin(); it != mItems.end(); ++it) {
    smallest = it->second.x18_ < smallest ? it->second.x18_ : smallest;
  }
  if (IsIDValid(smallest)) {
    ChangeSelection(mgr, smallest, true);
  }
}

void CUIListViewGOC::OnAction_DecrementSelection(CStateManager& mgr, const CScriptMsg& msg) {
  DecrementSelection(mgr, true);
}

void CUIListViewGOC::OnAction_IncrementSelection(CStateManager& mgr, const CScriptMsg& msg) {
  IncrementSelection(mgr, true);
}

void CUIListViewGOC::OnAction_QuerySelection(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && IsIDValid(mCurrentId)) {
    const SConnectionRange connections = GetConnectionRange(skSE_ItemQueried, skIntCriteria);
    SConnectionRange::const_iterator it = connections.begin();
    const SConnectionRange::const_iterator end = connections.end();
    for (; it != end; ++it) {
      if (int(static_cast< const SLdrIntEventCriteria& >(*it->mCriteria).x8_) == mCurrentId) {
        QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), OriginatorOf(*this));
      }
    }
  }
}

void CUIListViewGOC::OnAction_AddItem(CStateManager& mgr, const CScriptMsg& msg,
                                      const SLdrListViewActionPayload& payload) {
  AddItem(payload.mListItem);
}

void CUIListViewGOC::OnAction_RemoveItem(CStateManager& mgr, const CScriptMsg& msg,
                                         const SLdrIntActionPayload& payload) {
  RemoveItem(int(payload.x8_));
}

void CUIListViewGOC::OnAction_UpdateItem(CStateManager& mgr, const CScriptMsg& msg,
                                         const SLdrListViewActionPayload& payload) {
  UpdateItem(payload.mListItem);
}

void CUIListViewGOC::OnAction_ClearList(CStateManager& mgr, const CScriptMsg& msg) { ClearList(); }

CUIListViewGOC::CUIListViewGOC(SGOComponentInfo& info) : CGameObjectComponent(info), mCurrentId(-1) {}

CUIListViewGOC::~CUIListViewGOC() {}

void CUIListViewGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  const SLdrUIListView& properties = Properties< SLdrUIListView >();
  if (properties.x8_.size() > 0) {
    for (const SLdrListItem& item : properties.x8_) {
      AddItem(item);
    }
    mCurrentId = Properties< SLdrUIListView >().x8_[0].x18_;
  }
}

bool CUIListViewGOC::AddItem(const SLdrListItem& item) {
  if (IsIDValid(item.x18_)) {
    return false;
  }
  mItems.insert_moved(rstl::pair< int, SLdrListItem >(item.x18_, SLdrListItem::MakeCopy(item)));
  return true;
}

void CUIListViewGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (mCurrentId == -1 && mItems.size() > 0) {
      mCurrentId = mItems[0].x18_;
    }
    if (Properties< SLdrUIListView >().x38_) {
      SendSelectedItemEvent(mgr, mCurrentId);
    }
  } else if (Properties< SLdrUIListView >().x39_) {
    SendDeselectedItemEvent(mgr, mCurrentId);
  }
}

void CUIListViewGOC::SendSelectedItemEvent(CStateManager& mgr, int id) {
  SendItemEvent(*this, mgr, skSE_ItemSelected, id);
}

void CUIListViewGOC::SendDeselectedItemEvent(CStateManager& mgr, int id) {
  SendItemEvent(*this, mgr, skSE_ItemDeselected, id);
}

bool CUIListViewGOC::ChangeSelection(CStateManager& mgr, int id, bool notify) {
  if (!IsIDValid(id) || mCurrentId == id) {
    return false;
  }
  if (notify) {
    QueueScriptMsgs(skSE_SelectionChanged, mgr);
    SendDeselectedItemEvent(mgr, mCurrentId);
    SendSelectedItemEvent(mgr, id);
  }
  mCurrentId = id;
  return true;
}

bool CUIListViewGOC::IsIDValid(int id) const { return mItems.find(id) != mItems.end(); }

bool CUIListViewGOC::DecrementSelection(CStateManager& mgr, bool notify) {
  rstl::map< int, SLdrListItem >::const_iterator it = mItems.find(mCurrentId);
  --it;
  if (it == mItems.end()) {
    --it;
  }
  if (ChangeSelection(mgr, it->second.x18_, notify) && notify) {
    QueueScriptMsgs(skSE_Decremented, mgr);
  }
  return true;
}

bool CUIListViewGOC::IncrementSelection(CStateManager& mgr, bool notify) {
  rstl::map< int, SLdrListItem >::const_iterator it = mItems.find(mCurrentId);
  ++it;
  if (it == mItems.end()) {
    it = mItems.begin();
  }
  if (ChangeSelection(mgr, it->second.x18_, notify) && notify) {
    QueueScriptMsgs(skSE_Incremented, mgr);
  }
  return true;
}

bool CUIListViewGOC::RemoveItem(int id) {
  if (!IsIDValid(id)) {
    return false;
  }
  mItems.erase(id);
  return true;
}

bool CUIListViewGOC::UpdateItem(const SLdrListItem& item) {
  if (!IsIDValid(item.x18_)) {
    return false;
  }
  mItems.find(item.x18_)->second = SLdrListItem::MakeCopy(item);
  return true;
}

bool CUIListViewGOC::ClearList() {
  mItems.clear();
  mCurrentId = -1;
  return true;
}

bool CUIListViewGOC::ProcessInput(CStateManager& mgr, const CDataEnumValue& command) {
  if (!IsIDValid(mCurrentId)) {
    return false;
  }
  const SLdrUIListView& properties = Properties< SLdrUIListView >();
  if (properties.x30_ == command) {
    DecrementSelection(mgr, true);
    return true;
  }
  if (properties.x34_ == command) {
    IncrementSelection(mgr, true);
    return true;
  }
  return false;
}

rstl::string CUIListViewGOC::GetCurrentString() const {
  if (!IsIDValid(mCurrentId)) {
    return rstl::string();
  }
  return mItems.find(mCurrentId)->second.x0_;
}

int CUIListViewGOC::GetCurrentValue() const {
  if (!IsIDValid(mCurrentId)) {
    return 0;
  }
  return int(mItems.find(mCurrentId)->second.x1c_);
}

void CUIListViewGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

COMPONENT_CONSTRUCT(CUIListViewGOC)
COMPONENT_SIZE(CUIListViewGOC)
