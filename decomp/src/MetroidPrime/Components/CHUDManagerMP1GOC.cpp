#include "MetroidPrime/Components/CHUDManagerMP1GOC.hpp"

#include "MetroidPrime/CHUDIOWinMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Components/CTextPaneGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntActionPayload.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_PlayerDied = {0xf09419b5};
static const NScriptMsg::EScriptEvent skSE_DemoCompleted = {0xbdc8ef0b};
static const NScriptMsg::EScriptEvent skSE_WinBad = {0x5fc2db5c};
static const NScriptMsg::EScriptEvent skSE_WinGood = {0x9c3cfbcb};
static const NScriptMsg::EScriptEvent skSE_WinBest = {0xd4781dd8};
static const NScriptMsg::EScriptEvent skSE_NewHardModeItems = {0x49364da8};
static const NScriptMsg::EScriptEvent skSE_NewItems = {0xc584d8d0};
static const NScriptMsg::EScriptEvent skSE_SaveReady = {0x84004e65};
static const NScriptMsg::EScriptEvent skSE_SaveCorrupted = {0x9f96d767};
static const NScriptMsg::EScriptEvent skSE_SaveWriting = {0x2f4f21e3};
static const NScriptMsg::EScriptEvent skSE_SaveFinished = {0xb0c038ea};
static const NScriptMsg::EScriptLink skPercentageTextLink = {0xc248f8bf};
static const NScriptMsg::EScriptLink skTimeTextLink = {0x5f8d8dbf};

static const EComponentInterfaceType skTextType = EComponentInterfaceType(0x47f1169b);

static inline CMessageTableManager::STextParam NumberParam(int number, int minDigits) {
  CMessageTableManager::STextParam param;
  param.mNumber = CMessageTableManager::SInteger{number, minDigits};
  return param;
}

COMPONENT_CASTS_SOURCE(CHUDManagerMP1GOC, 0x104a7116)

CHUDManagerMP1GOC::CHUDManagerMP1GOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CHUDManagerMP1GOC::Think)
, mGameResult(-1)
, mPercentageTextId(kInvalidUniqueId)
, mTimeTextId(kInvalidUniqueId)
, mCardMenu(-1)
, mChoice(-1) {}

COMPONENT_TYPE_SOURCE(CHUDManagerMP1GOC, 0x104a7116)

COMPONENT_INTERFACE_SOURCE(CHUDManagerMP1GOC, 0x104a7116)

void CHUDManagerMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0xb3bc26a:
    OnAction_ChoiceMade(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
  case 0x1e8e3614:
    OnAction_Continue(mgr, msg);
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
  case 0x55dcc399:
    OnAction_CreateSaveInterface(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x77140664:
    OnAction_Quit(mgr, msg);
    break;
  }
}

void CHUDManagerMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CHUDManagerMP1GOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CHUDManagerMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

CHUDManagerMP1GOC::~CHUDManagerMP1GOC() {}

void CHUDManagerMP1GOC::OnAction_CreateSaveInterface(CStateManager& mgr, const CScriptMsg& msg) {
  mSaveInterface = rstl::single_ptr< CSaveGameInterfaceMP1 >(
      NEW CSaveGameInterfaceMP1(CSaveGameInterfaceMP1::kM_GameCompleted));
}

void CHUDManagerMP1GOC::OnAction_ChoiceMade(CStateManager& mgr, const CScriptMsg& msg,
                                            const SLdrIntActionPayload& payload) {
  mChoice = payload.x8_;
}

void CHUDManagerMP1GOC::OnAction_Quit(CStateManager& mgr, const CScriptMsg& msg) {
  static_cast< CHUDIOWinMP1* >(CHUDIOWin::Instance())->SetGameResult(CHUDIOWinMP1::kGR_Quit);
}

void CHUDManagerMP1GOC::OnAction_Continue(CStateManager& mgr, const CScriptMsg& msg) {
  static_cast< CHUDIOWinMP1* >(CHUDIOWin::Instance())->SetGameResult(CHUDIOWinMP1::kGR_LoseGame);
}

void CHUDManagerMP1GOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  mPercentageTextId = FindLinkedComponent(mgr.GetObjectManager(), skPercentageTextLink, skTextType);
  mTimeTextId = FindLinkedComponent(mgr.GetObjectManager(), skTimeTextLink, skTextType);
}

CTextPaneGOC* CHUDManagerMP1GOC::TextPane(CStateManager& mgr, TUniqueId id) const {
  return CTextPaneGOC::CastToPtr(mgr.ObjectManager().ComponentById(id));
}

void CHUDManagerMP1GOC::Think(CStateManager& mgr, float dt) {
  const CHUDIOWinMP1& window = *static_cast< const CHUDIOWinMP1* >(CHUDIOWin::Instance());
  const CHUDIOWinMP1::EGameResult result = window.GetGameResult();
  if (result != mGameResult) {
    switch (result) {
    case CHUDIOWinMP1::kGR_WinBad:
    case CHUDIOWinMP1::kGR_WinGood:
    case CHUDIOWinMP1::kGR_WinBest: {
      if (CTextPaneGOC* const text = TextPane(mgr, mPercentageTextId)) {
        static const rstl::string skPercentage("[95019A7A]_PercentageComplete");
        rstl::reserved_vector< CMessageTableManager::STextParam, 5 > params;
        params.push_back(NumberParam(window.GetItemPercentage(), 1));
        text->SetText(mgr, skPercentage, params);
      }
      if (CTextPaneGOC* const text = TextPane(mgr, mTimeTextId)) {
        static const rstl::string skTotalTime("[95019A7A]_TotalTime");
        const int minutes = int(window.GetPlayTime() / 60.0);
        rstl::reserved_vector< CMessageTableManager::STextParam, 5 > params;
        params.push_back(NumberParam(minutes / 60, 2));
        params.push_back(NumberParam(minutes % 60, 2));
        text->SetText(mgr, skTotalTime, params);
      }
      if (window.HasNewHardModeItems()) {
        QueueScriptMsgs(skSE_NewHardModeItems, mgr);
      }
      if (window.HasNewItems()) {
        QueueScriptMsgs(skSE_NewItems, mgr);
      }
      static const NScriptMsg::EScriptEvent skWinEvents[] = {skSE_WinBad, skSE_WinGood, skSE_WinBest};
      QueueScriptMsgs(skWinEvents[result - CHUDIOWinMP1::kGR_WinBad], mgr);
      break;
    }
    case CHUDIOWinMP1::kGR_PlayerDied:
      QueueScriptMsgs(skSE_PlayerDied, mgr);
      break;
    case CHUDIOWinMP1::kGR_DemoCompleted:
      QueueScriptMsgs(skSE_DemoCompleted, mgr);
      break;
    default:
      break;
    }
    mGameResult = result;
  }
  if (mSaveInterface.get() == nullptr) {
    return;
  }
  if (mChoice != -1 && mSaveInterface->ChoiceMade(mgr, mChoice)) {
    mChoice = -1;
  }
  const CSaveGameInterfaceMP1::EResult saved = mSaveInterface->Update(mgr, dt);
  const CSaveGameInterfaceMP1::ECardMenu menu = mSaveInterface->GetCardMenu();
  if (menu != mCardMenu) {
    switch (menu) {
    case CSaveGameInterfaceMP1::kCM_Writing:
    case CSaveGameInterfaceMP1::kCM_Creating:
      QueueScriptMsgs(skSE_SaveWriting, mgr);
      break;
    case CSaveGameInterfaceMP1::kCM_Corrupted:
      QueueScriptMsgs(skSE_SaveCorrupted, mgr);
      break;
    case CSaveGameInterfaceMP1::kCM_SaveReady:
      QueueScriptMsgs(skSE_SaveReady, mgr);
      break;
    default:
      break;
    }
    mCardMenu = menu;
  }
  if (saved != CSaveGameInterfaceMP1::kR_None) {
    QueueScriptMsgs(skSE_SaveFinished, mgr);
    mSaveInterface = rstl::single_ptr< CSaveGameInterfaceMP1 >();
  }
}

COMPONENT_CONSTRUCT(CHUDManagerMP1GOC)
COMPONENT_SIZE(CHUDManagerMP1GOC)
