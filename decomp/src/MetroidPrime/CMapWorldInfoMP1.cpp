#include "MetroidPrime/CMapWorldInfoMP1.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

struct SMapWorldInfoMP1Check {
  CHECK_OFFSETOF(CMapWorldInfoMP1, mVisitedDoors, 0x50);
  CHECK_OFFSETOF(CMapWorldInfoMP1, mMapStationUsed, 0x78);
};

CMapWorldInfoMP1::CMapWorldInfoMP1()
: mVisitedAreas(), mMappedAreas(), mVisitedDoors(), mMapStationUsed(false) {}

CMapWorldInfoMP1::CMapWorldInfoMP1(CInputStream& in)
: mVisitedAreas(in, rstl::rmemory_allocator())
, mMappedAreas(in, rstl::rmemory_allocator())
, mVisitedDoors()
, mMapStationUsed(in.ReadBool()) {}

void CMapWorldInfoMP1::PutTo(COutputStream& out) {
  mVisitedAreas.PutTo(out);
  mMappedAreas.PutTo(out);
  out.WriteBool(mMapStationUsed);
}

void CMapWorldInfoMP1::SetDoorVisited(CGuid door, bool visited) {
  if (bool* flag = mVisitedDoors.find_sorted(door)) {
    *flag = visited;
  } else {
    mVisitedDoors.insert_sorted(door, visited);
  }
}

bool CMapWorldInfoMP1::IsDoorVisited(CGuid door) const {
  if (const bool* flag = mVisitedDoors.find_sorted(door)) {
    return *flag;
  }
  mVisitedDoors.insert_sorted(door, false);
  return false;
}

void CMapWorldInfoMP1::SetAreaVisited(CObjectId area, bool visited) {
  if (bool* flag = mVisitedAreas.find_sorted(area)) {
    *flag = visited;
  } else {
    mVisitedAreas.insert_sorted(area, visited);
  }
}

void CMapWorldInfoMP1::SetAreaMapped(CObjectId area, bool mapped) {
  if (bool* flag = mMappedAreas.find_sorted(area)) {
    *flag = mapped;
  } else {
    mMappedAreas.insert_sorted(area, mapped);
  }
}

bool CMapWorldInfoMP1::IsWorldOrAreaMapped(CObjectId area) const {
  return mMapStationUsed || IsAreaRhsVisible(area);
}

bool CMapWorldInfoMP1::IsAreaRhsVisible(CObjectId area) const {
  if (const bool* flag = mMappedAreas.find_sorted(area)) {
    return *flag;
  }
  mMappedAreas.insert_sorted(area, false);
  return false;
}

bool CMapWorldInfoMP1::IsAreaVisited(CObjectId area) const {
  if (const bool* flag = mVisitedAreas.find_sorted(area)) {
    return *flag;
  }
  mVisitedAreas.insert_sorted(area, false);
  return false;
}

bool CMapWorldInfoMP1::IsAreaVisitedOrRhsVisible(CObjectId area) const {
  return IsAreaVisited(area) || IsAreaRhsVisible(area);
}

bool CMapWorldInfoMP1::IsWorldVisitedOrMapped() const {
  for (bool visited : mVisitedAreas.values()) {
    if (visited) {
      return true;
    }
  }
  for (bool mapped : mMappedAreas.values()) {
    if (mapped) {
      return true;
    }
  }
  return mMapStationUsed;
}

// Spelled out so that the checker knows their parameters.
typedef rstl::vector< CGuid > TIds;
typedef rstl::vector< bool > TFlagValues;
template TIds::iterator TIds::emplace(TIds::iterator, CGuid&&);
template void TIds::insert_into(TIds::iterator, ulong, rstl::const_counting_iterator< CGuid >);
template TFlagValues::iterator TFlagValues::emplace(TFlagValues::iterator, bool&&);
template void TFlagValues::insert_into(TFlagValues::iterator, ulong,
                                       rstl::const_counting_iterator< bool >);
