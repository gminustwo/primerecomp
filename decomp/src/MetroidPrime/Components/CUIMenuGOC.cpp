#include "MetroidPrime/Components/CUIMenuGOC.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CSplineMotionGOC.hpp"
#include "MetroidPrime/Components/CUIWidgetGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBoolActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrUIMenu.hpp"
#include "MetroidPrime/ScriptLoader/SLdrUIWidget.hpp"
#include "rstl/ncrc_ptr.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_Widget = {0x96ad759e};
static const NScriptMsg::EScriptLink skSL_FirstWidget = {0x3e2307c5};
static const NScriptMsg::EScriptLink skSL_ScrollMotion = {0xa107e6e2};
static const NScriptMsg::EScriptEvent skSE_GotFocus = {0xbb7650a7};
static const EComponentInterfaceType skWidgetType = EComponentInterfaceType(0x3cfffc01);
static const EComponentInterfaceType skSplineMotionType = EComponentInterfaceType(0x2c4f2d31);

COMPONENT_CASTS_SOURCE(CUIMenuGOC, 0x7edf6b2)

COMPONENT_TYPE_SOURCE(CUIMenuGOC, 0x7edf6b2)

COMPONENT_INTERFACE_SOURCE(CUIMenuGOC, 0x7edf6b2)

void CUIMenuGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0xa9ea91de:
    OnAction_ResetWidgetsToInitialState(mgr, msg);
    break;
  case 0xb93294e5:
    OnAction_DetermineSelectedWidget(mgr, msg);
    break;
  case 0xf129a80f:
    OnAction_GiveFocus(mgr, msg, PayloadOf< SLdrBoolActionPayload >(msg));
    break;
  }
}

void CUIMenuGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->BeforeThink().Connect(mBeforeThinkSlot);
  mBeforeThinkSlot.SetActive(IsReallyActive());
  EntityGOC()->GetArea()->AfterThink().Connect(mAfterThinkSlot);
  mAfterThinkSlot.SetActive(IsReallyActive());
}

void CUIMenuGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mBeforeThinkSlot.Disconnect();
  mAfterThinkSlot.Disconnect();
}

CUIMenuGOC::CUIMenuGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mBeforeThinkSlot(*this, &CUIMenuGOC::BeforeThink)
, mAfterThinkSlot(*this, &CUIMenuGOC::AfterThink)
, mFirstWidgetId(kInvalidUniqueId)
, mWantsFocus(false)
, mHasFocus(false)
, mScrolls(false)
, mSplineMotionId(kInvalidUniqueId)
, mLeadIndex(-1)
, mScrollSteps(-1.f) {}

CUIMenuGOC::~CUIMenuGOC() {}

void CUIMenuGOC::OnAction_ResetWidgetsToInitialState(CStateManager& mgr, const CScriptMsg& msg) {
  const NScriptMsg::EScriptAction action = CUIWidgetGOC::GetResetToInitialStateAction();
  const rstl::vector< TUniqueId >& widgets = mScrolls ? mScrollWidgets : mWidgets;
  CGameArea* const area = EntityGOC()->GetArea();
  int index = 0;
  for (const TUniqueId& id : widgets) {
    if (mScrolls) {
      const CUIWidgetGOC* const widget = UIWidget(mgr, id);
      if (widget != nullptr &&
          int(static_cast< const SLdrUIWidget& >(widget->GetProperties()).mUIWidgetState) == NUIWidgetGOC::kWS_Selected) {
        UpdateLeadIndex(mgr, index, false);
      }
    }
    area->QueueScriptMsg(CScriptMsg::Create(action, GetUniqueId(), id, rstl::rc_ptr< const SLdrActionPayload >(),
                                            NScriptMsg::skNoEvent));
    ++index;
  }
}

void CUIMenuGOC::OnAction_GiveFocus(CStateManager& mgr, const CScriptMsg& msg, const SLdrBoolActionPayload& payload) {
  if (IsReallyActive()) {
    mWantsFocus = payload.x8_;
    if (!mWantsFocus) {
      UpdateFocus(mgr);
    }
  }
}

void CUIMenuGOC::OnAction_DetermineSelectedWidget(CStateManager& mgr, const CScriptMsg& msg) {
  const rstl::vector< TUniqueId >& widgets = mScrolls ? mScrollWidgets : mWidgets;
  int index = -1;
  TUniqueId idleId = TUniqueId(-1);
  for (int i = 0; i < widgets.size(); ++i) {
    const TUniqueId id = widgets[i];
    if (const CUIWidgetGOC* const widget = UIWidget(mgr, id)) {
      if (widget->IsSelected()) {
        UpdateLeadIndex(mgr, i, true);
        return;
      }
      if (idleId == TUniqueId(-1) && widget->IsIdle()) {
        idleId = id;
        index = i;
      }
    }
  }
  if (idleId != TUniqueId(-1)) {
    CUIWidgetGOC::QueueSetStateAction(mgr, idleId, GetUniqueId(), NUIWidgetGOC::kWS_Selected);
  }
  if (index != -1) {
    UpdateLeadIndex(mgr, index, true);
  }
}

void CUIMenuGOC::BeforeThink(CStateManager& mgr, float dt) {
  if (!mHasFocus) {
    return;
  }
  CUIWidgetGOC* handler = nullptr;
  uint results = 0;
  for (const TUniqueId& id : mWidgets) {
    if (CUIWidgetGOC* const widget = UIWidget(mgr, id)) {
      const uchar result = widget->ProcessInput(mgr, dt);
      results |= result;
      if (result != 0) {
        handler = widget;
      }
    }
  }
  if ((results & (CUIWidgetGOC::kPR_SelectWidget | CUIWidgetGOC::kPR_FindSelected)) == 0) {
    return;
  }
  const TUniqueId id = handler->ProcessDeferredSelection(
      mgr, (results & CUIWidgetGOC::kPR_FindSelected) != 0 ? FindSelectedWidget(mgr) : handler->GetUniqueId());
  if (mScrolls) {
    int index = mLeadIndex;
    for (int i = 0; i < mScrollWidgets.size(); ++i) {
      if (mScrollWidgets[i] == id) {
        index = i;
        break;
      }
    }
    UpdateLeadIndex(mgr, index, false);
  }
}

void CUIMenuGOC::AfterThink(CStateManager& mgr, float dt) { UpdateFocus(mgr); }

void CUIMenuGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  FindLinkedComponents(mgr.GetObjectManager(), skSL_Widget, skWidgetType, mWidgets);
  mFirstWidgetId = FindLinkedComponent(mgr.GetObjectManager(), skSL_FirstWidget, skWidgetType);
  if (!Properties< SLdrUIMenu >().x14_ || mWidgets.size() <= Properties< SLdrUIMenu >().x8_) {
    return;
  }
  mSplineMotionId = FindLinkedComponent(mgr.GetObjectManager(), skSL_ScrollMotion, skSplineMotionType);
  if (SplineMotion(mgr) == nullptr || mFirstWidgetId == kInvalidUniqueId) {
    return;
  }
  const CUIWidgetGOC::EActionType next =
      int(Properties< SLdrUIMenu >().mUIMenuScrollType) != 0 ? CUIWidgetGOC::kAT_Right : CUIWidgetGOC::kAT_Down;
  mScrollWidgets.reserve(mWidgets.size());
  const CUIWidgetGOC* const first = UIWidget(mgr, mFirstWidgetId);
  int selected = 0;
  for (const CUIWidgetGOC* widget = first; widget != nullptr;
       widget = UIWidget(mgr, widget->GetLinkedWidgetFromAction(mgr.GetObjectManager(), next))) {
    if (mScrollWidgets.size() == mScrollWidgets.capacity()) {
      return; // it goes around in a circle
    }
    if (widget->IsSelected()) {
      selected = mScrollWidgets.size();
    }
    mScrollWidgets.push_back(widget->GetUniqueId());
  }
  if (first != nullptr) {
    mScrolls = true;
    mScrollSteps = mScrollWidgets.size() - Properties< SLdrUIMenu >().x8_;
    UpdateLeadIndex(mgr, selected, true);
  }
}

CSplineMotionGOC* CUIMenuGOC::SplineMotion(CStateManager& mgr) const {
  return CSplineMotionGOC::CastToPtr(mgr.ObjectManager().ComponentById(mSplineMotionId));
}

CUIWidgetGOC* CUIMenuGOC::UIWidget(CStateManager& mgr, TUniqueId id) const {
  return CUIWidgetGOC::CastToPtr(mgr.ObjectManager().ComponentById(id));
}

void CUIMenuGOC::UpdateLeadIndex(CStateManager& mgr, int index, bool force) {
  if (!mScrolls) {
    return;
  }
  const int from = mLeadIndex;
  int lead = from;
  if (from == -1) {
    lead = CMath::Clamp(0, index, mScrollWidgets.size() - Properties< SLdrUIMenu >().x8_);
  } else if (index < from) {
    lead = index;
  } else if (index >= Properties< SLdrUIMenu >().x8_ + from) {
    lead = index - Properties< SLdrUIMenu >().x8_ + 1;
  } else if (!force) {
    return;
  }
  mLeadIndex = lead;
  UpdateScrollWindow(mgr, lead, force ? lead : from);
}

void CUIMenuGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  mBeforeThinkSlot.SetActive(active);
  mAfterThinkSlot.SetActive(active);
  if (active) {
    if (mScrolls && mLeadIndex != -1) {
      UpdateScrollWindow(mgr, mLeadIndex, mLeadIndex);
    }
  } else {
    mWantsFocus = false;
    mHasFocus = false;
  }
}

void CUIMenuGOC::UpdateScrollWindow(CStateManager& mgr, int index, int fromIndex) {
  if (index < 0 || fromIndex < 0) {
    return;
  }
  CSplineMotionGOC* const motion = SplineMotion(mgr);
  const float from = motion->GetDuration() * (float(fromIndex) * FastReciprocalF(mScrollSteps));
  if (!(__builtin_fabsf(from - motion->GetTime()) < 0.00001f)) {
    const bool useExternalTime = motion->GetUseExternalTime();
    motion->SetUseExternalTime(mgr, true);
    motion->SetTime(mgr, from, CSplineMotionGOC::kSTMD_Unchanged, CSplineMotionGOC::kSTFTU_Yes);
    motion->SetUseExternalTime(mgr, useExternalTime);
  }
  motion->QueueGotoTimeAction(GetUniqueId(), motion->GetDuration() * (float(index) * FastReciprocalF(mScrollSteps)));
  const int inWindow = Properties< SLdrUIMenu >().x8_;
  const int shown = Properties< SLdrUIMenu >().xc_; // some more around the window
  int first = index;
  int end = index + inWindow;
  if (shown != -1) {
    first = index - (shown - inWindow) / 2;
    end = first + shown;
  }
  for (int i = 0; i < mScrollWidgets.size(); ++i) {
    CUIWidgetGOC::QueueHideActionIfChanged(mgr, mScrollWidgets[i], GetUniqueId(), i < first || i >= end, false);
  }
}

void CUIMenuGOC::UpdateFocus(CStateManager& mgr) {
  if (mWantsFocus == mHasFocus) {
    return;
  }
  mHasFocus = mWantsFocus;
  if (mHasFocus) {
    QueueScriptMsgs(skSE_GotFocus, mgr);
  }
  const NScriptMsg::EScriptAction action = CUIWidgetGOC::GetHibernateAction();
  CGameArea* const area = EntityGOC()->GetArea();
  for (const TUniqueId& id : mWidgets) {
    SLdrBoolActionPayload payload;
    payload.x8_ = !mHasFocus;
    area->QueueScriptMsg(CScriptMsg::Create(
        action, GetUniqueId(), id, AsPayload(rstl::make_ncrc_ptr< SLdrBoolActionPayload >(rstl::move(payload))),
        NScriptMsg::skNoEvent));
  }
}

TUniqueId CUIMenuGOC::FindSelectedWidget(CStateManager& mgr) {
  const CUIWidgetGOC* widget = UIWidget(mgr, mFirstWidgetId);
  while (widget != nullptr) {
    if (widget->IsSelected()) {
      return widget->GetUniqueId();
    }
    const CUIWidgetGOC* next =
        UIWidget(mgr, widget->GetLinkedWidgetFromAction(mgr.GetObjectManager(), CUIWidgetGOC::kAT_Down));
    if (next == nullptr) {
      next = UIWidget(mgr, widget->GetLinkedWidgetFromAction(mgr.GetObjectManager(), CUIWidgetGOC::kAT_Right));
    }
    widget = next;
  }
  return kInvalidUniqueId;
}

COMPONENT_CONSTRUCT(CUIMenuGOC)
COMPONENT_SIZE(CUIMenuGOC)
