#include "MetroidPrime/Components/CLabelGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CTextPaneGOC.hpp"
#include "MetroidPrime/Components/CUIWidgetGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLabelActionPayload.hpp"

// The names are guesses.
static const NScriptMsg::EScriptAction skSA_ActivateGameObject = {'ACTV'};
static const NScriptMsg::EScriptAction skSA_DeactivateGameObject = {'ICTV'};
static const NScriptMsg::EScriptEvent skSE_Shown = {0x8bfaf509};
static const NScriptMsg::EScriptEvent skSE_Hidden = {0x88111a67};
static const NScriptMsg::EScriptLink skSL_TextPane = {0x773eac34};
static const NScriptMsg::EScriptLink skSL_Widget = {0x14c25f78};
static const EComponentInterfaceType skTextPaneInterface = EComponentInterfaceType(0x47f1169b);

COMPONENT_CASTS_SOURCE(CLabelGOC, 0x78add45f)

CLabelGOC::CLabelGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CLabelGOC::Think)
, mTextPane(kInvalidUniqueId)
, mWidget(kInvalidUniqueId)
, mShown(false)
, mTimeLeft(0.f) {}

CLabelGOC::~CLabelGOC() {}

COMPONENT_TYPE_SOURCE(CLabelGOC, 0x78add45f)

COMPONENT_INTERFACE_SOURCE(CLabelGOC, 0x78add45f)

void CLabelGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  }
}

void CLabelGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

void CLabelGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  mTextPane = FindLinkedComponent(mgr.GetObjectManager(), skSL_TextPane, skTextPaneInterface);
  mWidget = FindLinkedObject(mgr.GetObjectManager(), skSL_Widget);
}

void CLabelGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  UpdateThinkHandle();
}

void CLabelGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  UpdateThinkHandle();
}

void CLabelGOC::UpdateThinkHandle() {
  mThinkSlot.SetActive(IsReallyActive() && mShown && (mTimeLeft > 0.f || mWidget != kInvalidUniqueId));
}

void CLabelGOC::Think(CStateManager& mgr, float dt) {
  if (mTimeLeft > 0.f) {
    mTimeLeft -= dt;
    if (mTimeLeft <= 0.f) {
      HideLabelEvent(mgr);
    }
  }
  if (CUIWidgetGOC* const widget = UIWidget(mgr)) {
    widget->ProcessInput(mgr, dt);
  }
}

void CLabelGOC::ShowLabelEvent(CStateManager& mgr, const SLdrLabelActionPayload& payload) {
  if (!IsReallyActive()) {
    return;
  }
  ShowText(mgr, payload.x8_);
  if (payload.x2c_) {
    SetCommand(mgr, payload.x20_);
  }
  ShowWidget(mgr);
  mShown = true;
  mTimeLeft = payload.x2d_ ? payload.x28_ : 0.f;
  UpdateThinkHandle();
  QueueScriptMsgs(skSE_Shown, mgr);
}

void CLabelGOC::HideLabelEvent(CStateManager& mgr) {
  if (!IsReallyActive()) {
    return;
  }
  HideText(mgr);
  HideWidget(mgr);
  mShown = false;
  mTimeLeft = 0.f;
  mThinkSlot.SetActive(false);
  QueueScriptMsgs(skSE_Hidden, mgr);
}

void CLabelGOC::ShowText(CStateManager& mgr, const rstl::string& text) {
  if (CTextPaneGOC* const pane = TextPane(mgr)) {
    pane->SetText(mgr, text);
    pane->QueueScriptMsgToGameObject(skSA_ActivateGameObject, rstl::rc_ptr< const SLdrActionPayload >());
  }
}

void CLabelGOC::HideText(CStateManager& mgr) {
  if (CTextPaneGOC* const pane = TextPane(mgr)) {
    pane->QueueScriptMsgToGameObject(skSA_DeactivateGameObject, rstl::rc_ptr< const SLdrActionPayload >());
  }
}

void CLabelGOC::ShowWidget(CStateManager& mgr) {
  if (mWidget != kInvalidUniqueId) {
    CUIWidgetGOC::QueueHideActionIfChanged(mgr, mWidget, GetUniqueId(), false, false);
  }
}

void CLabelGOC::HideWidget(CStateManager& mgr) {
  if (mWidget != kInvalidUniqueId) {
    CUIWidgetGOC::QueueHideActionIfChanged(mgr, mWidget, GetUniqueId(), true, false);
  }
}

void CLabelGOC::SetCommand(CStateManager& mgr, const CDataEnumValue& command) {
  if (CUIWidgetGOC* const widget = UIWidget(mgr)) {
    widget->SetPressActionCommand(command);
  }
}

CTextPaneGOC* CLabelGOC::TextPane(CStateManager& mgr) const {
  return CTextPaneGOC::CastToPtr(mgr.ObjectManager().ComponentById(mTextPane));
}

CUIWidgetGOC* CLabelGOC::UIWidget(CStateManager& mgr) const {
  return CUIWidgetGOC::CastToPtr(mgr.ObjectManager().ComponentById(mWidget));
}

COMPONENT_CONSTRUCT(CLabelGOC)
COMPONENT_SIZE(CLabelGOC)
