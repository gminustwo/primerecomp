#include "MetroidPrime/PathFinding/CPathFindPathAvoidance.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Components/CPathFindGOC.hpp"
#include "MetroidPrime/PathFinding/CPFArea.hpp"
#include "MetroidPrime/PathFinding/CPFAreaManager.hpp"
#include "MetroidPrime/PathFinding/CPFRegion.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"

static const uint skPathMark = 0x80;

static inline CPFRegion* FindRegion(const CPathFindSearch& search, CPFArea& area, const CVector3f& position,
                                    float height) {
  return area.FindClosestRegionWR(position, search.GetRegionFlags(), search.GetCreatureMask(), search.IsInAir(),
                                  height, search.GetObstructions(), search.GetObstructionEntities(),
                                  CPFArea::ENearGroundCheckFilter(0), CPFArea::EDynamicRegionBehavior(0));
}

CPathFindPathAvoidance::CPathFindPathAvoidance(float height)
: mHeight(height), mTimer(0.f), mInterval(0.1f), mMarkOwnSpot(true) {}

CPathFindPathAvoidance::~CPathFindPathAvoidance() {}

inline CPFRegion* CPathFindPathAvoidance::RegionOf(CPFAreaManager& areas, const SMark& mark) const {
  CPFArea* const area = areas.AreaById(mark.mArea);
  return area != nullptr && mark.mRegion >= 0 && mark.mRegion < area->GetNumRegions() ? area->GetRegion(mark.mRegion)
                                                                                      : nullptr;
}

inline void CPathFindPathAvoidance::Mark(int area, CPFRegion& region) {
  region.Data()->AddAvoidanceFlags(skPathMark);
  const SMark mark = {area, region.GetIndex()};
  mMarks.push_back(mark);
}

void CPathFindPathAvoidance::MarkMyPath(CPathFindGOC& pathFind) {
  CPathFindSearch& search = *pathFind.GetSearch();
  CPFAreaManager& areas = search.Areas();
  for (int i = 0; i < mMarks.size(); ++i) {
    if (CPFRegion* const region = RegionOf(areas, mMarks[i])) {
      region->Data()->RemoveAvoidanceFlags(skPathMark);
    }
  }
  mMarks.clear();

  const CPathFindSearch::TPoints& points = search.GetWayPoints();
  if (points.size() != 0) {
    for (int i = search.GetCurrentWayPoint(); i < points.size() - 1; ++i) {
      if (CPFRegion* const region = points[i].Region()) {
        if (mMarks.size() >= mMarks.capacity()) {
          break;
        }
        Mark(points[i].GetArea(), *region);
      }
    }
  }
  mTimer = mInterval;
}

void CPathFindPathAvoidance::ClearMyMarks(CPathFindGOC& pathFind, int area) {
  CPFAreaManager& areas = pathFind.GetSearch()->Areas();
  for (int i = 0; i < mMarks.size(); ++i) {
    if (area == -1 || mMarks[i].mArea == area) {
      if (CPFRegion* const region = RegionOf(areas, mMarks[i])) {
        region->Data()->RemoveAvoidanceFlags(skPathMark);
      }
    }
  }
  mMarks.clear(); // all of them, even those in other areas
}

void CPathFindPathAvoidance::MarkMySpot(CPathFindGOC& pathFind) { MarkThisSpot(pathFind, pathFind.GetTranslation()); }

void CPathFindPathAvoidance::MarkThisSpot(CPathFindGOC& pathFind, const CVector3f& position) {
  if (mMarks.size() >= mMarks.capacity()) {
    return;
  }
  const CPathFindSearch& search = *pathFind.GetSearch();
  if (CPFArea* const area = search.Area()) {
    CPFRegion* const region = FindRegion(search, *area, position, mHeight);
    if (region != nullptr && (region->Data()->GetAvoidanceFlags() & skPathMark) == 0) {
      Mark(area->GetIndex(), *region);
    }
  }
}

void CPathFindPathAvoidance::ClearMySpot(CPathFindGOC& pathFind) { ClearThisSpot(pathFind, pathFind.GetTranslation()); }

void CPathFindPathAvoidance::ClearThisSpot(CPathFindGOC& pathFind, const CVector3f& position) {
  if (mMarks.empty()) {
    return;
  }
  const CPathFindSearch& search = *pathFind.GetSearch();
  if (CPFArea* const area = search.Area()) {
    if (CPFRegion* const region = FindRegion(search, *area, position, mHeight)) {
      region->Data()->RemoveAvoidanceFlags(skPathMark);
      for (int i = 0; i < mMarks.size(); ++i) {
        if (mMarks[i].mArea == area->GetIndex() && mMarks[i].mRegion == region->GetIndex()) {
          mMarks[i].mRegion = -1;
          break;
        }
      }
    }
  }
}

void CPathFindPathAvoidance::UpdateMyPath(CPathFindGOC& pathFind) {
  CPFAreaManager& areas = pathFind.GetSearch()->Areas();
  for (int i = 0; i < mMarks.size(); ++i) {
    if (mMarks[i].mRegion != -1) {
      if (CPFArea* const area = areas.AreaById(mMarks[i].mArea)) {
        if (CPFRegion* const region = area->GetRegion(mMarks[i].mRegion)) {
          region->Data()->AddAvoidanceFlags(skPathMark);
        }
      }
    }
  }
}

bool CPathFindPathAvoidance::IsThisSpotMarked(const CPathFindGOC& pathFind, const CVector3f& position) const {
  const CPathFindSearch& search = *pathFind.GetSearch();
  if (CPFArea* const area = search.Area()) {
    if (const CPFRegion* const region = FindRegion(search, *area, position, mHeight)) {
      return (region->Data()->GetAvoidanceFlags() & skPathMark) != 0;
    }
  }
  return false;
}

void CPathFindPathAvoidance::MarkThisArea(CPathFindGOC& pathFind, const CAABox& box) {
  if (mMarks.size() >= mMarks.capacity()) {
    return;
  }
  const CPathFindSearch& search = *pathFind.GetSearch();
  if (CPFArea* const area = search.Area()) {
    CPFArea::TRegions regions;
    area->FindRegionsWR(regions, box, search.GetRegionFlags(), search.GetCreatureMask(), search.IsInAir(),
                        search.GetObstructions(), search.GetObstructionEntities(), CPFArea::ENearGroundCheckFilter(0),
                        CPFArea::EDynamicRegionBehavior(0));
    for (CPFArea::TRegions::iterator it = regions.begin(); it != regions.end(); ++it) {
      if (mMarks.size() >= mMarks.capacity()) {
        break;
      }
      CPFRegion& region = **it;
      if ((region.Data()->GetAvoidanceFlags() & skPathMark) == 0) {
        Mark(area->GetIndex(), region);
      }
    }
  }
}

void CPathFindPathAvoidance::Think(CPathFindGOC& pathFind, float dt) {
  if (!mMarkOwnSpot) {
    return;
  }
  mTimer -= dt;
  if (mTimer <= 0.f) {
    mTimer = mInterval;
    if (pathFind.IsPathFinding()) {
      UpdateMyPath(pathFind);
    } else {
      if (mMarks.size() > 1) {
        ClearMyMarks(pathFind, -1);
      }
      MarkMySpot(pathFind);
    }
  }
}
