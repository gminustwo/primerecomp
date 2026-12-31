#pragma once

#include "rstl/auto_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class ITweakObjectMP1;

class CTweaksMP1 {
public:
  CTweaksMP1();
  ~CTweaksMP1();

  void RegisterResourceTweaks();
  void RegisterTweaks();

private:
  rstl::reserved_vector< rstl::auto_ptr< ITweakObjectMP1 >, 12 > mTweakObjects;
};
CHECK_SIZEOF(CTweaksMP1, 0xc8);
