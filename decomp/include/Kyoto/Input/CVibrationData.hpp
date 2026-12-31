#pragma once

#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;

// A vibration file as the console's library wants it.
class CVibrationData {
public:
  CVibrationData(CInputStream& in, ulong size);

  inline const uchar* GetData() const { return mData.data(); }
  inline int GetSize() const { return mData.size(); }

private:
  rstl::vector< uchar > mData;
};
CHECK_SIZEOF(CVibrationData, 0x10);
