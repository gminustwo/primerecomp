#pragma once

#include "Kyoto/Math/CCoords.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

// A place that also has one over its scale, for the way back.
class CCoordsExt : public CCoords {
public:
  CCoordsExt() = default;
  explicit CCoordsExt(const CCoords& coords);

  CCoordsExt& SetScale(const CVector3f& scale);
  CCoordsExt& UpdateInverseScale();
  CVector3f TransformInv(const CVector3f& v) const;
  CVector3f TransformInvVelocity(const CVector3f& v) const;

  CVector3f mInverseScale;
};
CHECK_SIZEOF(CCoordsExt, 0x34);
