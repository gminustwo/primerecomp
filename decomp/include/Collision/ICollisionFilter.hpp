#pragma once

#include "types.h"

class CCollidableObject;
class CCollisionMaterial;
class COutputStream;
class CUnitVector3f;

// Decides what an object collides with.
class ICollisionFilter {
public:
  virtual ~ICollisionFilter() = 0;
  virtual bool Passes(const CCollidableObject& object, const CCollisionMaterial& material) const = 0;
  virtual bool SurfaceCollisionPasses(const CCollidableObject& object,
                                      const CCollisionMaterial& material,
                                      const CUnitVector3f& normal) const = 0;
  virtual void PutTo(COutputStream& out) const = 0;
};
inline ICollisionFilter::~ICollisionFilter() {}
