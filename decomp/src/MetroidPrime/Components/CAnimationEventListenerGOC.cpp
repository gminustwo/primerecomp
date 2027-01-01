#include "MetroidPrime/Components/CAnimationEventListenerGOC.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CRenderGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimationEventListener.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueEventCriteria.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethod.hpp"

// One for each type of event. The names are guesses.
static const NScriptMsg::EScriptEvent skScriptEvent0 = {0x6e245149};
static const NScriptMsg::EScriptEvent skScriptEvent1 = {0xd41ef480};
static const NScriptMsg::EScriptEvent skScriptEvent2 = {0xe62a2bbc};
static const NScriptMsg::EScriptLink skAnimated = {0x5b25119};

COMPONENT_CASTS_SOURCE(CAnimationEventListenerGOC, 0xc3ccc605)

CAnimationEventListenerGOC::CAnimationEventListenerGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CAnimationEventListenerGOC::~CAnimationEventListenerGOC() {}

COMPONENT_TYPE_SOURCE(CAnimationEventListenerGOC, 0xc3ccc605)

COMPONENT_INTERFACE_SOURCE(CAnimationEventListenerGOC, 0xc3ccc605)

void CAnimationEventListenerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  }
}

void CAnimationEventListenerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CAnimationEventListenerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CAnimationEventListenerGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (Properties< SLdrAnimationEventListener >().x8_) {
    CStateManagerObject& objects = mgr.ObjectManager();
    CGameObjectComponent* const render =
        objects.ComponentById(FindLinkedComponent(objects, skAnimated, EComponentInterfaceType(0xdf31ec16)));
    CChar* character = nullptr;
    if (render != nullptr) {
      character = static_cast< CRenderGOC* >(render)->Character();
    } else if (CEntityGOC* const entity =
                   NGOCUtils::RepresentativeEntity(FindLinkedObject(objects, skAnimated), mgr)) {
      if (IRenderMethod* const method = entity->FirstRenderMethod(mgr)) {
        character = method->Character();
      }
    }
    if (character != nullptr) {
      character->ConnectScriptSignal(&CAnimationEventListenerGOC::OnScriptEvent, this);
    }
  }
}

static inline const NScriptMsg::EScriptEvent& EventOf(uint type) {
  switch (type) {
  case 0:
    return skScriptEvent0;
  case 1:
    return skScriptEvent1;
  case 2:
    return skScriptEvent2;
  default:
    return NScriptMsg::skNoEvent;
  }
}

void CAnimationEventListenerGOC::OnScriptEvent(void* self, const CAnimScriptNotify& notify) {
  CAnimationEventListenerGOC& listener = *static_cast< CAnimationEventListenerGOC* >(self);
  if (listener.IsReallyActive()) {
    const CStateManager& mgr = *notify.GetStateManager();
    const NScriptMsg::SOriginator originator = OriginatorOf(listener);
    const SConnectionRange connections =
        listener.GetConnectionRange(EventOf(notify.GetType()), ETypedefInterfaceType(0xa62a133d));
    for (SConnectionRange::const_iterator it = connections.begin(); it != connections.end(); ++it) {
      if (notify.GetValue() == static_cast< const SLdrDataEnumValueEventCriteria& >(*it->mCriteria).x8_.GetId()) {
        listener.QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), originator);
      }
    }
  }
}

void CAnimationEventListenerGOC::OnScriptEventExternal(const CAnimScriptNotify& notify) {
  if (IsReallyActive()) {
    OnScriptEvent(this, notify);
  }
}

COMPONENT_CONSTRUCT(CAnimationEventListenerGOC)
COMPONENT_SIZE(CAnimationEventListenerGOC)
