#pragma once

#include "MetroidPrime/CGameObjectSmallList.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "types.h"

// The GameCube game's object lists: every area has them, too, with the components that carry the entities; see
// CAreaGameLogicMP1::BuildAdditionalObjectSmallLists.

template <>
struct TSmallListCast< IMP1EntityBaseGOC > : TSmallListInterfaceCast< IMP1EntityBaseGOC, 0x9461a096 > {};

template < typename Accessor >
class TMP1ObjectList : public CGameObjectSmallList< Accessor > {
public:
  TMP1ObjectList() : CGameObjectSmallList< Accessor >(NGameObjectList::kQ_Fixed) {}
  bool ShouldAddToBack(const IMP1EntityBaseGOC& object) const override { return false; }
};

class TEntityMP1List
: public TMP1ObjectList< TSmallListAccessor< IMP1EntityBaseGOC, &IMP1EntityBaseGOC::mLinkEntityMP1 > > {
public:
  TEntityMP1List();
  bool IsQualified(const CStateManagerObject& objects, const CGameObjectComponent& component) const override;
};
class TActorMP1List
: public TMP1ObjectList< TSmallListAccessor< IMP1EntityBaseGOC, &IMP1EntityBaseGOC::mLinkActorMP1 > > {
public:
  TActorMP1List();
  bool IsQualified(const CStateManagerObject& objects, const CGameObjectComponent& component) const override;
};
class TPhysicsActorMP1List
: public TMP1ObjectList< TSmallListAccessor< IMP1EntityBaseGOC, &IMP1EntityBaseGOC::mLinkPhysicsActorMP1 > > {
public:
  TPhysicsActorMP1List();
  bool IsQualified(const CStateManagerObject& objects, const CGameObjectComponent& component) const override;
};
class TGameCameraMP1List
: public TMP1ObjectList< TSmallListAccessor< IMP1EntityBaseGOC, &IMP1EntityBaseGOC::mLinkGameCameraMP1 > > {
public:
  TGameCameraMP1List();
  bool IsQualified(const CStateManagerObject& objects, const CGameObjectComponent& component) const override;
};
class TListeningAiMP1List
: public TMP1ObjectList< TSmallListAccessor< IMP1EntityBaseGOC, &IMP1EntityBaseGOC::mLinkListeningAiMP1 > > {
public:
  TListeningAiMP1List();
  bool IsQualified(const CStateManagerObject& objects, const CGameObjectComponent& component) const override;
};
class TAiWaypointMP1List
: public TMP1ObjectList< TSmallListAccessor< IMP1EntityBaseGOC, &IMP1EntityBaseGOC::mLinkAiWaypointMP1 > > {
public:
  TAiWaypointMP1List();
  bool IsQualified(const CStateManagerObject& objects, const CGameObjectComponent& component) const override;
};
class TPlatformAndDoorMP1List
: public TMP1ObjectList< TSmallListAccessor< IMP1EntityBaseGOC, &IMP1EntityBaseGOC::mLinkPlatformAndDoorMP1 > > {
public:
  TPlatformAndDoorMP1List();
  bool IsQualified(const CStateManagerObject& objects, const CGameObjectComponent& component) const override;
};
class TDockMP1List
: public TMP1ObjectList< TSmallListAccessor< IMP1EntityBaseGOC, &IMP1EntityBaseGOC::mLinkDockMP1 > > {
public:
  TDockMP1List();
  bool IsQualified(const CStateManagerObject& objects, const CGameObjectComponent& component) const override;
};
class TGrapplePointMP1List
: public TMP1ObjectList< TSmallListAccessor< IMP1EntityBaseGOC, &IMP1EntityBaseGOC::mLinkGrapplePointMP1 > > {
public:
  TGrapplePointMP1List();
  bool IsQualified(const CStateManagerObject& objects, const CGameObjectComponent& component) const override;
};
class TRoomAcousticsMP1List
: public TMP1ObjectList< TSmallListAccessor< IMP1EntityBaseGOC, &IMP1EntityBaseGOC::mLinkRoomAcousticsMP1 > > {
public:
  TRoomAcousticsMP1List();
  bool IsQualified(const CStateManagerObject& objects, const CGameObjectComponent& component) const override;
};
class TTriggerMP1List
: public TMP1ObjectList< TSmallListAccessor< IMP1EntityBaseGOC, &IMP1EntityBaseGOC::mLinkTriggerMP1 > > {
public:
  TTriggerMP1List();
  bool IsQualified(const CStateManagerObject& objects, const CGameObjectComponent& component) const override;
};
