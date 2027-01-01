#pragma once

#include "types.h"

class CInputStream;
class COutputStream;

// Which kind of file follows and which versions of the game's tools can read and wrote it. The names of the fields are
// guesses.
class CAssetHeaderExt {
public:
  enum { kMagic = 0x6e44 }; // the name is a guess

  inline CAssetHeaderExt(ushort magic, uchar readVersion, uchar writeVersion)
  : mMagic(magic), mReadVersion(readVersion), mWriteVersion(writeVersion) {}
  CAssetHeaderExt(CInputStream& in);
  void PutTo(COutputStream& out) const;
  bool ValidateAgainst(const CAssetHeaderExt& other) const;

  inline ushort GetMagic() const { return mMagic; }
  inline void SetMagic(ushort magic) { mMagic = magic; }

private:
  ushort mMagic;
  uchar mReadVersion;
  uchar mWriteVersion;
};
CHECK_SIZEOF(CAssetHeaderExt, 0x4);
