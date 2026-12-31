#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

class CVector3f;

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class CScriptGeneratorMP1 : public CEntityMP1 {
public:
  CScriptGeneratorMP1(const CEntityInfoMP1& info, int spawnCount, bool noReuseFollowers, const CVector3f& offset,
                      bool noInheritTransform, float minScale, float maxScale);
  ~CScriptGeneratorMP1() override;

private:
  char x20_[0x20];
};
CHECK_SIZEOF(CScriptGeneratorMP1, 0x40);
