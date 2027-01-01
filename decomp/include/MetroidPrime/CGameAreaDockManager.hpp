#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/CToken.hpp"
#include "MetroidPrime/SGameAreaHeader.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/pair.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGameAreaResource;

// Two docks that belong together, and the rooms they are in. The names of the fields are guesses.
class CGameAreaDockPairing {
public:
  struct SDock {
    CGuid mDock;
    CGuid mRoomController;
  };

  CGameAreaDockPairing(const CGuid& dockA, const CGuid& roomA, const CGuid& dockB, const CGuid& roomB,
                       NGameArea::ERoomType typeA, NGameArea::ERoomType typeB);
  ~CGameAreaDockPairing();

  SDock mDocks[2];
  NGameArea::ERoomType mRoomTypes[2];
};
CHECK_SIZEOF(CGameAreaDockPairing, 0x48);

class CGameAreaDockManager {
public:
  typedef rstl::vector< rstl::pair< CGuid, NGameArea::ERoomType > > TRooms;

  CGameAreaDockManager();
  ~CGameAreaDockManager();

  const CGuid* GetPairedDock(const CGuid& dock) const; // null when there is none
  const CGuid* GetDockToRoom(const CGuid& from, const CGuid& to) const;
  void GetNeighboringRoomControllers(const CGuid& room, TRooms& out) const;

  // The names of these are guesses.
  inline void SetResource(const TToken< CGameAreaResource >& resource) { mResource.assign(resource); }
  inline void Clear() { mResource.clear(); }

private:
  rstl::optional_object< TToken< CGameAreaResource > > mResource;
};
CHECK_SIZEOF(CGameAreaDockManager, 0x14);
