#pragma once

#include "Kyoto/Math/CAABox2i.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

// Rectangles outside of which nothing is drawn, one for each viewport; none when it is off.
struct SScissorTestState {
  SScissorTestState(const rstl::reserved_vector< CAABox2i, 4 >& boxes);
  SScissorTestState(CInputStream& in);

  static SScissorTestState Enabled(const CAABox2i& box);
  static SScissorTestState Enabled(const rstl::reserved_vector< CAABox2i, 4 >& boxes);
  static SScissorTestState Disabled();

  void PutTo(COutputStream& out) const;

  bool operator==(const SScissorTestState& other) const;

  rstl::reserved_vector< CAABox2i, 4 > mBoxes;
};
CHECK_SIZEOF(SScissorTestState, 0x44);
