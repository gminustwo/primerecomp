#pragma once

#include "Kyoto/Materials/CMaterialData.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "types.h"

// A matrix.
class CMaterialMatrix4Data : public CMaterialData {
public:
  CMaterialMatrix4Data(EMaterialDataId id, const CMatrix4f& value);

private:
  CMatrix4f mValue;
};
CHECK_SIZEOF(CMaterialMatrix4Data, 0x50);
