#pragma once

#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

// A color over time: one curve per component. Member names are guesses.
class CColorGradient {
public:
  CColorGradient();
  CColorGradient(CInputStream& in);

  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  void AssignFromStream(CInputStream& in, rstl::owned_memory_arena_allocator* arena);
  void PutTo(COutputStream& out) const;

  CColor4f EvaluateAt(float time) const;

private:
  rstl::reserved_vector< CMayaSpline, 4 > mCurves;
};
CHECK_SIZEOF(CColorGradient, 0xe8);
