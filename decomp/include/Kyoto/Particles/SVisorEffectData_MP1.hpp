#pragma once

#include "Kyoto/Math/CColor4f.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

struct SVisorEffectDataDescription_MP1;
namespace NEvaluator {
class CVarContext;
}

// What an effect in front of the visor does to the rest of the picture. The names of the fields are guesses.
struct SVisorEffectData_MP1 {
  SVisorEffectData_MP1(const CColor4f& outerTint, const CColor4f& innerTint, const CColor4f& tint, float bloomScale,
                       float splatSize1, float splatSize2, int duration);

  static void ExtractCurrentData(const NEvaluator::CVarContext& ctx, int time,
                                 const SVisorEffectDataDescription_MP1& description,
                                 rstl::optional_object< SVisorEffectData_MP1 >& out);

  CColor4f mOuterTint; // of the damage filter: at the picture's edge
  CColor4f mInnerTint; // and in its middle
  CColor4f mTint;
  float mBloomScale;
  float mSplatSize1; // the limits for a splat of goo, in no order
  float mSplatSize2;
  int mDuration; // since its last particle, in ticks. -1: as long as there are particles
};
CHECK_SIZEOF(SVisorEffectData_MP1, 0x40);
