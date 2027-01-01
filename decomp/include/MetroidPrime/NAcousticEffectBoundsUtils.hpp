#pragma once

#include "Kyoto/Audio/NAxalAcoustics.hpp"
#include "rstl/vector.hpp"

class CTransform4f;
class CVector3f;
struct SLdrAcousticEffectBounds;

namespace NAcousticEffectBoundsUtils {
// The shapes from an object's properties, in the world.
rstl::vector< NAxal::SAcousticShape > GetAcousticBounds(const SLdrAcousticEffectBounds& bounds, const CTransform4f& xf,
                                                        const CVector3f& scale);
} // namespace NAcousticEffectBoundsUtils
