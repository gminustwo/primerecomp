#pragma once

#include "types.h"

class CAssetHeaderExt;
class CInputStream;

// Reads a file of the other byte order as such until its end.
class CAssetInputStreamEndianScope {
public:
  CAssetInputStreamEndianScope(CInputStream& in, CAssetHeaderExt& header,
                               const CAssetHeaderExt& expected);
  ~CAssetInputStreamEndianScope();

private:
  CInputStream& mIn; // the names are guesses
  int mEndian;
  bool mIsOther; // the header isn't what was expected in either order
};
CHECK_SIZEOF(CAssetInputStreamEndianScope, 0x10);
