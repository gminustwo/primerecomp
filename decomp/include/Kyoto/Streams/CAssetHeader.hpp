#pragma once

#include "types.h"

class CInputStream;
class COutputStream;

// The older kind of header: the file's bytes as they are. The names of the fields are guesses.
class CAssetHeader {
public:
  inline CAssetHeader(ushort magic, ushort version) : mMagic(magic), mVersion(version) {}
  CAssetHeader(CInputStream& in);
  void PutTo(COutputStream& out) const;
  bool ValidateAgainst(const CAssetHeader& other) const;

  inline ushort GetMagic() const { return mMagic; }
  inline ushort GetVersion() const { return mVersion; }

private:
  ushort mMagic;
  ushort mVersion;
};
CHECK_SIZEOF(CAssetHeader, 0x4);
