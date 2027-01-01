#include "Kyoto/Streams/CAssetHeader.hpp"

#include "Kyoto/Streams/CAssetHeaderExt.hpp"
#include "Kyoto/Streams/CAssetInputStreamEndianScope.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

CAssetHeader::CAssetHeader(CInputStream& in) { in.Get(this, sizeof(*this), CInputStream::kRA_Advance); }

void CAssetHeader::PutTo(COutputStream& out) const { out.Put(this, sizeof(*this)); }

bool CAssetHeader::ValidateAgainst(const CAssetHeader& other) const {
  return mMagic == other.mMagic && mVersion == other.mVersion;
}

CAssetHeaderExt::CAssetHeaderExt(CInputStream& in)
: mMagic(in.ReadUint16()), mReadVersion(in.ReadUint8()), mWriteVersion(in.ReadUint8()) {}

void CAssetHeaderExt::PutTo(COutputStream& out) const {
  out.WriteUint16(mMagic);
  out.WriteUint8(mReadVersion);
  out.WriteUint8(mWriteVersion);
}

bool CAssetHeaderExt::ValidateAgainst(const CAssetHeaderExt& other) const {
  return mMagic == other.mMagic && mReadVersion == other.mReadVersion;
}

CAssetInputStreamEndianScope::CAssetInputStreamEndianScope(CInputStream& in,
                                                           CAssetHeaderExt& header,
                                                           const CAssetHeaderExt& expected)
: mIn(in), mEndian(in.GetEndian()), mIsOther(false) {
  if (header.GetMagic() != expected.GetMagic()) {
    if (__builtin_bswap16(header.GetMagic()) == expected.GetMagic()) {
      in.SetEndian(mEndian == CInputStream::kFEM_Big ? CInputStream::kFEM_Little
                                                     : CInputStream::kFEM_Big);
      header.SetMagic(expected.GetMagic());
    } else {
      mIsOther = true;
    }
  }
}

CAssetInputStreamEndianScope::~CAssetInputStreamEndianScope() {
  if (mIn.GetEndian() != mEndian) {
    mIn.SetEndian(CInputStream::EFileEndianMode(mEndian));
  }
}
