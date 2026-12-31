#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NGameArea.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/SGOComponentInfo.hpp"
#include "rstl/new.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class IMP1EntityBaseGOC;

// New game objects at run time: a component that carries one of the GameCube game's entities, and a CEntityGOC that is
// linked to it.
namespace NUtilMP1GOC {

typedef rstl::vector< SConnection, SScriptAllocator > TConnections;

// From an object to its components.
static const NScriptMsg::EScriptLink skComponentLink = {'COMP'};

// The structure with the properties of a component: whoever creates one says it, with MP1GOC_PROPERTIES below.
template < typename T >
struct SPropertiesOf;

// In an area.
template < typename T >
T* CreateMP1GOC(CStateManager& mgr, bool active, TAreaId areaId, TConnections&& connections) {
  const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(areaId);
  const TUniqueId id = mgr.ObjectManager().AllocateUniqueId();
  SScriptLinkList links;
  SGOComponentInfo info(id, kInvalidEditorId, area->GetAssetId(), SGOComponentInfo::EActiveOnConstruction(active),
                        static_cast< TConnections&& >(connections), static_cast< SScriptLinkList&& >(links),
                        rstl::auto_ptr< const SGOComponentProperties >(NEW typename SPropertiesOf< T >::type()));
  T* component = NEW T(info);
  mgr.ObjectManager().RegisterComponent(*component);
  return component;
}

void CreateEntityGOC(CStateManager& mgr, CGuid editorId, TUniqueId component, TAreaId area, bool active,
                     const CTransform4f& xf, TConnections&& connections);
void CreateEntityGOC(CStateManager& mgr, SScriptLinkList&& links, TAreaId area, bool active, const CTransform4f& xf,
                     TConnections&& connections);
// With a second component; both are the object's.
void CreateEntityGOCWithSecondaryGOC(CStateManager& mgr, const IMP1EntityBaseGOC& component,
                                     const CGameObjectComponent& second, TAreaId area, bool active,
                                     const CTransform4f& xf, const TConnections& connections);

// The game inlines these two; the names are guesses.
template < typename T >
[[gnu::always_inline]] inline T* CreateGlobalMP1GOC(CStateManager& mgr, TUniqueId id, const CObjectId& areaAssetId) {
  TConnections connections;
  SScriptLinkList links;
  SGOComponentInfo info(id, kInvalidEditorId, areaAssetId, SGOComponentInfo::kAOC_Yes,
                        static_cast< TConnections&& >(connections), static_cast< SScriptLinkList&& >(links),
                        rstl::auto_ptr< const SGOComponentProperties >(NEW typename SPropertiesOf< T >::type()));
  T* component = NEW T(info);
  mgr.ObjectManager().RegisterComponent(*component);
  return component;
}
[[gnu::always_inline]] inline void AddComponentLink(SScriptLinkList& links, CGuid editorId, TUniqueId component) {
  links.reserve(1);
  links.push_back(SScriptLink(skComponentLink, SConnectionTarget(editorId, component), false, true));
}

// Both for no area in particular: the component without its entity, and its object. Guess: the game may repeat it.
// placement says where, when it comes to that.
template < typename T, typename Placement >
[[gnu::always_inline]] inline void CreateGlobalGameObjectAt(CStateManager& mgr, const Placement& placement) {
  const TUniqueId id = mgr.ObjectManager().AllocateUniqueId();
  T* component;
  {
    TConnections connections;
    SScriptLinkList links;
    const SGOComponentProperties* properties = NEW typename SPropertiesOf< T >::type();
    SGOComponentInfo info(id, kInvalidEditorId, NGameArea::GetGlobalAreaAssetId(mgr.GetType()),
                          SGOComponentInfo::kAOC_Yes, static_cast< TConnections&& >(connections),
                          static_cast< SScriptLinkList&& >(links),
                          rstl::auto_ptr< const SGOComponentProperties >(properties));
    component = NEW T(info);
    mgr.ObjectManager().RegisterComponent(*component);
  }
  const TUniqueId objectId = mgr.ObjectManager().AllocateUniqueId();
  TConnections connections;
  SScriptLinkList links;
  AddComponentLink(links, component->GetInstanceData().mEditorId, component->GetUniqueId());
  SGOComponentInfo info(objectId, kInvalidEditorId, NGameArea::GetGlobalAreaAssetId(mgr.GetType()),
                        SGOComponentInfo::kAOC_Yes, static_cast< TConnections&& >(connections),
                        static_cast< SScriptLinkList&& >(links), rstl::auto_ptr< const SGOComponentProperties >());
  const CEntityGOC::SGameObjectInfo objectInfo(placement(), CVector3f::skOneVector);
  mgr.ObjectManager().AddGlobalEntity(mgr, *NEW CEntityGOC(info, objectInfo));
}

template < typename T >
[[gnu::always_inline]] inline void CreateGlobalGameObject(CStateManager& mgr, const CTransform4f& xf) {
  CreateGlobalGameObjectAt< T >(mgr, [&xf]() -> const CTransform4f& { return xf; });
}

} // namespace NUtilMP1GOC

#define MP1GOC_PROPERTIES(Class, Properties)                                                                           \
  template <>                                                                                                          \
  struct NUtilMP1GOC::SPropertiesOf< Class > {                                                                         \
    typedef Properties type;                                                                                           \
  }
