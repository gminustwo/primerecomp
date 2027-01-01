#include "MetroidPrime/CGameTerrainManager.hpp"

#include "Collision/CCollisionMaterial.hpp"
#include "Collision/CIndexedTriangle.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CAABox2i.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "Kyoto/Terrain/CTerrainProjectMetaData.hpp"
#include "Kyoto/Terrain/CTerrainProjectRuntime.hpp"
#include "Kyoto/Terrain/CTerrainStreamCache.hpp"
#include "rstl/reserve_by_doubling.hpp"

CGameTerrainManager::CGameTerrainManager() {}

CGameTerrainManager::~CGameTerrainManager() {}

int CGameTerrainManager::GetCollisionTriangles(const CAABox& box, rstl::vector< CVector3f >& vertices,
                                                rstl::vector< CIndexedTriangle >& triangles,
                                                rstl::vector< CCollisionMaterial >& materials) const {
  if (!mRuntime) {
    return 0;
  }
  const CAABox bounds = WorldToTerrain(box);
  const CVector3f center = bounds.GetCenterPoint();
  const CVector3f extent = (bounds.GetMaxPoint() - bounds.GetMinPoint()) * 0.5f;
  const int level = GetBestLODForCollisionBounds(bounds);
  if (level < 0 || level >= mLevelCount) {
    return 0;
  }
  const CAABox2i elems = mRuntime->GetMetaData().GetElemRangeForBounds(level, center, extent);
  const int count = AssembleCollisionLattice(level, elems, vertices, triangles);
  materials.resize(1, CCollisionMaterial(NCollisionMaterial::kCO_Floor, NCollisionMaterial::EMaterialType(3),
                                         NCollisionMaterial::EWorldType(0), 0, 0x1e010));
  return count;
}

int CGameTerrainManager::AssembleCollisionLattice(int level, const CAABox2i& elems,
                                                   rstl::vector< CVector3f >& vertices,
                                                   rstl::vector< CIndexedTriangle >& triangles) const {
  const int width = elems.GetWidth();
  const int height = elems.GetHeight();
  const int triangleCount = width * height * 2;
  vertices.reserve(vertices.size() + (height + 1) * (width + 1));
  triangles.reserve(triangles.size() + triangleCount);
  int index = vertices.size();
  for (int y = 0; y <= height; ++y) {
    for (int x = 0; x <= width; ++x) {
      const CVector2i elem(elems.GetMinPoint().GetX() + x, elems.GetMinPoint().GetY() + y);
      vertices.push_back(TerrainToWorld(mCache->ElemIndexToVertexPosition(level, elem)));
      const int next = index + 1;
      if (y < height && x < width) {
        const int below = index + width + 1;
        // The squares' diagonals turn with each row.
        if ((elems.GetMinPoint().GetY() + y) % 2 == 1) {
          triangles.emplace_back(index, next, below, 0, 0);
          triangles.emplace_back(below, next, below + 1, 0, 0);
        } else {
          triangles.emplace_back(index, below + 1, below, 0, 0);
          triangles.emplace_back(index, next, below + 1, 0, 0);
        }
      }
      index = next;
    }
  }
  return triangleCount;
}

CCollisionMaterial CGameTerrainManager::GetDefaultCollisionMaterial() const {
  return CCollisionMaterial(NCollisionMaterial::kCO_Floor, NCollisionMaterial::EMaterialType(3),
                            NCollisionMaterial::EWorldType(0), 0, 0x1e010);
}

void CGameTerrainManager::UpdateClipMap(const CFrustumPlanes& frustum, const CVector3f& eye, float dt, bool force) {
  CTerrainManager::UpdateClipMap(frustum, WorldToTerrain(eye), dt, force);
}

void CGameTerrainManager::RegisterAreaHeightfield(uchar group, const NHeightfieldUtils::SSimpleHeightfieldData& data) {
  SAreaHeightfield heightfield;
  heightfield.mGroup = group;
  heightfield.mData = data;
  rstl::reserve_by_doubling(mAreaHeightfields, ulong(long(mAreaHeightfields.size())) + 4, 4);
  mAreaHeightfields.push_back(heightfield);
}

void CGameTerrainManager::UnregisterAreaHeightfield(uchar group) {
  for (int i = 0; i < mAreaHeightfields.size(); ++i) {
    if (mAreaHeightfields[i].mGroup == group) {
      mAreaHeightfields[i] = mAreaHeightfields.back();
      mAreaHeightfields.pop_back();
      return;
    }
  }
}

bool CGameTerrainManager::GetAreaHeightfield(uchar group, NHeightfieldUtils::SSimpleHeightfieldData& data) const {
  for (const SAreaHeightfield& heightfield : mAreaHeightfields) {
    if (heightfield.mGroup == group) {
      data = heightfield.mData;
      return true;
    }
  }
  return false;
}
