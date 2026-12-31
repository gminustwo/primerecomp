#pragma once

#include "MetroidPrime/CPortalFrustumManager.hpp"
#include "types.h"

class CGameAreaManager;
class CStateManager;
class CStateManagerGameLogicMP1;

// Prime 1's doors as portals to the rooms around the current one.
class CPortalFrustumManagerMP1 : public CPortalFrustumManager {
public:
  enum EPortalType { kPT_Zero, kPT_One }; // the docks' own shapes, or the doors' bounds; the names are guesses

  CPortalFrustumManagerMP1();
  void UpdateAreaPortals(CStateManager& mgr, EPortalType type);

private:
  void GenerateDockPortalsFromQuad(CStateManager& mgr, CStateManagerGameLogicMP1& logic, CGameAreaManager& areas,
                                   const CFrustumPlanes& frustum, const CTransform4f& camera,
                                   NPortalFrustum::TQuadDescriptions& portals);
  void GenerateDoorPortalsFromBounds(CStateManager& mgr, CStateManagerGameLogicMP1& logic, CGameAreaManager& areas,
                                     const CFrustumPlanes& frustum, const CTransform4f& camera,
                                     NPortalFrustum::TBoundsDescriptions& portals);
};
CHECK_SIZEOF(CPortalFrustumManagerMP1, 0x1c0);
