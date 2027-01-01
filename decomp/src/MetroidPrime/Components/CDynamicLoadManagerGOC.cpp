#include "MetroidPrime/Components/CDynamicLoadManagerGOC.hpp"

#include "Kyoto/Basics/CStringExtras.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CLoadUnitControllerGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLoadUnitController.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skLoadUnitLink = {0xd86b1ec5};

COMPONENT_CASTS_SOURCE(CDynamicLoadManagerGOC, 0xee0d6fd4)

CDynamicLoadManagerGOC::CDynamicLoadManagerGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

COMPONENT_TYPE_SOURCE(CDynamicLoadManagerGOC, 0xee0d6fd4)

COMPONENT_INTERFACE_SOURCE(CDynamicLoadManagerGOC, 0xee0d6fd4)

void CDynamicLoadManagerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CDynamicLoadManagerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CDynamicLoadManagerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CDynamicLoadManagerGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  FindLinkedComponents(mgr.GetObjectManager(), skLoadUnitLink, EComponentInterfaceType(0x4c53a836), mLoadUnits);
  for (const TUniqueId& id : mLoadUnits) {
    if (CLoadUnitControllerGOC* controller =
            CLoadUnitControllerGOC::CastToPtr(mgr.ObjectManager().ComponentById(id))) {
      controller->SetDynamicLoadManagerId(GetUniqueId());
    }
  }
}

void CDynamicLoadManagerGOC::StartLoad(CStateManager& mgr, const char* name) {
  if (CLoadUnitControllerGOC* controller = LoadUnitController(mgr, name)) {
    controller->StartLoad();
  }
}

CLoadUnitControllerGOC* CDynamicLoadManagerGOC::LoadUnitController(CStateManager& mgr, const char* name) {
  for (const TUniqueId& id : mLoadUnits) {
    if (CLoadUnitControllerGOC* controller =
            CLoadUnitControllerGOC::CastToPtr(mgr.ObjectManager().ComponentById(id))) {
      const SLdrLoadUnitController& properties =
          static_cast< const SLdrLoadUnitController& >(controller->GetProperties());
      if (CStringExtras::CompareCaseInsensitive(properties.x30_, rstl::string_l(name)) == 0) {
        return controller;
      }
    }
  }
  return nullptr;
}

void CDynamicLoadManagerGOC::StartUnload(CStateManager& mgr, const char* name) {
  if (CLoadUnitControllerGOC* controller = LoadUnitController(mgr, name)) {
    controller->StartUnload();
  }
}

void CDynamicLoadManagerGOC::NotifyLoadFinished(CStateManager& mgr, CLoadUnitControllerGOC& loadUnitControllerGOC) {}

void CDynamicLoadManagerGOC::NotifyUnloadFinished(CStateManager& mgr, CLoadUnitControllerGOC& loadUnitControllerGOC) {}

CDynamicLoadManagerGOC::~CDynamicLoadManagerGOC() {}

COMPONENT_CONSTRUCT(CDynamicLoadManagerGOC)
COMPONENT_SIZE(CDynamicLoadManagerGOC)
