#pragma once

#include "Collision/ICollisionFilter.hpp"
#include "types.h"

class CInputStream;

// Passes surfaces that lie the ways it names: floors, walls and ceilings, by the material when it says, else by the
// surface's normal.
class COrientationCollisionFilter : public ICollisionFilter {
public:
  // The names are guesses.
  enum EOrientations { kO_Floor = 1, kO_Wall = 2, kO_Ceiling = 4 };

  COrientationCollisionFilter(uint orientations);
  COrientationCollisionFilter(CInputStream& in);
  bool Passes(const CCollidableObject& object, const CCollisionMaterial& material) const override;
  bool SurfaceCollisionPasses(const CCollidableObject& object, const CCollisionMaterial& material,
                              const CUnitVector3f& normal) const override;
  void PutTo(COutputStream& out) const override;

private:
  uint mOrientations;
};
CHECK_SIZEOF(COrientationCollisionFilter, 0x10);
