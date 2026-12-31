#include "MetroidPrime/Components/CCameraManagerGOC.hpp"

#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraManager.hpp"

static constexpr EComponentInterfaceType kInterfaceType = EComponentInterfaceType(0xbc9a60ae);

// One for each path type; the last two have none.
static constexpr NScriptMsg::EScriptLink kCameraPaths[] = {
    {0x59fcf0f7}, {0xf7ecbb54}, {0x7af529ec}, {0x228c341b}, {0x82daca5c},
    {0x35de619b}, {0x5aff1256}, {0x1c14acf1}, {0},          {0},
};
static constexpr NScriptMsg::EScriptLink kOtherManager = {0x5b16c086}; // the name is a guess

COMPONENT_CASTS_SOURCE(CCameraManagerGOC, 0xbc9a60ae)

CCameraManagerGOC::CCameraManagerGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CCameraManagerGOC::~CCameraManagerGOC() {}

COMPONENT_TYPE_SOURCE(CCameraManagerGOC, 0xbc9a60ae)

COMPONENT_INTERFACE_SOURCE(CCameraManagerGOC, 0xbc9a60ae)

void CCameraManagerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 'XDEL': // or ClearCameraPaths: they do the same
  case 0x7d89d50d: // or ClearCameraPaths: they do the same
    OnAction_Delete(mgr, msg);
    break;
  case 0x837c0548:
    OnAction_SetCameraPaths(mgr, msg);
    break;
  }
}

void CCameraManagerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    ClearCameraPaths(mgr);
  }
}

void CCameraManagerGOC::OnAction_SetCameraPaths(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetCameraPaths(mgr);
  }
}

void CCameraManagerGOC::OnAction_ClearCameraPaths(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    ClearCameraPaths(mgr);
  }
}

void CCameraManagerGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (Properties< SLdrCameraManager >().x8_ && IsReallyActive()) {
    SetCameraPaths(mgr);
  }
}

void CCameraManagerGOC::SetCameraPaths(CStateManager& mgr) {
  NCameraData::TCameraPaths paths;
  GetCameraPaths(mgr, paths);
  mgr.DisplayManager()->CameraManager()->SetCameraPaths(GetUniqueId(), paths);
}

void CCameraManagerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    ClearCameraPaths(mgr);
  }
}

void CCameraManagerGOC::ClearCameraPaths(CStateManager& mgr) {
  CCameraManager* const manager = mgr.DisplayManager()->CameraManager();
  if (GetUniqueId() == manager->GetCameraPathSourceId()) {
    manager->ClearCameraPaths();
  }
}

// Its own, and for those that it hasn't the ones of the managers it is linked to.
void CCameraManagerGOC::GetCameraPaths(CStateManager& mgr, NCameraData::TCameraPaths& paths) const {
  paths = NCameraData::get_initialized_camera_paths(mgr, *this, kCameraPaths);
  rstl::vector< TUniqueId > ids;
  FindLinkedComponents(mgr.GetObjectManager(), kOtherManager, kInterfaceType, ids);
  NCameraData::TCameraPaths others;
  for (const TUniqueId id : ids) {
    static_cast< const CCameraManagerGOC* >(mgr.GetObjectManager().GetComponentById(id))->GetCameraPaths(mgr, others);
    for (int i = 0; i < 10; ++i) {
      if (paths[i] == kInvalidUniqueId) {
        paths[i] = others[i];
      }
    }
  }
}

COMPONENT_CONSTRUCT(CCameraManagerGOC)
COMPONENT_SIZE(CCameraManagerGOC)
