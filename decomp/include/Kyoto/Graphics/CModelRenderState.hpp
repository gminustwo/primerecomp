#pragma once

#include "Kyoto/Math/CColor4f.hpp"
#include "types.h"

// How a model is drawn. Only its first part is known. The names of the colors are guesses.
class CModelRenderState {
public:
  // Which of the colors below something changed.
  enum {
    kOM_Black18 = 1,
    kOM_White28 = 2,
    kOM_Added = 4,
    kOM_Color = 8,
    kOM_UnsortedDepthFirst = 0x10, // when they are drawn as sorted
    kOM_SortedDepthFirst = 0x20,
    kOM_NoDepthWrite = 0x40,
    kOM_SkinOnCpu = 0x80, // bones, not in the shaders
    kOM_ForceSorted = 0x100
  };
  static const uint skOverrideMask;

  CModelRenderState();

  bool GetShouldRender() const;
  bool GetAllowInstancedRender() const;
  // Whether something can be seen through the whole model. The name is a guess.
  inline bool IsForcedSorted() const {
    return (mOverrides & kOM_ForceSorted) != 0 || ((mOverrides & kOM_Color) != 0 && mColor.GetAlpha() < 1.f);
  }

  uint mOverrides;
  uint x4_;
  CColor4f mColor;
  CColor4f x18_;
  CColor4f x28_;
  CColor4f mAdded;
};
