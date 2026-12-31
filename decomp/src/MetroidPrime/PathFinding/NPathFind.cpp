#include "MetroidPrime/PathFinding/NPathFind.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CPathFindGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/PathFinding/CPFArea.hpp"
#include "MetroidPrime/PathFinding/CPathFindPointSearch.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPathFindCreatureFilterFlags.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPathFindObstructionFlags.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPathFindRegionFlags.hpp"

static const uint skPathFindComponent = 0xd0368513; // a CPathFindGOC's kind

static inline void SetSearchArea(const CPFArea& area, CPathFindSearch& search, CPathFindPointSearch* pointSearch) {
  const int index = area.GetIndex();
  search.SetArea(index);
  if (pointSearch != nullptr) {
    pointSearch->SetArea(index);
  }
}

uint NPathFind::build_region_flags(const SLdrPathFindRegionFlags& data) {
  uint flags = data.x0_ ? 1 : 0;
  if (data.x1_) {
    flags |= 2;
  }
  if (data.x2_) {
    flags |= 4;
  }
  if (data.x3_) {
    flags |= 8;
  }
  if (data.x5_) {
    flags |= 0x10;
  }
  if (data.x6_) {
    flags |= 0x20;
  }
  if (data.x7_) {
    flags |= 0x40;
  }
  if (data.x8_) {
    flags |= 0x80;
  }
  if (data.x4_) {
    flags |= 0x100;
  }
  return flags;
}

uint NPathFind::build_creature_filter_flags(const SLdrPathFindCreatureFilterFlags& data) {
  uint flags = data.x0_ ? 1 : 0;
  if (data.x1_) {
    flags |= 2;
  }
  if (data.x2_) {
    flags |= 4;
  }
  if (data.x3_) {
    flags |= 8;
  }
  if (data.x4_) {
    flags |= 0x10;
  }
  if (data.x5_) {
    flags |= 0x20;
  }
  if (data.x6_) {
    flags |= 0x40;
  }
  if (data.x7_) {
    flags |= 0x80;
  }
  return flags;
}

TPathFindObstructions NPathFind::build_obstruction_flags(const SLdrPathFindObstructionFlags& data) {
  TPathFindObstructions flags;
  flags.Set(EPathFindObstructions(1), data.x0_);
  flags.Set(EPathFindObstructions(2), data.x1_);
  flags.Set(EPathFindObstructions(3), data.x2_);
  flags.Set(EPathFindObstructions(4), data.x3_);
  flags.Set(EPathFindObstructions(5), data.x4_);
  return flags;
}

bool NPathFind::SetPathFindSearchAreaFromCurrentGameArea(CStateManager& mgr, CPathFindSearch& search,
                                                         CPathFindPointSearch* pointSearch) {
  const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->CurrentArea();
  return area && SetPathFindSearchAreaFromGameArea(*area, search, pointSearch);
}

bool NPathFind::SetPathFindSearchAreaFromGameArea(CGameArea& gameArea, CPathFindSearch& search,
                                                  CPathFindPointSearch* pointSearch) {
  const CPFArea* const area = CPFAreaFromGameArea(gameArea);
  if (area == nullptr) {
    return false;
  }
  SetSearchArea(*area, search, pointSearch);
  return true;
}

CPFArea* NPathFind::CPFAreaFromGameArea(CGameArea& gameArea) {
  const rstl::optional_object< TLockedToken< CPFArea > > area = gameArea.GetPathFindArea();
  return area.valid() ? TToken< CPFArea >(*area).GetT() : nullptr;
}

bool NPathFind::SetPathFindSearchAreaFromPointWR(CStateManager& mgr, const CVector3f& point, CPathFindSearch& search,
                                                 CPathFindPointSearch* pointSearch) {
  if (const CPFArea* const area = search.CPFAreaFromPointWR(point, CPathFindSearch::kAS_Closest)) {
    SetSearchArea(*area, search, pointSearch);
    return true;
  }
  return SetPathFindSearchAreaFromCurrentGameArea(mgr, search, pointSearch);
}

bool NPathFind::SetPathFindSearchAreaFromEntity(CStateManager& mgr, CEntityGOC& entity, CPathFindSearch& search,
                                                CPathFindPointSearch* pointSearch) {
  CStateManagerObject& objects = mgr.ObjectManager();
  const TUniqueId id = entity.GetFirstComponentByInterfaceType(objects, EComponentInterfaceType(skPathFindComponent));
  if (const CPathFindGOC* const pathFind = static_cast< const CPathFindGOC* >(objects.ComponentById(id))) {
    if (const CPFArea* const area = pathFind->GetSearch()->Area()) {
      search.SetArea(area->GetIndex()); // the search along points isn't told
      return true;
    }
  }
  if (!entity.IsPlayer() && SetPathFindSearchAreaFromGameArea(*entity.GetArea(), search, pointSearch)) {
    return true;
  }
  return SetPathFindSearchAreaFromPointWR(mgr, entity.Placement().mTranslation, search, pointSearch);
}

rstl::ncrc_ptr< CGameArea > NPathFind::GameAreaFromPointWR(const CStateManager& mgr, const CVector3f& point,
                                                           const CPathFindSearch& search) {
  const CGameAreaManager::TAreas& areas = mgr.AreaManager()->GetLoadedAreas();
  const CVector3f adjusted = search.GetSearchAdjustedPointWR(point);
  for (CGameAreaManager::TAreas::iterator it = areas.begin(); it != areas.end(); ++it) {
    const rstl::ncrc_ptr< CGameArea > gameArea = *it;
    if (gameArea) {
      CPFArea* const area = CPFAreaFromGameArea(*gameArea);
      if (area != nullptr &&
          area->IsPointInRegionsWR(adjusted, search.GetRegionFlags(), search.GetCreatureMask(), search.IsInAir(),
                                   search.GetObstructions(), search.GetObstructionEntities(),
                                   search.GetNearGroundCheckFilter(), CPFArea::EDynamicRegionBehavior(0))) {
        return gameArea;
      }
    }
  }
  return rstl::ncrc_ptr< CGameArea >();
}

bool NPathFind::TargetPathFindAreaIsValidForSearch(CStateManager& mgr, const CPathFindGOC& pathFind,
                                                   const CEntityGOC& target) {
  if (pathFind.GetSearch()->SearchesOtherAreas()) {
    return true;
  }
  const int area = pathFind.GetSearch()->GetAreaIndex();
  if (target.IsPlayer()) {
    if (const CPFArea* const current = CPFAreaFromGameArea(*mgr.AreaManager()->CurrentArea())) {
      return area == current->GetIndex();
    }
  }
  const TUniqueId id = target.GetFirstComponentByComponentType(EGOComponentType(skPathFindComponent));
  if (id != kInvalidUniqueId) {
    if (const CPathFindGOC* const other = static_cast< const CPathFindGOC* >(mgr.ObjectManager().ComponentById(id))) {
      return area == other->GetSearch()->GetAreaIndex();
    }
  }
  const CPFArea* const targetArea = CPFAreaFromGameArea(*target.GetArea());
  return targetArea == nullptr || area == targetArea->GetIndex();
}
