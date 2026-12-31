#pragma once

#include "Kyoto/Materials/CMaterialData.hpp"
#include "types.h"

// A single whole number.
class CMaterialIntData : public CMaterialData {
public:
  CMaterialIntData(EMaterialDataId id, int value);

  inline int GetValue() const { return mValue; }
  inline void SetValue(int value) { mValue = value; }

private:
  int mValue;
};
CHECK_SIZEOF(CMaterialIntData, 0x18);
