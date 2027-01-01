#include "MetroidPrime/NCreatureNavigate.hpp"

#include "Collision/CCollisionMaterial.hpp"
#include "Collision/CIndexedTriangle.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "MetroidPrime/CGameTerrainManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CPathFindGOC.hpp"
#include "MetroidPrime/PathFinding/CPFRegion.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "MetroidPrime/PathFinding/CPathPoint.hpp"

static const uint skFollowsTerrain = 0x40; // the name is a guess

// Moves the point up or down to the terrain's triangle over or under it.
static bool MoveToTerrain(const CGameTerrainManager& terrain, rstl::vector< CVector3f >& vertices,
                          rstl::vector< CIndexedTriangle >& triangles, rstl::vector< CCollisionMaterial >& materials,
                          CVector3f& point) {
  vertices.clear();
  triangles.clear();
  materials.clear();
  const int count = terrain.GetCollisionTriangles(CAABox(point - CVector3f::skOneVector, point + CVector3f::skOneVector),
                                                  vertices, triangles, materials);
  for (int i = 0; i < count; ++i) {
    const CIndexedTriangle& triangle = triangles[i];
    const CVector3f& a = vertices[triangle.GetVertexA()];
    const CVector3f& b = vertices[triangle.GetVertexB()];
    const CVector3f& c = vertices[triangle.GetVertexC()];
    const CVector3f bary = CMath::ToBaryCoords(CVector2f(a.GetX(), a.GetZ()), CVector2f(b.GetX(), b.GetZ()),
                                               CVector2f(c.GetX(), c.GetZ()), CVector2f(point.GetX(), point.GetZ()));
    if (bary.GetZ() >= 0.f && bary.GetX() >= 0.f && bary.GetY() >= 0.f) {
      const CVector3f normal = CVector3f::Cross(b - a, c - a).AsNormalizedOrZero();
      if (__builtin_fabsf(normal.GetY()) < 1e-5f) {
        point.SetY(a.GetY());
      } else {
        point.SetY(point.GetY() - CVector3f::Dot(normal, point - a) / normal.GetY());
      }
      return true;
    }
  }
  return false;
}

void NCreatureNavigate::DefaultAdjustPathHeightsForTerrain(const CStateManager& mgr, CPathFindGOC& pathFind) {
  const CGameTerrainManager& terrain = *mgr.TerrainManager();
  if (!terrain.IsReady()) {
    return;
  }
  CPathFindSearch& search = *pathFind.GetSearch();
  rstl::vector< CVector3f > vertices;
  rstl::vector< CIndexedTriangle > triangles;
  rstl::vector< CCollisionMaterial > materials;
  for (CPathPoint& point : search.WayPoints()) {
    const CPFRegion* const region = point.GetRegion();
    if (region != nullptr && (region->GetFlags() & skFollowsTerrain) != 0) {
      CVector3f position = point.GetPointWR();
      if (MoveToTerrain(terrain, vertices, triangles, materials, position)) {
        point.SetPointWR(position);
      }
    }
  }
}

void NCreatureNavigate::AdjustPathHeightForTerrain(const CStateManager& mgr, CVector3f& position) {
  const CGameTerrainManager& terrain = *mgr.TerrainManager();
  if (terrain.IsReady()) {
    rstl::vector< CVector3f > vertices;
    rstl::vector< CIndexedTriangle > triangles;
    rstl::vector< CCollisionMaterial > materials;
    MoveToTerrain(terrain, vertices, triangles, materials, position);
  }
}

bool NCreatureNavigate::PointsTooCloseForTurn(const CVector3f& a, const CVector3f& b) {
  return __builtin_fabsf((a - b).MagSquared()) < 16.f;
}
