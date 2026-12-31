#pragma once

#include "Kyoto/NHeightfieldUtils.hpp"
#include "Kyoto/Terrain/CTerrainManager.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAABox;
class CAABox2i;
class CCollisionMaterial;
class CIndexedTriangle;

// The terrain as the game uses it, and the rooms' heightfields.
class CGameTerrainManager : public CTerrainManager {
public:
  CGameTerrainManager();
  ~CGameTerrainManager() override;
  // The eye is in the world.
  void UpdateClipMap(const CFrustumPlanes& frustum, const CVector3f& eye, float dt, bool force) override;

  // Adds the triangles of the ground in the box: how many.
  int GetCollisionTriangles(const CAABox& box, rstl::vector< CVector3f >& vertices,
                            rstl::vector< CIndexedTriangle >& triangles,
                            rstl::vector< CCollisionMaterial >& materials) const;
  // How many triangles there are.
  int AssembleCollisionLattice(int level, const CAABox2i& elems, rstl::vector< CVector3f >& vertices,
                               rstl::vector< CIndexedTriangle >& triangles) const;
  CCollisionMaterial GetDefaultCollisionMaterial() const;
  void RegisterAreaHeightfield(uchar group, const NHeightfieldUtils::SSimpleHeightfieldData& data);
  void UnregisterAreaHeightfield(uchar group);
  bool GetAreaHeightfield(uchar group, NHeightfieldUtils::SSimpleHeightfieldData& data) const;

private:
  // The names are guesses.
  struct SAreaHeightfield {
    uchar mGroup;
    NHeightfieldUtils::SSimpleHeightfieldData mData;
  };

  rstl::vector< SAreaHeightfield > mAreaHeightfields;
};
CHECK_SIZEOF(CGameTerrainManager, 0x1e8);
