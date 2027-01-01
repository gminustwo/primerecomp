#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"

// Small things the components with scene nodes do. The game has them inlined, so all names are guesses.

// Where an object is, with its size.
inline CTransform4f ScaledTransformOf(const CEntityGOC& entity) {
  const CTransform4f& xf = entity.Placement().mTransform;
  const CVector3f& scale = entity.Placement().mScale;
  const CVector3f x = xf.GetColumn(0) * scale.GetX();
  const CVector3f y = xf.GetColumn(1) * scale.GetY();
  const CVector3f z = xf.GetColumn(2) * scale.GetZ();
  return CTransform4f(x.GetX(), y.GetX(), z.GetX(), xf.Get(0, 3), x.GetY(), y.GetY(), z.GetY(), xf.Get(1, 3), x.GetZ(),
                      y.GetZ(), z.GetZ(), xf.Get(2, 3));
}
