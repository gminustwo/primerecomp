#pragma once

#include "MetroidPrime/PathFinding/CPathFindSearchMP1.hpp"
#include "rstl/rc_ptr.hpp"
#include "types.h"

class CPathFindSearch;

// The path finding of the GameCube game's enemies: its own, or Remastered's where the room has the
// data for that. Whichever finds the way, it ends up in the GameCube game's waypoints.
class CPathFindSearchAdapterMP1 : public CPathFindSearchMP1 {
public:
  // The values' names are guesses.
  enum ESearchImplementation { kSI_Modern, kSI_MP1 };

  CPathFindSearchAdapterMP1(CPFAreaMP1* area, uint flags, int index, float radius, float height);
  ~CPathFindSearchAdapterMP1();

  void UsePathFindSearchImplementation(ESearchImplementation implementation);
  EResult Search(const CVector3f& source, const CVector3f& destination);
  EResult FindClosestReachablePoint(const CVector3f& source, CVector3f& destination) const;
  EResult PathExists(const CVector3f& source, const CVector3f& destination) const;
  EResult OnPath(const CVector3f& pos) const;
  const rstl::reserved_vector< CVector3f, 16 >& GetPath() const;
  void SetRadius(float radius);
  void SetHeight(float height);
  void SetMaxSearchRadiusOutsideRegion(float radius);
  void SetFlags(uint flags);
  static uint TranslateMP1CreatureFlags(uint flags); // as they are
  float GetRadius() const;
  float GetHeight() const;
  void SetAllowOffMeshPathEndpointsForFliers(bool allow);

  inline uint GetFlags() const { return mFlags; }
  inline uint GetIndexMask() const { return mIndexMask; }
  inline CPathFindSearch* ModernSearch() const { return mSearch.get(); }
  inline void SetModernSearch(const rstl::rc_ptr< CPathFindSearch >& search) { mSearch = search; }

private:
  rstl::rc_ptr< CPathFindSearch > mSearch;
  ESearchImplementation mImplementation;

  friend struct SPathFindSearchAdapterMP1Layout;
};
CHECK_SIZEOF(CPathFindSearchAdapterMP1, 0x108);

struct SPathFindSearchAdapterMP1Layout {
  CHECK_OFFSETOF(CPathFindSearchAdapterMP1, mSearch, 0xf0);
  CHECK_OFFSETOF(CPathFindSearchAdapterMP1, mImplementation, 0x100);
};
