#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "rstl/key_value_vector.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

// What the player has seen of a world.
class CMapWorldInfoMP1 {
public:
  CMapWorldInfoMP1();
  CMapWorldInfoMP1(CInputStream& in);
  void PutTo(COutputStream& out);

  void SetDoorVisited(CGuid door, bool visited);
  bool IsDoorVisited(CGuid door) const;
  void SetAreaVisited(CObjectId area, bool visited);
  void SetAreaMapped(CObjectId area, bool mapped);
  bool IsWorldOrAreaMapped(CObjectId area) const;
  bool IsAreaRhsVisible(CObjectId area) const;
  bool IsAreaVisited(CObjectId area) const;
  bool IsAreaVisitedOrRhsVisible(CObjectId area) const;
  bool IsWorldVisitedOrMapped() const;

  inline bool GetMapStationUsed() const { return mMapStationUsed; }
  inline void SetMapStationUsed(bool used) { mMapStationUsed = used; }

private:
  friend struct SMapWorldInfoMP1Check;
  // Whoever is asked for gets an entry.
  typedef rstl::key_value_vector< CGuid, bool > TFlags;

  mutable TFlags mVisitedAreas;
  mutable TFlags mMappedAreas;
  mutable TFlags mVisitedDoors; // not in saves
  bool mMapStationUsed;
};
CHECK_SIZEOF(CMapWorldInfoMP1, 0x80);
