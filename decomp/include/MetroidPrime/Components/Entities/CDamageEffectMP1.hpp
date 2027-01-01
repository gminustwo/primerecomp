// Written by tools/goc.py. To work on this class by hand, take this line out of its files first.
#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

// Only its size is known here, until the class is written: then tools/goc.py uses its own header instead of this one.
class CDamageEffectMP1 : public CEntityMP1 {
public:
  ~CDamageEffectMP1() override;

private:
  char x20_[0x320];
};
CHECK_SIZEOF(CDamageEffectMP1, 0x340);
