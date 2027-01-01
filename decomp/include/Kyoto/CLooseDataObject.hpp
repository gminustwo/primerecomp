#pragma once

#include "Kyoto/Streams/CInputStream.hpp"
#include "rstl/auto_ptr.hpp"

// A resource that is just a file.
class CLooseDataObject {
public:
  explicit CLooseDataObject(CInputStream& in);

  static uint CurrentVersion();
  static uint ResType();
  rstl::auto_ptr< CInputStream > GetInputStream() const;

private:
  rstl::auto_ptr< uchar > mData;
  ulong mSize;
};
CHECK_SIZEOF(CLooseDataObject, 0x18);
