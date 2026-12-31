#pragma once

#include "MetroidPrime/CGameObjectSmallList.hpp"
#include "MetroidPrime/Components/CAiTargetGOC.hpp"
#include "MetroidPrime/Components/CAttackManagerGOC.hpp"
#include "MetroidPrime/Components/CCollisionProbeGOC.hpp"
#include "MetroidPrime/Components/CCoverPointGOC.hpp"
#include "MetroidPrime/Components/CCreatureBaseGOC.hpp"
#include "MetroidPrime/Components/CCreatureContextInteractionGOC.hpp"
#include "MetroidPrime/Components/CDockDoorGOC.hpp"
#include "MetroidPrime/Components/CFleePointGOC.hpp"
#include "MetroidPrime/Components/CFlowPathGOC.hpp"
#include "MetroidPrime/Components/CLiquidVolumeGOC.hpp"
#include "MetroidPrime/Components/CModConGOC.hpp"
#include "MetroidPrime/Components/COrbitTargetGOC.hpp"
#include "MetroidPrime/Components/CPlayerEventListenerGOC.hpp"
#include "MetroidPrime/Components/CPointOfInterestGOC.hpp"
#include "MetroidPrime/Components/CRoomControllerGOC.hpp"
#include "MetroidPrime/Components/CRoomPreloaderGOC.hpp"
#include "MetroidPrime/Components/CSniperPointGOC.hpp"
#include "MetroidPrime/Components/CWanderPointGOC.hpp"
#include "MetroidPrime/Components/CWaterRenderVolumeGOC.hpp"
#include "MetroidPrime/Components/IProjectileGOC.hpp"
#include "MetroidPrime/Components/ITouchableGOC.hpp"
#include "types.h"

// The lists of components that every area has; see CGameArea::BuildSmallLists.

template <>
struct TSmallListCast< ITouchableGOC > : TSmallListInterfaceCast< ITouchableGOC, 0x3f069be4 > {};
template <>
struct TSmallListCast< IProjectileGOC > : TSmallListInterfaceCast< IProjectileGOC, 0x49ad3e69 > {};

class TTouchableList
: public CGameObjectSmallList< TSmallListAccessor< ITouchableGOC, &ITouchableGOC::mLinkTouchableObject > > {
public:
  explicit TTouchableList(NGameObjectList::EQualification qualification);
  bool IsQualified(const CStateManagerObject& objects, const CGameObjectComponent& component) const override;
};
class TLiquidVolumeList
: public CGameObjectSmallList< TSmallListAccessor< CLiquidVolumeGOC, &CLiquidVolumeGOC::mLinkLiquidVolume > > {
public:
  TLiquidVolumeList();
};
class TWaterRenderVolumeList
: public CGameObjectSmallList< TSmallListAccessor< CWaterRenderVolumeGOC, &CWaterRenderVolumeGOC::mLinkWaterRenderVolume > > {
public:
  TWaterRenderVolumeList();
};
class TRoomControllerList
: public CGameObjectSmallList< TSmallListAccessor< CRoomControllerGOC, &CRoomControllerGOC::mLinkRoomController > > {
public:
  TRoomControllerList();
};
class TRoomPreloaderList
: public CGameObjectSmallList< TSmallListAccessor< CRoomPreloaderGOC, &CRoomPreloaderGOC::mLinkRoomPreloader > > {
public:
  TRoomPreloaderList();
};
class TOrbitTargetList
: public CGameObjectSmallList< TSmallListAccessor< COrbitTargetGOC, &COrbitTargetGOC::mLinkTargetable > > {
public:
  TOrbitTargetList();
  bool IsQualified(const CStateManagerObject& objects, const CGameObjectComponent& component) const override;
};
class TCreatureBaseList
: public CGameObjectSmallList< TSmallListAccessor< CCreatureBaseGOC, &CCreatureBaseGOC::mLinkCreature > > {
public:
  TCreatureBaseList();
};
class TAiTargetList
: public CGameObjectSmallList< TSmallListAccessor< CAiTargetGOC, &CAiTargetGOC::mLinkAiTarget > > {
public:
  TAiTargetList();
};
class TWanderPointList
: public CGameObjectSmallList< TSmallListAccessor< CWanderPointGOC, &CWanderPointGOC::mLinkWanderPoint > > {
public:
  TWanderPointList();
};
class TFlowPathList
: public CGameObjectSmallList< TSmallListAccessor< CFlowPathGOC, &CFlowPathGOC::mLinkFlowPath > > {
public:
  TFlowPathList();
};
class TModConList
: public CGameObjectSmallList< TSmallListAccessor< CModConGOC, &CModConGOC::mLinkModCon > > {
public:
  TModConList();
};
class TProjectileList
: public CGameObjectSmallList< TSmallListAccessor< IProjectileGOC, &IProjectileGOC::mLinkProjectile > > {
public:
  TProjectileList();
};
class TPlayerEventListenerList
: public CGameObjectSmallList< TSmallListAccessor< CPlayerEventListenerGOC, &CPlayerEventListenerGOC::mLinkPlayerEventListener > > {
public:
  TPlayerEventListenerList();
};
class TCreatureContextInteractionList
: public CGameObjectSmallList<
      TSmallListAccessor< CCreatureContextInteractionGOC, &CCreatureContextInteractionGOC::mLinkCreatureContextInteraction > > {
public:
  TCreatureContextInteractionList();
};
class TCoverPointList
: public CGameObjectSmallList< TSmallListAccessor< CCoverPointGOC, &CCoverPointGOC::mLinkCoverPoint > > {
public:
  TCoverPointList();
};
class TFleePointList
: public CGameObjectSmallList< TSmallListAccessor< CFleePointGOC, &CFleePointGOC::mLinkFleePoint > > {
public:
  TFleePointList();
};
class TSniperPointList
: public CGameObjectSmallList< TSmallListAccessor< CSniperPointGOC, &CSniperPointGOC::mLinkSniperPoint > > {
public:
  TSniperPointList();
};
class TAttackManagerList
: public CGameObjectSmallList< TSmallListAccessor< CAttackManagerGOC, &CAttackManagerGOC::mLinkAttackManager > > {
public:
  TAttackManagerList();
};
class TPointOfInterestList
: public CGameObjectSmallList< TSmallListAccessor< CPointOfInterestGOC, &CPointOfInterestGOC::mLinkPointOfInterest > > {
public:
  TPointOfInterestList();
};
class TDockDoorList
: public CGameObjectSmallList< TSmallListAccessor< CDockDoorGOC, &CDockDoorGOC::mLinkDockDoor > > {
public:
  TDockDoorList();
};
class TCollisionProbeList
: public CGameObjectSmallList< TSmallListAccessor< CCollisionProbeGOC, &CCollisionProbeGOC::mLinkCollisionProbe > > {
public:
  TCollisionProbeList();
};
