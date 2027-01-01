#include "MetroidPrime/GameObjectSmallLists.hpp"

TTouchableList::TTouchableList(NGameObjectList::EQualification qualification) : CGameObjectSmallList(qualification) {}

// Only while it is there and everything about it is active.
bool TTouchableList::IsQualified(const CStateManagerObject&, const CGameObjectComponent& component) const {
  return component.GetLoadState() != CGameObjectComponent::kLS_InGraveyard &&
         TSmallListCast< ITouchableGOC >::ToConstPtr(component) != nullptr && component.IsThere() && component.IsReallyActive();
}

TLiquidVolumeList::TLiquidVolumeList() : CGameObjectSmallList(NGameObjectList::kQ_Fixed) {}
TWaterRenderVolumeList::TWaterRenderVolumeList() : CGameObjectSmallList(NGameObjectList::kQ_Fixed) {}
TRoomControllerList::TRoomControllerList() : CGameObjectSmallList(NGameObjectList::kQ_Fixed) {}
TRoomPreloaderList::TRoomPreloaderList() : CGameObjectSmallList(NGameObjectList::kQ_Fixed) {}
TOrbitTargetList::TOrbitTargetList() : CGameObjectSmallList(NGameObjectList::kQ_CanChange) {}

bool TOrbitTargetList::IsQualified(const CStateManagerObject&, const CGameObjectComponent&) const { return true; }

TCreatureBaseList::TCreatureBaseList() : CGameObjectSmallList(NGameObjectList::kQ_Fixed) {}
TAiTargetList::TAiTargetList() : CGameObjectSmallList(NGameObjectList::kQ_Fixed) {}
TWanderPointList::TWanderPointList() : CGameObjectSmallList(NGameObjectList::kQ_Fixed) {}
TFlowPathList::TFlowPathList() : CGameObjectSmallList(NGameObjectList::kQ_Fixed) {}
TModConList::TModConList() : CGameObjectSmallList(NGameObjectList::kQ_Fixed) {}
TProjectileList::TProjectileList() : CGameObjectSmallList(NGameObjectList::kQ_Fixed) {}
TPlayerEventListenerList::TPlayerEventListenerList() : CGameObjectSmallList(NGameObjectList::kQ_Fixed) {}
TCreatureContextInteractionList::TCreatureContextInteractionList() : CGameObjectSmallList(NGameObjectList::kQ_Fixed) {}
TCoverPointList::TCoverPointList() : CGameObjectSmallList(NGameObjectList::kQ_Fixed) {}
TFleePointList::TFleePointList() : CGameObjectSmallList(NGameObjectList::kQ_Fixed) {}
TSniperPointList::TSniperPointList() : CGameObjectSmallList(NGameObjectList::kQ_Fixed) {}
TAttackManagerList::TAttackManagerList() : CGameObjectSmallList(NGameObjectList::kQ_Fixed) {}
TPointOfInterestList::TPointOfInterestList() : CGameObjectSmallList(NGameObjectList::kQ_Fixed) {}
TDockDoorList::TDockDoorList() : CGameObjectSmallList(NGameObjectList::kQ_Fixed) {}
TCollisionProbeList::TCollisionProbeList() : CGameObjectSmallList(NGameObjectList::kQ_Fixed) {}
