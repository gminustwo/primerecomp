#pragma once

#include "rstl/reserved_vector.hpp"
#include "types.h"

class CAABox;
class CPFAreaManager;
class CPFRegion;
class CPathFindGOC;
class CVector3f;

// Marks the regions a creature stands in and goes through, so that others go somewhere else.
class CPathFindPathAvoidance {
public:
  explicit CPathFindPathAvoidance(float height);
  ~CPathFindPathAvoidance();

  void MarkMyPath(CPathFindGOC& pathFind);
  void ClearMyMarks(CPathFindGOC& pathFind, int area); // -1 for all areas
  void MarkMySpot(CPathFindGOC& pathFind);
  void MarkThisSpot(CPathFindGOC& pathFind, const CVector3f& position);
  void ClearMySpot(CPathFindGOC& pathFind);
  void ClearThisSpot(CPathFindGOC& pathFind, const CVector3f& position);
  void UpdateMyPath(CPathFindGOC& pathFind);
  bool IsThisSpotMarked(const CPathFindGOC& pathFind, const CVector3f& position) const;
  void MarkThisArea(CPathFindGOC& pathFind, const CAABox& box);
  void Think(CPathFindGOC& pathFind, float dt);

private:
  struct SMark { // the name is a guess
    int mArea;
    int mRegion; // -1 when it was taken away
  };

  // The game inlines these; the names are guesses.
  inline CPFRegion* RegionOf(CPFAreaManager& areas, const SMark& mark) const;
  inline void Mark(int area, CPFRegion& region);

  rstl::reserved_vector< SMark, 20 > mMarks;
  float mHeight; // how far from a region a position may be
  float mTimer;
  float mInterval;
  bool mMarkOwnSpot;
};
CHECK_SIZEOF(CPathFindPathAvoidance, 0xb4);
