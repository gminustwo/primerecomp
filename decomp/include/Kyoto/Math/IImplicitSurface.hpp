#pragma once

#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"

// Part of a mathematical surface. A normalized offset is a part of the surface's size, or of a turn where it is round.
class IImplicitSurface {
public:
  IImplicitSurface();
  virtual CVector3f GetClosestPoint(const CVector3f& point) const = 0;
  // The closest point, then this much further along the surface.
  virtual CVector3f GetClosestPointWithNormalizedOffset(const CVector3f& point, const CVector2f& offset) const = 0;
  // Whether the point is in front of the surface: it doesn't have to touch it.
  virtual bool IsFacing(const CVector3f& point) const = 0;
  // Both numbers go from -1 to 1 across the surface.
  virtual CVector3f GetWorldSpacePoint(const CVector2f& at) const;
  virtual ~IImplicitSurface() = 0;
};
CHECK_SIZEOF(IImplicitSurface, 0x8);
