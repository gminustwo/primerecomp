#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

// Only its size is known here, until the class is written: then its own header takes over.
class CSpacePirateMP1 : public CEntityMP1 {
public:
  ~CSpacePirateMP1() override;

  void TouchedByOmegaPirate(CStateManager& mgr);

private:
  char x20_[0xc60];
};
CHECK_SIZEOF(CSpacePirateMP1, 0xc80);
