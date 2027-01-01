#pragma once

class CVector3f;
class CPathFindGOC;
class CStateManager;

namespace NCreatureNavigate {
void DefaultAdjustPathHeightsForTerrain(const CStateManager& mgr, CPathFindGOC& pathFind);
void AdjustPathHeightForTerrain(const CStateManager& mgr, CVector3f& position);
bool PointsTooCloseForTurn(const CVector3f& a, const CVector3f& b);
} // namespace NCreatureNavigate
