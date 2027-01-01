#include "MetroidPrime/Components/CWorldTransitionGOC.hpp"

#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/TOptionalToken.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameGlobalObjects.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CTextPaneGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBoolActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueEventCriteria.hpp"
#include "rstl/ncrc_ptr.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_BeginTransitionUp = {0x24305e09};
static const NScriptMsg::EScriptEvent skSE_BeginTransitionDown = {0x9f897ad0};
static const NScriptMsg::EScriptEvent skSE_GameLoadComplete = {0x098e8237};
static const NScriptMsg::EScriptEvent skSE_TransitionEnded = {0xff8edcdc};
static const NScriptMsg::EScriptEvent skSE_BeginPrimaryAnimation = {0xb62a7d19};
static const NScriptMsg::EScriptEvent skSE_BeginSecondaryAnimation = {0x92c5e5e8};
static const NScriptMsg::EScriptEvent skSE_CrossFadeComplete = {0xf452c9bc};
static const NScriptMsg::EScriptEvent skSE_BecomeBackgroundScene = {0x12156ebd};
static const NScriptMsg::EScriptEvent skSE_BecomeForegroundScene = {0x8d43608a};
static const NScriptMsg::EScriptEvent skSE_PlayerWeaponChanged = {0xc85efb21};
static const NScriptMsg::EScriptEvent skSE_PlayerSuitChanged = {0x611388ea};
static const NScriptMsg::EScriptEvent skSE_BeginTextTeleport = {0xf6df5ff9};
static const NScriptMsg::EScriptLink skSL_TextPane = {0xd537d4fd};

// Only to those whose criteria name the value.
static inline void QueueToMatchingConnections(CGameObjectComponent& component, CStateManager& mgr,
                                              const NScriptMsg::EScriptEvent& event, const CDataEnumValue& value) {
  SLdrDataEnumValueActionPayload values;
  values.mValue = value;
  const rstl::ncrc_ptr< SLdrDataEnumValueActionPayload > payload =
      rstl::make_ncrc_ptr< SLdrDataEnumValueActionPayload >(rstl::move(values));
  if (!component.IsReallyActive()) {
    return;
  }
  const NScriptMsg::SOriginator originator = OriginatorOf(component);
  const SConnectionRange connections = component.GetConnectionRange(event, ETypedefInterfaceType(0xa62a133d));
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; it != end; ++it) {
    if (static_cast< const SLdrDataEnumValueEventCriteria& >(*it->mCriteria).x8_ == value) {
      component.QueueScriptMessagesForConnection(mgr, *it, AsPayload(payload), originator);
    }
  }
}

COMPONENT_CASTS_SOURCE(CWorldTransitionGOC, 0x564dee0f)

COMPONENT_TYPE_SOURCE(CWorldTransitionGOC, 0x564dee0f)

COMPONENT_INTERFACE_SOURCE(CWorldTransitionGOC, 0x564dee0f)

void CWorldTransitionGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x2043b3f1:
    OnAction_TeleportTextStarted(mgr, msg, PayloadOf< SLdrBoolActionPayload >(msg));
    break;
  case 0x408cd42e:
    OnAction_TeleportTextFinished(mgr, msg);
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
  }
}

void CWorldTransitionGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CWorldTransitionGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CWorldTransitionGOC::CWorldTransitionGOC(SGOComponentInfo& info)
: CGameObjectComponent(info), mTextPaneId(kInvalidUniqueId) {}

CWorldTransitionGOC::~CWorldTransitionGOC() {}

void CWorldTransitionGOC::OnAction_TeleportTextStarted(CStateManager& mgr, const CScriptMsg& msg, const SLdrBoolActionPayload& payload) {
  if (payload.x8_ && mTextSound.valid()) {
    mTextSoundHandle = NEntityUtils::Play2DSound(*EntityGOC(), ***mTextSound, 1.f);
  }
}

void CWorldTransitionGOC::OnAction_TeleportTextFinished(CStateManager& mgr, const CScriptMsg& msg) {
  CWorldTransitionIOWin::OnTeleportTextFinished();
}

void CWorldTransitionGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  mTextPaneId = FindLinkedComponent(mgr.GetObjectManager(), skSL_TextPane, EComponentInterfaceType(0x47f1169b));
}

void CWorldTransitionGOC::OnBeginTransitionUp(CStateManager& mgr) { QueueScriptMsgs(skSE_BeginTransitionUp, mgr); }

void CWorldTransitionGOC::OnBeginTransitionDown(CStateManager& mgr) { QueueScriptMsgs(skSE_BeginTransitionDown, mgr); }

void CWorldTransitionGOC::OnGameLoadComplete(CStateManager& mgr) { QueueScriptMsgs(skSE_GameLoadComplete, mgr); }

void CWorldTransitionGOC::OnTransitionEnded(CStateManager& mgr) { QueueScriptMsgs(skSE_TransitionEnded, mgr); }

void CWorldTransitionGOC::OnBeginPrimaryAnimation(CStateManager& mgr) { QueueScriptMsgs(skSE_BeginPrimaryAnimation, mgr); }

void CWorldTransitionGOC::OnBeginSecondaryAnimation(CStateManager& mgr) { QueueScriptMsgs(skSE_BeginSecondaryAnimation, mgr); }

void CWorldTransitionGOC::OnNotifyCrossFadeComplete(CStateManager& mgr) { QueueScriptMsgs(skSE_CrossFadeComplete, mgr); }

void CWorldTransitionGOC::OnBecomeBackgroundScene(CStateManager& mgr) { QueueScriptMsgs(skSE_BecomeBackgroundScene, mgr); }

void CWorldTransitionGOC::OnBecomeForegroundScene(CStateManager& mgr) { QueueScriptMsgs(skSE_BecomeForegroundScene, mgr); }

void CWorldTransitionGOC::OnPlayerWeaponChanged(CStateManager& mgr, const CDataEnumValue& beam) {
  QueueToMatchingConnections(*this, mgr, skSE_PlayerWeaponChanged, beam);
}

void CWorldTransitionGOC::OnPlayerSuitChanged(CStateManager& mgr, const CDataEnumValue& suit) {
  QueueToMatchingConnections(*this, mgr, skSE_PlayerSuitChanged, suit);
}

void CWorldTransitionGOC::OnBeginTextTeleport(CStateManager& mgr, const NWorldTransitionIOWin::STextTeleportData& data) {
  if (CTextPaneGOC* const textPane = CTextPaneGOC::CastToPtr(mgr.ObjectManager().ComponentById(mTextPaneId))) {
    textPane->SetText(mgr, data.mText);
    mTextSound = TOptionalToken< CAudioSoundEffect >::GetObjLocked(*gpResourceStore, data.mSoundId, EntityGOC()->GetAreaAssetId());
  }
  QueueScriptMsgs(skSE_BeginTextTeleport, mgr);
}

COMPONENT_CONSTRUCT(CWorldTransitionGOC)
COMPONENT_SIZE(CWorldTransitionGOC)
