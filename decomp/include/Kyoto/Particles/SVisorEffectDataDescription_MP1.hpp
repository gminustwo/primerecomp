#pragma once

#include "Kyoto/Particles/IElement.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CBuildContext;

// What a particle effect says about SVisorEffectData_MP1. The names of the members are guesses.
struct SVisorEffectDataDescription_MP1 {
  SVisorEffectDataDescription_MP1();

  void Delete();
  void FinalizeRef(CBuildContext& ctx);
  void Compile();

  CElementTypeColor mOuterTint;
  CElementTypeColor mInnerTint;
  CElementTypeColor mTint;
  CElementTypeReal mBloomScale;
  rstl::optional_object< float > mSplatSize1;
  rstl::optional_object< float > mSplatSize2;
  rstl::optional_object< int > mDuration;
  bool mIsUsed : 1; // there is any of them
};
CHECK_SIZEOF(SVisorEffectDataDescription_MP1, 0x40);
