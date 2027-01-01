#include "MetroidPrime/Components/CGeneratedCameraTargetGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "rstl/new.hpp"

COMPONENT_CASTS_SOURCE(CGeneratedCameraTargetGOC, 0x15cd6d82)

CGeneratedCameraTargetGOC::CGeneratedCameraTargetGOC(SGOComponentInfo& info) : CCameraTargetBaseGOC(info) {}

CGeneratedCameraTargetGOC::~CGeneratedCameraTargetGOC() {}

TUniqueId CGeneratedCameraTargetGOC::AddToEntity(CStateManager& mgr, CEntityGOC& entity) {
  rstl::auto_ptr< SGOComponentInstanceData > instance(NEW SGOComponentInstanceData());
  const TUniqueId id = mgr.ObjectManager().AllocateUniqueId();
  SGOComponentInfo info(id, entity.GetAreaAssetId(), SGOComponentInfo::kAOC_Yes, rstl::move(instance),
                        rstl::auto_ptr< const SGOComponentProperties >());
  CGeneratedCameraTargetGOC* const target = NEW CGeneratedCameraTargetGOC(info);
  mgr.ObjectManager().RegisterComponent(*target);
  entity.AddComponentRequest(mgr, *target);
  return target->GetUniqueId();
}

ICameraTargetGOC::ETargetPriority CGeneratedCameraTargetGOC::GetTargetPriority(const CStateManager& mgr) const {
  return GetCameraTargetPriority(mgr, kTP_Generated);
}

COMPONENT_TYPE_SOURCE(CGeneratedCameraTargetGOC, 0x15cd6d82)

void CGeneratedCameraTargetGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CGeneratedCameraTargetGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  CCameraTargetBaseGOC::OnAction_Delete(mgr, msg);
}
