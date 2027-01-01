#pragma once

#include "types.h"

namespace NRenderer_MPT {

// While there is one, the renderer knows this game's materials and models.
class CSystemRef {
public:
  CSystemRef();
  ~CSystemRef();

private:
  uint x0_; // nothing seen uses it
};
CHECK_SIZEOF(CSystemRef, 0x4);

} // namespace NRenderer_MPT
