#pragma once

#include "Kyoto/Materials/CMaterialData.hpp"
#include "types.h"

// A single number.
class CMaterialScalarData : public CMaterialData {
public:
  CMaterialScalarData(EMaterialDataId id, float value);

  inline float GetValue() const { return mValue; }
  inline void SetValue(float value) { mValue = value; }

private:
  float mValue;
};
CHECK_SIZEOF(CMaterialScalarData, 0x18);
