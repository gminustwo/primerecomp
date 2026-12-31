#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

class CVector3f;

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class CScriptPickupGeneratorMP1 : public CEntityMP1 {
public:
  CScriptPickupGeneratorMP1(const CEntityInfoMP1& info, const CVector3f& position, float frequency);
  ~CScriptPickupGeneratorMP1() override;

private:
  char x20_[0x18];
};
CHECK_SIZEOF(CScriptPickupGeneratorMP1, 0x38);
