#include "MetroidPrime/NUtilMP1GOC.hpp"

#include "MetroidPrime/IMP1EntityBaseGOC.hpp"

void NUtilMP1GOC::CreateEntityGOC(CStateManager& mgr, CGuid editorId, TUniqueId component, TAreaId area, bool active,
                                  const CTransform4f& xf, TConnections&& connections) {
  SScriptLinkList links;
  AddComponentLink(links, editorId, component);
  CreateEntityGOC(mgr, static_cast< SScriptLinkList&& >(links), area, active, xf,
                  static_cast< TConnections&& >(connections));
}

void NUtilMP1GOC::CreateEntityGOC(CStateManager& mgr, SScriptLinkList&& links, TAreaId areaId, bool active,
                                  const CTransform4f& xf, TConnections&& connections) {
  const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(areaId);
  const TUniqueId id = mgr.ObjectManager().AllocateUniqueId();
  SGOComponentInfo info(id, kInvalidEditorId, area->GetAssetId(), SGOComponentInfo::EActiveOnConstruction(active),
                        static_cast< TConnections&& >(connections), static_cast< SScriptLinkList&& >(links),
                        rstl::auto_ptr< const SGOComponentProperties >());
  const CEntityGOC::SGameObjectInfo objectInfo(xf, CVector3f::skOneVector);
  mgr.ObjectManager().AddAreaEntity(mgr, *area, *NEW CEntityGOC(info, objectInfo), kInvalidUniqueId,
                                    CStateManagerObject::kIART_No);
}

void NUtilMP1GOC::CreateEntityGOCWithSecondaryGOC(CStateManager& mgr, const IMP1EntityBaseGOC& component,
                                                  const CGameObjectComponent& second, TAreaId area, bool active,
                                                  const CTransform4f& xf, const TConnections& connections) {
  TConnections copy(connections);
  SScriptLinkList links;
  links.reserve(2);
  links.push_back(SScriptLink(skComponentLink,
                              SConnectionTarget(component.GetInstanceData().mEditorId, component.GetUniqueId()), false,
                              true));
  links.push_back(SScriptLink(
      skComponentLink, SConnectionTarget(second.GetInstanceData().mEditorId, second.GetUniqueId()), false, true));
  CreateEntityGOC(mgr, static_cast< SScriptLinkList&& >(links), area, active, xf, static_cast< TConnections&& >(copy));
}
