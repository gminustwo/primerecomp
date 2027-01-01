#pragma once

#include "rstl/string.hpp"
#include "types.h"

// Which model an animated character shows from now on.
class CRenderAnimatedModelSelectOptions {
public:
  CRenderAnimatedModelSelectOptions(const rstl::string& name);

  inline const rstl::string& GetName() const { return mName; } // the game inlines it; the name is a guess

private:
  rstl::string mName;
  int x18_;
  void* x20_[4]; // null at first
};
CHECK_SIZEOF(CRenderAnimatedModelSelectOptions, 0x40);
