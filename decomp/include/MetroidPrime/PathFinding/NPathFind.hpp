#pragma once

#include "MetroidPrime/PathFinding/CPFRegion.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CEntityGOC;
class CGameArea;
class CPFArea;
class CPathFindGOC;
class CPathFindPointSearch;
class CPathFindSearch;
class CStateManager;
class CVector3f;
struct SLdrPathFindCreatureFilterFlags;
struct SLdrPathFindObstructionFlags;
struct SLdrPathFindRegionFlags;

// From the level's data and rooms to path finding's.
namespace NPathFind {
uint build_region_flags(const SLdrPathFindRegionFlags& data);
uint build_creature_filter_flags(const SLdrPathFindCreatureFilterFlags& data);
TPathFindObstructions build_obstruction_flags(const SLdrPathFindObstructionFlags& data);

// They tell a search, and one along points if there is one, where to look; false when there is no path finding data.
bool SetPathFindSearchAreaFromCurrentGameArea(CStateManager& mgr, CPathFindSearch& search,
                                              CPathFindPointSearch* pointSearch);
bool SetPathFindSearchAreaFromGameArea(CGameArea& area, CPathFindSearch& search, CPathFindPointSearch* pointSearch);
bool SetPathFindSearchAreaFromPointWR(CStateManager& mgr, const CVector3f& point, CPathFindSearch& search,
                                      CPathFindPointSearch* pointSearch); // else the current room
bool SetPathFindSearchAreaFromEntity(CStateManager& mgr, CEntityGOC& entity, CPathFindSearch& search,
                                     CPathFindPointSearch* pointSearch);
CPFArea* CPFAreaFromGameArea(CGameArea& area); // null where there is no data
rstl::ncrc_ptr< CGameArea > GameAreaFromPointWR(const CStateManager& mgr, const CVector3f& point,
                                                const CPathFindSearch& search);
bool TargetPathFindAreaIsValidForSearch(CStateManager& mgr, const CPathFindGOC& pathFind, const CEntityGOC& target);
} // namespace NPathFind
