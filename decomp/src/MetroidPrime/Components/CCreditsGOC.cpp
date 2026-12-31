#include "MetroidPrime/Components/CCreditsGOC.hpp"

#include "Kyoto/Basics/COsContext.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Text/CMessageTableManager.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CTextPaneGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCredits.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntEventCriteria.hpp"
#include "rstl/string.hpp"

static const NScriptMsg::EScriptAction skActivate = {'ACTV'};
static const NScriptMsg::EScriptAction skDeactivate = {'ICTV'};
// The names are guesses.
static const NScriptMsg::EScriptEvent skEntryStarted = {0xab0b15bf};
static const NScriptMsg::EScriptEvent skEntryEnded = {0x464784f7};
static const NScriptMsg::EScriptEvent skCreditsEnded = {0x4df0b7f7};
static const NScriptMsg::EScriptLink skTextPanes0 = {0x1e0443fb};
static const NScriptMsg::EScriptLink skTextPanes1 = {0x2863dec4};
static const NScriptMsg::EScriptLink skTextPanes2 = {0x030d5d54};
static const EComponentInterfaceType skTextPaneInterface = EComponentInterfaceType(0x47f1169b);
static const ETypedefInterfaceType skIntCriteria = ETypedefInterfaceType(0x0ceae520);
static const rstl::u16string skSkip(rstl::u16string::literal_t(), u"<SKIP>"); // a line for other versions of the game

COMPONENT_CASTS_SOURCE(CCreditsGOC, 0xa60583cc)

COMPONENT_TYPE_SOURCE(CCreditsGOC, 0xa60583cc)

COMPONENT_INTERFACE_SOURCE(CCreditsGOC, 0xa60583cc)

void CCreditsGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x6d06737a:
    OnAction_Start(mgr, msg);
    break;
  case 0xc3200625:
    OnAction_Pause(mgr, msg);
    break;
  }
}

void CCreditsGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
}

void CCreditsGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

CCreditsGOC::CCreditsGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CCreditsGOC::Think)
, mNextEntry(0)
, mEntries()
, mNextPlace(0)
, mNextTextPane()
, mSpeed(0.f) {
  const SLdrCredits& properties = Properties< SLdrCredits >();
  switch (COsContext::GetRegion()) {
  case COsContext::kRE_Japan:
    mSpeed = properties.x3c_;
    break;
  case COsContext::kRE_America:
    mSpeed = properties.x34_;
    break;
  case COsContext::kRE_Europe:
  case COsContext::ERegion(3):
    mSpeed = properties.x38_;
    break;
  case COsContext::kRE_China:
  case COsContext::kRE_Korea:
  case COsContext::kRE_Taiwan:
    mSpeed = properties.x40_;
    break;
  }
}

CCreditsGOC::~CCreditsGOC() {}

void CCreditsGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  FindLinkedComponents(mgr.GetObjectManager(), skTextPanes0, skTextPaneInterface, mTextPanes[0]);
  FindLinkedComponents(mgr.GetObjectManager(), skTextPanes1, skTextPaneInterface, mTextPanes[1]);
  FindLinkedComponents(mgr.GetObjectManager(), skTextPanes2, skTextPaneInterface, mTextPanes[2]);
}

void CCreditsGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    DeactivateTextPanes(mgr);
  }
}

void CCreditsGOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mThinkSlot.SetActive(true);
    mNextEntry = 0;
    mNextPlace = 0;
    for (int& next : mNextTextPane) {
      next = 0;
    }
    StartNextEntry(mgr);
  }
}

void CCreditsGOC::OnAction_Pause(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mThinkSlot.SetActive(false);
  }
}

CTextPaneGOC* CCreditsGOC::TextPane(CStateManager& mgr, TUniqueId id) const {
  return CTextPaneGOC::CastToPtr(mgr.ObjectManager().ComponentById(id));
}

void CCreditsGOC::DeactivateTextPanes(CStateManager& mgr) {
  for (int i = 0; i < kEntryCount; ++i) {
    if (mEntries[i].mEntry != -1) {
      if (CTextPaneGOC* const textPane = TextPane(mgr, mEntries[i].mTextPaneId)) {
        textPane->QueueScriptMsgToGameObject(skDeactivate, rstl::rc_ptr< SLdrActionPayload >());
      }
    }
  }
  mThinkSlot.SetActive(false);
}

void CCreditsGOC::SetTextPaneTranslation(CTextPaneGOC* textPane, float top, float time) {
  CEntityGOC* const entity = textPane->EntityGOC();
  const CVector3f& at = entity->Placement().mTranslation;
  const float part = time / Properties< SLdrCredits >().x30_;
  entity->SetTranslation(CVector3f(at.GetX(), (part * 2.f - 1.f) * top, at.GetZ()));
}

void CCreditsGOC::SendEntryEvent(CStateManager& mgr, NScriptMsg::EScriptEvent event, int entry) {
  const SConnectionRange connections = GetConnectionRange(event, skIntCriteria);
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; it != end; ++it) {
    if (static_cast< const SLdrIntEventCriteria& >(*it->mCriteria).x8_ == entry) {
      QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(),
                                       NScriptMsg::SOriginator(GetUniqueId(), EntityGOC()->Placement().mTransform));
    }
  }
}

void CCreditsGOC::StartNextEntry(CStateManager& mgr) {
  if (mNextEntry >= Properties< SLdrCredits >().x8_.size()) {
    return;
  }
  const SLdrCreditsEntry& entry = Properties< SLdrCredits >().x8_[mNextEntry];
  const int index = mNextTextPane[entry.mCreditsStyle];
  mNextTextPane[entry.mCreditsStyle] = (index + 1) % mTextPanes[entry.mCreditsStyle].size();
  const TUniqueId id = mTextPanes[entry.mCreditsStyle][index];
  CTextPaneGOC* const textPane = TextPane(mgr, id);
  if (textPane == nullptr) {
    DeactivateTextPanes(mgr);
    QueueScriptMsgs(skCreditsEnded, mgr);
    return;
  }
  const int place = mNextPlace;
  mNextPlace = (place + 1) & (kEntryCount - 1);
  mEntries[place] = SEntry(mNextEntry, id, entry.x1c_);
  while (++mNextEntry < Properties< SLdrCredits >().x8_.size()) {
    const char* const text = Properties< SLdrCredits >().x8_[mNextEntry].x0_.c_str();
    if (CMessageTableManager::Instance()->StringExists(text)) {
      const rstl::u16string& string = CMessageTableManager::Instance()->GetString(text);
      if (!string.empty() && string != skSkip) {
        break;
      }
    }
  }
  SetTextPaneTranslation(textPane, mgr.GetGameInstanceState()->GetHUDState().GetNormalizedToWorld().Get(1, 1), 0.f);
  textPane->SetText(mgr, entry.x0_);
}

void CCreditsGOC::Think(CStateManager& mgr, float dt) {
  const float top = mgr.GetGameInstanceState()->GetHUDState().GetNormalizedToWorld().Get(1, 1);
  dt *= mSpeed;
  bool startsNext = false;
  bool ended = false;
  for (int i = 0; i < kEntryCount; ++i) {
    SEntry& entry = mEntries[i];
    if (entry.mEntry == -1) {
      continue;
    }
    CTextPaneGOC* const textPane = TextPane(mgr, entry.mTextPaneId);
    if (textPane == nullptr) {
      continue;
    }
    if (!entry.mShown) {
      entry.mDelay -= dt;
      if (entry.mDelay <= 0.f) {
        textPane->QueueScriptMsgToGameObject(skActivate, rstl::rc_ptr< SLdrActionPayload >());
        entry.mShown = true;
        SendEntryEvent(mgr, skEntryStarted, entry.mEntry);
      }
      continue;
    }
    entry.mTime += dt;
    SetTextPaneTranslation(textPane, top, entry.mTime);
    CAABox bounds;
    if (textPane->GetBounds(bounds)) {
      const float bottom = bounds.GetCenterBottom().GetY();
      if (bottom >= top) {
        SendEntryEvent(mgr, skEntryEnded, entry.mEntry);
        textPane->QueueScriptMsgToGameObject(skDeactivate, rstl::rc_ptr< SLdrActionPayload >());
        ended |= entry.mEntry == Properties< SLdrCredits >().x8_.size() - 1;
        entry.mEntry = -1;
      } else if (bottom >= -top && !entry.mFullyShown) {
        startsNext = true;
        entry.mFullyShown = true;
      }
    }
  }
  if (ended) {
    QueueScriptMsgs(skCreditsEnded, mgr);
    mThinkSlot.SetActive(false);
  } else if (startsNext) {
    StartNextEntry(mgr);
  }
}

COMPONENT_CONSTRUCT(CCreditsGOC)
COMPONENT_SIZE(CCreditsGOC)
