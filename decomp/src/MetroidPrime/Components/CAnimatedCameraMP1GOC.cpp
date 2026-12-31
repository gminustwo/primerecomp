#include "MetroidPrime/Components/CAnimatedCameraMP1GOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimatedCameraMP1.hpp"
#include "rstl/vector.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueEventCriteria.hpp"

COMPONENT_CASTS_SOURCE(CAnimatedCameraMP1GOC, 0xcb3b5bea)

CAnimatedCameraMP1GOC::CAnimatedCameraMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CAnimatedCameraMP1GOC::~CAnimatedCameraMP1GOC() {}

COMPONENT_TYPE_SOURCE(CAnimatedCameraMP1GOC, 0xcb3b5bea)

void CAnimatedCameraMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x58fdfb63:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0x89f1b0ba:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  }
}

void CAnimatedCameraMP1GOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

NScriptMsg::EScriptAction CAnimatedCameraMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x89f1b0ba};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x58fdfb63};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CAnimatedCameraMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x58fdfb63:
    return kSM_Deactivate;
  case 0x89f1b0ba:
    return kSM_Activate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CAnimatedCameraMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x2ecb8f8c};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x109eebd8};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CAnimatedCameraMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x109eebd8:
    return kSS_Inactive;
  case 0x2ecb8f8c:
    return kSS_Active;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CAnimatedCameraMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_CinematicCamera = {0xc430d1ea};
static const NScriptMsg::EScriptLink skSL_PreventRender = {0x17b357da};
static const NScriptMsg::EScriptLink skSL_CinematicActor = {0x42f3336f};

void CAnimatedCameraMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const CCameraManagerMP1& cameras = *static_cast< CStateManagerGameLogicMP1* >(mgr.GameLogic())->GetCameraManager();
  mEntity.emplace(CEntityInfoMP1(this, kSOT_Unknown), EntityGOC()->Placement().mTransform,
                  Properties< SLdrAnimatedCameraMP1 >(), cameras.GetDefaultNearClipDistance(),
                  cameras.GetDefaultFarClipDistance());
}

void CAnimatedCameraMP1GOC::AreaEntitiesLoaded(CStateManager& mgr) {
  IMP1EntityBaseGOC::AreaEntitiesLoaded(mgr);
  const CStateManagerObject& objects = mgr.GetObjectManager();
  mEntity->SetCinematicCameraId(mgr, FindLinkedObject(objects, skSL_CinematicCamera));
  rstl::vector< TUniqueId > preventRender;
  FindLinkedObjects(objects, skSL_PreventRender, preventRender);
  mEntity->SetPreventRenderIds(mgr, preventRender);
  rstl::vector< TUniqueId > actors;
  FindLinkedObjects(objects, skSL_CinematicActor, actors);
  mEntity->SetCinematicActorIds(mgr, actors);
}

void CAnimatedCameraMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CAnimatedCameraMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CAnimatedCameraMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

COMPONENT_CONSTRUCT(CAnimatedCameraMP1GOC)
COMPONENT_SIZE(CAnimatedCameraMP1GOC)

static const NScriptMsg::EScriptEvent skScriptEvent = {0x1fa3ec11};

void CAnimatedCameraMP1GOC::SendAnimationScriptEvent(CStateManager& mgr, uint event) {
  const SConnectionRange connections = GetConnectionRange(skScriptEvent, ETypedefInterfaceType(0xa62a133d));
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; it != end; ++it) {
    if (static_cast< const SLdrDataEnumValueEventCriteria& >(*it->mCriteria).x8_.GetId() == event) {
      QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(),
                                       NScriptMsg::SOriginator(GetUniqueId(), EntityGOC()->GetTransform()));
    }
  }
}
