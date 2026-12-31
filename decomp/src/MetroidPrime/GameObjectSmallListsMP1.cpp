#include "MetroidPrime/GameObjectSmallListsMP1.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"

class CActorMP1;
class CGameCameraMP1;
class CPhysicsActorMP1;
class CScriptAiJumpPointMP1;
class CScriptCoverPointMP1;
class CScriptDockMP1;
class CScriptDoorMP1;
class CScriptGrapplePointMP1;
class CScriptPlatformMP1;
class CScriptRoomAcousticsMP1;
class CScriptTriggerMP1;

// The component with the entity, unless either is about to go. Any component of the object will do.
static inline const IMP1EntityBaseGOC* FindEntity(const CStateManagerObject& objects,
                                                  const CGameObjectComponent& component) {
  typedef TSmallListCast< IMP1EntityBaseGOC > TCast;
  if (component.GetLoadState() == CGameObjectComponent::kLS_InGraveyard || TCast::ToConstPtr(component) == nullptr) {
    return nullptr;
  }
  const TUniqueId id =
      component.EntityGOC()->GetFirstComponentByInterfaceType(objects, EComponentInterfaceType(0x9461a096));
  const CGameObjectComponent* found = objects.GetComponentById(id);
  const IMP1EntityBaseGOC* carrier = found != nullptr ? TCast::ToConstPtr(*found) : nullptr;
  return carrier != nullptr && !carrier->GetEntityMP1()->IsInGraveyard() ? carrier : nullptr;
}

template < typename T >
static inline bool Carries(const IMP1EntityBaseGOC& carrier) {
  return TCastToConstPtr< T >(*carrier.GetEntityMP1()) != nullptr;
}

TEntityMP1List::TEntityMP1List() {}

bool TEntityMP1List::IsQualified(const CStateManagerObject& objects, const CGameObjectComponent& component) const {
  return FindEntity(objects, component) != nullptr;
}

TActorMP1List::TActorMP1List() {}

bool TActorMP1List::IsQualified(const CStateManagerObject& objects, const CGameObjectComponent& component) const {
  const IMP1EntityBaseGOC* carrier = FindEntity(objects, component);
  return carrier != nullptr && Carries< CActorMP1 >(*carrier);
}

TPhysicsActorMP1List::TPhysicsActorMP1List() {}

bool TPhysicsActorMP1List::IsQualified(const CStateManagerObject& objects, const CGameObjectComponent& component) const {
  const IMP1EntityBaseGOC* carrier = FindEntity(objects, component);
  return carrier != nullptr && Carries< CPhysicsActorMP1 >(*carrier);
}

TGameCameraMP1List::TGameCameraMP1List() {}

bool TGameCameraMP1List::IsQualified(const CStateManagerObject& objects, const CGameObjectComponent& component) const {
  const IMP1EntityBaseGOC* carrier = FindEntity(objects, component);
  return carrier != nullptr && Carries< CGameCameraMP1 >(*carrier);
}

TListeningAiMP1List::TListeningAiMP1List() {}

bool TListeningAiMP1List::IsQualified(const CStateManagerObject& objects, const CGameObjectComponent& component) const {
  const IMP1EntityBaseGOC* carrier = FindEntity(objects, component);
  if (carrier != nullptr) {
    if (const CPatternedMP1* ai = TCastToConstPtr< CPatternedMP1 >(*carrier->GetEntityMP1())) {
      return ai->IsListening();
    }
  }
  return false;
}

TAiWaypointMP1List::TAiWaypointMP1List() {}

bool TAiWaypointMP1List::IsQualified(const CStateManagerObject& objects, const CGameObjectComponent& component) const {
  const IMP1EntityBaseGOC* carrier = FindEntity(objects, component);
  return carrier != nullptr && (Carries< CScriptCoverPointMP1 >(*carrier) || Carries< CScriptAiJumpPointMP1 >(*carrier));
}

TPlatformAndDoorMP1List::TPlatformAndDoorMP1List() {}

bool TPlatformAndDoorMP1List::IsQualified(const CStateManagerObject& objects, const CGameObjectComponent& component) const {
  const IMP1EntityBaseGOC* carrier = FindEntity(objects, component);
  return carrier != nullptr && (Carries< CScriptPlatformMP1 >(*carrier) || Carries< CScriptDoorMP1 >(*carrier));
}

TDockMP1List::TDockMP1List() {}

bool TDockMP1List::IsQualified(const CStateManagerObject& objects, const CGameObjectComponent& component) const {
  const IMP1EntityBaseGOC* carrier = FindEntity(objects, component);
  return carrier != nullptr && Carries< CScriptDockMP1 >(*carrier);
}

TGrapplePointMP1List::TGrapplePointMP1List() {}

bool TGrapplePointMP1List::IsQualified(const CStateManagerObject& objects, const CGameObjectComponent& component) const {
  const IMP1EntityBaseGOC* carrier = FindEntity(objects, component);
  return carrier != nullptr && Carries< CScriptGrapplePointMP1 >(*carrier);
}

TRoomAcousticsMP1List::TRoomAcousticsMP1List() {}

bool TRoomAcousticsMP1List::IsQualified(const CStateManagerObject& objects, const CGameObjectComponent& component) const {
  const IMP1EntityBaseGOC* carrier = FindEntity(objects, component);
  return carrier != nullptr && Carries< CScriptRoomAcousticsMP1 >(*carrier);
}

TTriggerMP1List::TTriggerMP1List() {}

bool TTriggerMP1List::IsQualified(const CStateManagerObject& objects, const CGameObjectComponent& component) const {
  const IMP1EntityBaseGOC* carrier = FindEntity(objects, component);
  return carrier != nullptr && Carries< CScriptTriggerMP1 >(*carrier);
}
