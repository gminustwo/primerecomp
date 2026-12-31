#pragma once

#include "Kyoto/Materials/CMaterialData.hpp"
#include "Kyoto/Math/CVector4i.hpp"
#include "types.h"

// Four whole numbers.
class CMaterialInt4Data : public CMaterialData {
public:
  CMaterialInt4Data(EMaterialDataId id, const CVector4i& value);

private:
  CVector4i mValue;
};
CHECK_SIZEOF(CMaterialInt4Data, 0x20);
