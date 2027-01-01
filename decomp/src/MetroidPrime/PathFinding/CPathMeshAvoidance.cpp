#include "MetroidPrime/PathFinding/CPathMeshAvoidance.hpp"

#include "MetroidPrime/Components/CPathFindGOC.hpp"
#include "MetroidPrime/PathFinding/CPFArea.hpp"
#include "MetroidPrime/PathFinding/CPFAreaManager.hpp"
#include "MetroidPrime/PathFinding/CPFRegion.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPathFind.hpp"

// The names are guesses.
static const uint skJumpFlag = 2;
static const uint skObstructionFlag = 4;
static const uint skJumpRegion = 8; // among a region's flags

CPathMeshAvoidance::CPathMeshAvoidance() {}

CPathMeshAvoidance::~CPathMeshAvoidance() {}

inline void CPathMeshAvoidance::Insert(int area, CPFRegion& region, uint flags) {
  const SToken token = {area, region.GetIndex(), flags};
  mTokens.push_back(token);
  region.Data()->AddAvoidanceFlags(flags);
}

void CPathMeshAvoidance::RemovePathMeshAvoidanceToken(CPathFindGOC& pathFind) {
  CPFAreaManager& areas = pathFind.GetSearch()->Areas();
  for (int i = 0; i < mTokens.size(); ++i) {
    if (CPFArea* const area = areas.AreaById(mTokens[i].mArea)) {
      if (CPFRegion* const region = area->GetRegion(mTokens[i].mRegion)) {
        region->Data()->RemoveAvoidanceFlags(mTokens[i].mFlags);
        area->ReleaseRegionReservation(region->GetIndex(), pathFind.GetEntityUniqueId().GetRaw());
      }
    }
  }
  mTokens.clear();
}

void CPathMeshAvoidance::InsertPathMeshAvoidanceToken(CPathFindGOC& pathFind) {
  CPathFindSearch& search = *pathFind.GetSearch();
  CPFAreaManager& areas = search.Areas();
  const CPathFindSearch::TPoints& points = search.GetWayPoints();

  if (pathFind.GetPathMeshAvoidanceFlags() != 0) {
    // The goal's region stays free: it is the last one that a point has.
    int i = points.size() - 1;
    const CPFRegion* goal = nullptr;
    for (; goal == nullptr && i >= 0; --i) {
      goal = points[i].GetRegion();
    }
    if (goal != nullptr) {
      for (; i >= 0; --i) {
        const CPFRegion* const region = points[i].GetRegion();
        if (region != nullptr && region != goal && region->Data()->GetAvoidanceFlags() == 0) {
          Insert(points[i].GetArea(), const_cast< CPFRegion& >(*region), pathFind.GetPathMeshAvoidanceFlags());
          break;
        }
      }
    }
  }

  const SLdrPathFindNavigationParameters& parameters = pathFind.GetNavigationParameters();
  if (parameters.x3a_ && search.HasJumps()) {
    const float maxDistanceSquared = parameters.x24_ * parameters.x24_;
    bool inserted = false;
    for (int i = 0; i < points.size(); ++i) {
      const CPFRegion* const region = points[i].GetRegion();
      if (region == nullptr) {
        continue;
      }
      if ((region->GetFlags() & skJumpRegion) == 0) {
        if (inserted) {
          break;
        }
        continue;
      }
      if (region->Data()->GetAvoidanceFlags() != 0) {
        continue;
      }
      const CVector3f point = points[i].GetPointWR();
      const float distanceSquared = (point - pathFind.GetTranslation()).MagSquared();
      if (!inserted && !(distanceSquared <= maxDistanceSquared)) {
        continue;
      }
      if (CPFArea* const area = areas.AreaById(points[i].GetArea())) {
        Insert(area->GetIndex(), const_cast< CPFRegion& >(*region), skJumpFlag);
        area->RequestRegionReservation(region->GetIndex(), pathFind.GetEntityUniqueId().GetRaw(), distanceSquared);
        if (mTokens.size() == mTokens.capacity()) {
          break;
        }
        inserted = true;
      }
    }
  }

  if (parameters.x3b_ && search.HasObstructions()) {
    const float maxDistanceSquared = parameters.x28_ * parameters.x28_;
    for (int i = 0; i < points.size(); ++i) {
      const CPFRegion* const region = points[i].GetRegion();
      if (region == nullptr || region->Data()->GetAvoidanceFlags() != 0) {
        continue;
      }
      const CVector3f point = points[i].GetPointWR();
      const float distanceSquared = (point - pathFind.GetTranslation()).MagSquared();
      if (!(distanceSquared <= maxDistanceSquared)) {
        break;
      }
      if (!region->HasAnyObstruction() ||
          region->HasAnyObstruction(search.GetObstructions(), search.GetObstructionEntities())) {
        continue;
      }
      if (CPFArea* const area = areas.AreaById(points[i].GetArea())) {
        Insert(area->GetIndex(), const_cast< CPFRegion& >(*region), skObstructionFlag); // no look at how many there are
        area->RequestRegionReservation(region->GetIndex(), pathFind.GetEntityUniqueId().GetRaw(), distanceSquared);
      }
    }
  }
}
