#pragma once

#include "Kyoto/CFourCC.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

// The head of a file: "RFRM", how long it is and what it holds. The names of the fields are guesses.
class CFormDescriptor {
public:
  CFormDescriptor(CInputStream& in);
  CFormDescriptor(CFourCC type, uint version, uint otherVersion, ulong x10);

  static CFormDescriptor PeekForm(CInputStream& in);
  void PutTo(COutputStream& out) const;

  inline const CFourCC& GetType() const { return mType; }
  inline ulong GetSize() const { return mSize; }
  inline uint GetVersion() const { return mVersion; }
  inline uint GetOtherVersion() const { return mOtherVersion; }

  static const size_t skFormDescSize;

private:
  CFourCC mForm;
  ulong mSize; // without the head
  ulong x10_;
  CFourCC mType;
  uint mVersion;
  uint mOtherVersion;
};
CHECK_SIZEOF(CFormDescriptor, 0x28);
