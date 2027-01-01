#include "MetroidPrime/Components/CUIWidgetGOC.hpp"

#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CUIButtonGOC.hpp"
#include "MetroidPrime/Components/CUIListViewGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBoolActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrUIWidget.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWidgetStateActionPayload.hpp"
#include "rstl/ncrc_ptr.hpp"

// The names are guesses.
static const NScriptMsg::EScriptAction skSA_ActivateGameObject = {'ACTV'};
static const NScriptMsg::EScriptAction skSA_DeactivateGameObject = {'ICTV'};
static const NScriptMsg::EScriptAction skSA_ResetToInitialState = {0x4baef0b1};
static const NScriptMsg::EScriptAction skSA_Hibernate = {0x4fa24219};
static const NScriptMsg::EScriptAction skSA_SetState = {0x6054e76d};
static const NScriptMsg::EScriptAction skSA_Hide = {0xc145aca5};
static const NScriptMsg::EScriptEvent skSE_Pressed = {0x1bd14ac2};
static const NScriptMsg::EScriptEvent skSE_Shown = {0xee94561d};
static const NScriptMsg::EScriptEvent skSE_Hidden = {0x4f0cff8b};
static const NScriptMsg::EScriptEvent skSE_Hibernated = {0xf3dc29cd};
static const NScriptMsg::EScriptEvent skSE_WokenUp = {0x97d8f957};
static const NScriptMsg::EScriptEvent skSE_ChangedInHibernation = {0xa416136a};
static const NScriptMsg::EScriptEvent skStateEvents[NUIWidgetGOC::kWS_Count] = {
    {0xda07de94}, {0xa9fad299}, skSE_Pressed, {0x4bb47057}, {0x4f3ff594}, {0xafd4ea35}};
static const NScriptMsg::EScriptLink skSL_Partner = {0xeaf85f29};
static const NScriptMsg::EScriptLink skStateObjects[NUIWidgetGOC::kWS_Count] = {
    {0x3f770018}, {0xa6e94f43}, {0x09ef40fa}, {0xc6b013f5}, {0x2f7c27ab}, {0x46702ad3}};
static const NScriptMsg::EScriptLink skActionLinks[CUIWidgetGOC::kAT_Count] = {
    {0},          {0x3bec4691}, {0xd4bfad02}, {0xbfaf4439}, {0x992c8323},
    {0x6db9f434}, {0x0c36512d}, {0xe34c00cf}, {0x759b0c61}};
static const EComponentInterfaceType skWidgetType = EComponentInterfaceType(0x3cfffc01);

static const ELdrUIWidgetAction skNoAction = ELdrUIWidgetAction(-1);
static const ELdrUIWidgetAction skSelectNext = ELdrUIWidgetAction(1);
static const ELdrUIWidgetAction skPress = ELdrUIWidgetAction(2);
static const ELdrUIWidgetAction skPressWhileHeld = ELdrUIWidgetAction(3);
static const ELdrUIWidgetAction skPressAndRepeat = ELdrUIWidgetAction(4);
static const ELdrUIWidgetAction skSendPressed = ELdrUIWidgetAction(5);
static const ELdrUIWidgetAction skPassOn = ELdrUIWidgetAction(6);

COMPONENT_CASTS_SOURCE(CUIWidgetGOC, 0x3cfffc01)

COMPONENT_TYPE_SOURCE(CUIWidgetGOC, 0x3cfffc01)

COMPONENT_INTERFACE_SOURCE(CUIWidgetGOC, 0x3cfffc01)

void CUIWidgetGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
}

void CUIWidgetGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x4baef0b1:
    OnAction_ResetToInitialState(mgr, msg);
    break;
  case 0x4fa24219:
    OnAction_Hibernate(mgr, msg, PayloadOf< SLdrBoolActionPayload >(msg));
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x6054e76d:
    OnAction_SetState(mgr, msg, PayloadOf< SLdrWidgetStateActionPayload >(msg));
    break;
  case 0xc145aca5:
    OnAction_Hide(mgr, msg, PayloadOf< SLdrBoolActionPayload >(msg));
    break;
  }
}

void CUIWidgetGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mBeforeThinkSlot.Disconnect();
}

CUIWidgetGOC::CUIWidgetGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mBeforeThinkSlot(*this, &CUIWidgetGOC::BeforeThink)
, mState(NUIWidgetGOC::kWS_Invalid)
, mStateWhenActive(NUIWidgetGOC::kWS_Invalid)
, mHibernating(true)
, mHidden(false)
, mPartnerId(kInvalidUniqueId)
, mHeldCommand(CDataEnumValue::Invalid())
, mPressTime(0.f)
, mActions()
, mDeferredSelection(kInvalidUniqueId) {}

CUIWidgetGOC::~CUIWidgetGOC() {}

void CUIWidgetGOC::OnAction_SetState(CStateManager& mgr, const CScriptMsg& msg, const SLdrWidgetStateActionPayload& payload) {
  SetWidgetState(mgr, static_cast< NUIWidgetGOC::EUIWidgetState >(payload.mUIWidgetState), payload.xc_);
}

void CUIWidgetGOC::OnAction_ResetToInitialState(CStateManager& mgr, const CScriptMsg& msg) {
  SetWidgetState(mgr, static_cast< NUIWidgetGOC::EUIWidgetState >(Properties< SLdrUIWidget >().mUIWidgetState), false);
}

void CUIWidgetGOC::OnAction_Hide(CStateManager& mgr, const CScriptMsg& msg, const SLdrBoolActionPayload& payload) {
  if (payload.x8_ != (mHidden == 1)) {
    mHidden = payload.x8_;
    QueueScriptMsgs(payload.x8_ ? skSE_Hidden : skSE_Shown, mgr);
  }
}

void CUIWidgetGOC::OnAction_Hibernate(CStateManager& mgr, const CScriptMsg& msg, const SLdrBoolActionPayload& payload) {
  if (payload.x8_ != (mHibernating == 1)) {
    mHibernating = payload.x8_;
    QueueScriptMsgs(payload.x8_ ? skSE_Hibernated : skSE_WokenUp, mgr);
    if (!payload.x8_) {
      SetWidgetState(mgr, mState, IsReallyActive());
    }
  }
}

void CUIWidgetGOC::BeforeThink(CStateManager& mgr, float dt) { ProcessInput(mgr, dt); }

void CUIWidgetGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  const bool active = IsReallyActive();
  EntityGOC()->GetArea()->BeforeThink().Connect(mBeforeThinkSlot);
  mBeforeThinkSlot.SetActive(active && Properties< SLdrUIWidget >().x4e_);
}

void CUIWidgetGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  const CStateManagerObject& objects = mgr.GetObjectManager();
  mPartnerId = FindLinkedObject(objects, skSL_Partner);
  const SLdrUIWidget& from = Properties< SLdrUIWidget >();
  const CDataEnumValue& up = from.xc_;
  const CDataEnumValue& down = from.x10_;
  const CDataEnumValue& left = from.x14_;
  const CDataEnumValue& right = from.x18_;
  mActions[kAT_Press] = SWidgetActionInfo(from.x20_, kInvalidUniqueId, from.x8_);
  mActions[kAT_UpLeft] = SWidgetActionInfo(
      from.x3c_, FindLinkedComponent(objects, skActionLinks[kAT_UpLeft], skWidgetType), up, left, true);
  mActions[kAT_UpRight] = SWidgetActionInfo(
      from.x40_, FindLinkedComponent(objects, skActionLinks[kAT_UpRight], skWidgetType), up, right, true);
  mActions[kAT_DownLeft] = SWidgetActionInfo(
      from.x44_, FindLinkedComponent(objects, skActionLinks[kAT_DownLeft], skWidgetType), down, left, true);
  mActions[kAT_DownRight] = SWidgetActionInfo(
      from.x48_, FindLinkedComponent(objects, skActionLinks[kAT_DownRight], skWidgetType), down, right, true);
  mActions[kAT_Up] =
      SWidgetActionInfo(from.x2c_, FindLinkedComponent(objects, skActionLinks[kAT_Up], skWidgetType), up);
  mActions[kAT_Down] =
      SWidgetActionInfo(from.x30_, FindLinkedComponent(objects, skActionLinks[kAT_Down], skWidgetType), down);
  mActions[kAT_Left] =
      SWidgetActionInfo(from.x34_, FindLinkedComponent(objects, skActionLinks[kAT_Left], skWidgetType), left);
  mActions[kAT_Right] =
      SWidgetActionInfo(from.x38_, FindLinkedComponent(objects, skActionLinks[kAT_Right], skWidgetType), right);
  for (int i = 0; i < NUIWidgetGOC::kWS_Count; ++i) {
    mStateObjects.push_back(rstl::vector< TUniqueId >());
  }
  for (int i = 0; i < NUIWidgetGOC::kWS_Count; ++i) {
    FindLinkedObjects(objects, skStateObjects[i], mStateObjects[i]);
  }
  SetWidgetState(mgr, static_cast< NUIWidgetGOC::EUIWidgetState >(Properties< SLdrUIWidget >().mUIWidgetState), false);
  QueueHideActionIfChanged(mgr, GetUniqueId(), GetUniqueId(), Properties< SLdrUIWidget >().x4f_, true);
}

void CUIWidgetGOC::SetWidgetState(CStateManager& mgr, NUIWidgetGOC::EUIWidgetState state, bool force) {
  if (!force && (mState == state || !IsReallyActive())) {
    mStateWhenActive = state;
    return;
  }
  CGameArea* const area = EntityGOC()->GetArea();
  if (mState != NUIWidgetGOC::kWS_Invalid) {
    for (auto id = mStateObjects[mState].begin(); id != mStateObjects[mState].end(); ++id) {
      area->QueueScriptMsg(CScriptMsg::Create(skSA_DeactivateGameObject, GetUniqueId(), *id,
                                              rstl::rc_ptr< const SLdrActionPayload >(), NScriptMsg::skNoEvent));
    }
  }
  if (state != NUIWidgetGOC::kWS_Invalid) {
    const rstl::vector< TUniqueId >& objects = mStateObjects[state];
    for (auto id = objects.begin(); id != objects.end(); ++id) {
      area->QueueScriptMsg(CScriptMsg::Create(skSA_ActivateGameObject, GetUniqueId(), *id,
                                              rstl::rc_ptr< const SLdrActionPayload >(), NScriptMsg::skNoEvent));
    }
    QueueScriptMsgs(skStateEvents[state], mgr);
  }
  if (mHibernating == 1) {
    QueueScriptMsgs(skSE_ChangedInHibernation, mgr);
  }
  mState = state;
}

void CUIWidgetGOC::QueueHideActionIfChanged(CStateManager& mgr, TUniqueId widgetId, TUniqueId sender, bool hide, bool force) {
  CUIWidgetGOC* const widget = UIWidget(mgr, widgetId);
  if (widget != nullptr && (widget->IsReallyActive() || force) && (widget->mHidden == 1) != hide) {
    SLdrBoolActionPayload payload;
    payload.x8_ = hide;
    widget->QueueScriptMsg(
        CScriptMsg::Create(skSA_Hide, sender, widgetId,
                           AsPayload(rstl::make_ncrc_ptr< SLdrBoolActionPayload >(rstl::move(payload))),
                           NScriptMsg::skNoEvent));
  }
}

void CUIWidgetGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    const NUIWidgetGOC::EUIWidgetState state =
        mStateWhenActive != NUIWidgetGOC::kWS_Invalid
            ? mStateWhenActive
            : static_cast< NUIWidgetGOC::EUIWidgetState >(Properties< SLdrUIWidget >().mUIWidgetState);
    SetWidgetState(mgr, state, true);
    mBeforeThinkSlot.SetActive(Properties< SLdrUIWidget >().x4e_);
  } else {
    mStateWhenActive = mState;
    SetWidgetState(mgr, NUIWidgetGOC::kWS_Invalid, true);
    mBeforeThinkSlot.SetActive(false);
  }
}

void CUIWidgetGOC::QueueSetStateAction(CStateManager& mgr, TUniqueId widgetId, TUniqueId sender, NUIWidgetGOC::EUIWidgetState state) {
  SLdrWidgetStateActionPayload data;
  data.mUIWidgetState = static_cast< ELdrUIWidgetState >(state);
  const rstl::rc_ptr< const SLdrActionPayload > payload =
      AsPayload(rstl::make_ncrc_ptr< SLdrWidgetStateActionPayload >(rstl::move(data)));
  if (CUIWidgetGOC* const widget = UIWidget(mgr, widgetId)) {
    widget->QueueScriptMsg(CScriptMsg::Create(skSA_SetState, sender, widgetId, payload, NScriptMsg::skNoEvent));
  }
}

CUIWidgetGOC* CUIWidgetGOC::UIWidget(CStateManager& mgr, TUniqueId id) {
  return CastToPtr(mgr.ObjectManager().ComponentById(id));
}

NScriptMsg::EScriptAction CUIWidgetGOC::GetResetToInitialStateAction() { return skSA_ResetToInitialState; }

NScriptMsg::EScriptAction CUIWidgetGOC::GetHibernateAction() { return skSA_Hibernate; }

uchar CUIWidgetGOC::ProcessInput(CStateManager& mgr, float dt) {
  if (!ShouldProcessInput()) {
    return kPR_Nothing;
  }
  const CCommandFrame& frame = mgr.GetCommandFrame();
  const CFinalInput& input = mgr.GetFinalInput();
  if (mState == NUIWidgetGOC::kWS_Pressed) {
    if (mPressTime > 0.f) {
      const float left = mPressTime - dt;
      mPressTime = left >= 0.f ? left : 0.f;
      if (mPressTime == 0.f) {
        SetWidgetState(mgr, NUIWidgetGOC::kWS_Released, false);
      }
    } else if (!mHeldCommand.IsValid()) {
      SetWidgetState(mgr, NUIWidgetGOC::kWS_Released, false);
    } else if (!frame.GetDigitalHeldInput(mHeldCommand, input, CCommandFrame::EFilterMode(0))) {
      SetWidgetState(mgr, NUIWidgetGOC::kWS_Released, false);
      mHeldCommand = CDataEnumValue::Invalid();
    }
    return kPR_Nothing;
  }
  // No command stands for a touch.
  if (frame.GetDigitalPressedInput(CDataEnumValue::Invalid(), input, CCommandFrame::EFilterMode(0))) {
    return ProcessWidgetTouchScreenInput(mgr, input);
  }
  if (Properties< SLdrUIWidget >().x4c_ || mState == NUIWidgetGOC::kWS_Selected) {
    return ProcessWidgetControllerInput(mgr, frame, input);
  }
  return kPR_Nothing;
}

TUniqueId CUIWidgetGOC::ProcessDeferredSelection(CStateManager& mgr, TUniqueId id) {
  const TUniqueId selected = mDeferredSelection;
  if (selected != kInvalidUniqueId) {
    QueueSetStateAction(mgr, id, GetUniqueId(), NUIWidgetGOC::kWS_Idle);
    QueueSetStateAction(mgr, mDeferredSelection, GetUniqueId(), NUIWidgetGOC::kWS_Selected);
    mDeferredSelection = kInvalidUniqueId;
  }
  return selected;
}

TUniqueId CUIWidgetGOC::FindNextSelectedWidget(CStateManager& mgr, SWidgetActionInfo action, TUniqueId id) const {
  if (action.mWidgetId != id && action.mWidgetId != kInvalidUniqueId) {
    if (const CUIWidgetGOC* const widget = UIWidget(mgr, action.mWidgetId)) {
      if (widget->CanBeSelected()) {
        return action.mWidgetId;
      }
      SWidgetActionInfo next;
      if (widget->FindMatchingAction(action, next)) {
        return widget->FindNextSelectedWidget(mgr, next, id);
      }
    }
  }
  return kInvalidUniqueId;
}

bool CUIWidgetGOC::CanBeSelected() const { return IsIdle(); }

bool CUIWidgetGOC::FindMatchingAction(SWidgetActionInfo action, SWidgetActionInfo& out) const {
  for (int i = 0; i < kAT_Count; ++i) {
    if (mActions[i].IsSameAction(action)) {
      out = mActions[i];
      return true;
    }
  }
  return false;
}

TUniqueId CUIWidgetGOC::GetLinkedWidgetFromAction(const CStateManagerObject& objects, EActionType actionType) const {
  if (mActions[actionType].mAction != skNoAction) {
    return mActions[actionType].mWidgetId;
  }
  return FindLinkedComponent(objects, skActionLinks[actionType], skWidgetType);
}

bool CUIWidgetGOC::ShouldProcessInput() const {
  return mState != NUIWidgetGOC::kWS_Disabled && (mHidden != 1 || Properties< SLdrUIWidget >().x4d_) && IsReallyActive();
}

uchar CUIWidgetGOC::ProcessWidgetTouchScreenInput(CStateManager& mgr, const CFinalInput& input) {
  const CVector2f position =
      input.GetTouchScreenPosition(&mgr.GetGameInstanceState()->GetHUDState().GetFlippedNormalizedToWorld());
  if (!CheckTouchScreen(mgr, position)) {
    return kPR_Nothing;
  }
  uchar result = kPR_Nothing;
  switch (int(Properties< SLdrUIWidget >().mUITouchProcess)) {
  case 0:
    break;
  case 1: // the first touch only selects it
    if (mState != NUIWidgetGOC::kWS_Selected) {
      mDeferredSelection = GetUniqueId();
      return kPR_FindSelected;
    }
    break;
  case 2:
    if (mState != NUIWidgetGOC::kWS_Selected) {
      mDeferredSelection = GetUniqueId();
      result = kPR_FindSelected;
    }
    break;
  default:
    return kPR_Nothing;
  }
  return result | ProcessWidgetAction(mgr, SWidgetActionInfo(Properties< SLdrUIWidget >().x24_, kInvalidUniqueId, CDataEnumValue::Invalid()));
}

uchar CUIWidgetGOC::ProcessWidgetControllerInput(CStateManager& mgr, const CCommandFrame& frame, const CFinalInput& input) {
  for (int i = 0; i < kAT_Count; ++i) {
    const SWidgetActionInfo& action = mActions[i];
    const auto isActive = [&](const CDataEnumValue& command) {
      return (action.mAction == skPressAndRepeat &&
              frame.GetDigitalHeldInput(command, input, CCommandFrame::EFilterMode(0))) ||
             frame.GetDigitalPressedInput(command, input, CCommandFrame::EFilterMode(0));
    };
    if (isActive(action.mCommand) && (!action.mBoth || isActive(action.mCommand2))) {
      return ProcessWidgetAction(mgr, action);
    }
  }
  return kPR_Nothing;
}

void CUIWidgetGOC::SetPressActionCommand(const CDataEnumValue& command) { mActions[kAT_Press].mCommand = command; }

bool CUIWidgetGOC::CheckTouchScreen(CStateManager& mgr, const CVector2f& position) {
  CUIButtonGOC* const button = UIButton(mgr, mPartnerId);
  return button != nullptr && button->IsTouching(position);
}

uchar CUIWidgetGOC::ProcessWidgetAction(CStateManager& mgr, SWidgetActionInfo action) {
  switch (action.mAction) {
  case skSelectNext:
    mDeferredSelection = FindNextSelectedWidget(mgr, action, GetUniqueId());
    return mDeferredSelection != kInvalidUniqueId ? kPR_SelectWidget : kPR_Nothing;
  case skPress:
    if (mState == NUIWidgetGOC::kWS_Pressed) {
      return kPR_Nothing;
    }
    SetWidgetState(mgr, NUIWidgetGOC::kWS_Pressed, false);
    mPressTime = 0.1667f;
    return kPR_Handled;
  case skPressWhileHeld:
    if (mState == NUIWidgetGOC::kWS_Pressed) {
      return kPR_Nothing;
    }
    SetWidgetState(mgr, NUIWidgetGOC::kWS_Pressed, false);
    mHeldCommand = action.mCommand;
    return kPR_Handled;
  case skPressAndRepeat:
    if (mState == NUIWidgetGOC::kWS_Pressed) {
      return kPR_Nothing;
    }
    SetWidgetState(mgr, NUIWidgetGOC::kWS_Pressed, false);
    mHeldCommand = action.mCommand;
    mPressTime = 0.03333f;
    return kPR_Handled;
  case skSendPressed:
    QueueScriptMsgs(skSE_Pressed, mgr);
    return kPR_Handled;
  case skPassOn:
    return ProcessPartnerGOCInput(mgr, action);
  default:
    return kPR_Nothing;
  }
}

bool CUIWidgetGOC::ProcessPartnerGOCInput(CStateManager& mgr, SWidgetActionInfo action) {
  CUIListViewGOC* const list = UIListView(mgr, mPartnerId);
  return list != nullptr && list->ProcessInput(mgr, action.mCommand);
}

CUIListViewGOC* CUIWidgetGOC::UIListView(CStateManager& mgr, TUniqueId id) {
  return CUIListViewGOC::CastToPtr(mgr.ObjectManager().ComponentById(id));
}

CUIButtonGOC* CUIWidgetGOC::UIButton(CStateManager& mgr, TUniqueId id) {
  return CUIButtonGOC::CastToPtr(mgr.ObjectManager().ComponentById(id));
}

COMPONENT_CONSTRUCT(CUIWidgetGOC)
COMPONENT_SIZE(CUIWidgetGOC)
