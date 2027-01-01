#include "MetroidPrime/CGameAreaDockManager.hpp"

#include "MetroidPrime/CGameAreaResource.hpp"
#include "rstl/reserve_by_doubling.hpp"

CGameAreaDockPairing::CGameAreaDockPairing(const CGuid& dockA, const CGuid& roomA, const CGuid& dockB,
                                           const CGuid& roomB, NGameArea::ERoomType typeA, NGameArea::ERoomType typeB)
: mDocks{{dockA, roomA}, {dockB, roomB}}, mRoomTypes{typeA, typeB} {}

CGameAreaDockPairing::~CGameAreaDockPairing() {}

CGameAreaDockManager::CGameAreaDockManager() {}

CGameAreaDockManager::~CGameAreaDockManager() {}

const CGuid* CGameAreaDockManager::GetPairedDock(const CGuid& dock) const {
  const TLockedToken< CGameAreaResource > resource(*mResource);
  for (const CGameAreaDockPairing& pairing : resource->mDocks) {
    if (pairing.mDocks[0].mDock == dock) {
      return &pairing.mDocks[1].mDock;
    }
    if (pairing.mDocks[1].mDock == dock) {
      return &pairing.mDocks[0].mDock;
    }
  }
  return nullptr;
}

const CGuid* CGameAreaDockManager::GetDockToRoom(const CGuid& from, const CGuid& to) const {
  const TLockedToken< CGameAreaResource > resource(*mResource);
  for (const CGameAreaDockPairing& pairing : resource->mDocks) {
    if (pairing.mDocks[0].mRoomController == from && pairing.mDocks[1].mRoomController == to) {
      return &pairing.mDocks[0].mDock;
    }
    if (pairing.mDocks[1].mRoomController == from && pairing.mDocks[0].mRoomController == to) {
      return &pairing.mDocks[1].mDock;
    }
  }
  return nullptr;
}

void CGameAreaDockManager::GetNeighboringRoomControllers(const CGuid& room, TRooms& out) const {
  const TLockedToken< CGameAreaResource > resource(*mResource);
  for (const CGameAreaDockPairing& pairing : resource->mDocks) {
    if (pairing.mDocks[0].mRoomController == room) {
      rstl::reserve_by_doubling(out, ulong(long(out.size())) + 1, 1);
      out.push_back(TRooms::value_type(pairing.mDocks[1].mRoomController, pairing.mRoomTypes[1]));
    } else if (pairing.mDocks[1].mRoomController == room) {
      rstl::reserve_by_doubling(out, ulong(long(out.size())) + 1, 1);
      out.push_back(TRooms::value_type(pairing.mDocks[0].mRoomController, pairing.mRoomTypes[0]));
    }
  }
}
