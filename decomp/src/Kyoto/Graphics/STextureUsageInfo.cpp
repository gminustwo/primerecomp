#include "Kyoto/Graphics/STextureUsageInfo.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

STextureUsageInfo STextureUsageInfo::WithCustomTexCoordIndex(uint index) {
  return STextureUsageInfo(index, kTF_None, kTW_None, kTB_None);
}

STextureUsageInfo::STextureUsageInfo()
: mTexCoordIndex(0)
, mFilter(kTF_None)
, mWrapU(kTW_None)
, mWrapV(kTW_None)
, mWrapW(kTW_None)
, mAnisotropy(kTAR_None)
, mBorder(kTB_None) {}

STextureUsageInfo::STextureUsageInfo(uint texCoordIndex, ETextureFilter filter, ETextureWrap wrap,
                                     ETextureBorder border)
: mTexCoordIndex(texCoordIndex)
, mFilter(filter)
, mWrapU(wrap)
, mWrapV(wrap)
, mWrapW(wrap)
, mAnisotropy(kTAR_None)
, mBorder(border) {}

STextureUsageInfo::STextureUsageInfo(uint texCoordIndex, ETextureFilter filter, ETextureWrap wrapU,
                                     ETextureWrap wrapV, ETextureWrap wrapW, ETextureBorder border)
: mTexCoordIndex(texCoordIndex)
, mFilter(filter)
, mWrapU(wrapU)
, mWrapV(wrapV)
, mWrapW(wrapW)
, mAnisotropy(kTAR_None)
, mBorder(border) {}

STextureUsageInfo::STextureUsageInfo(CInputStream& in)
: mTexCoordIndex(in.ReadUint32())
, mFilter(ETextureFilter(in.ReadInt32()))
, mWrapU(ETextureWrap(in.ReadInt32()))
, mWrapV(ETextureWrap(in.ReadInt32()))
, mWrapW(ETextureWrap(in.ReadInt32()))
, mAnisotropy(kTAR_None)
, mBorder(kTB_None) {}

void STextureUsageInfo::PutTo(COutputStream& out) const {
  out.WriteUint32(mTexCoordIndex);
  out.WriteInt32(mFilter);
  out.WriteInt32(mWrapU);
  out.WriteInt32(mWrapV);
  out.WriteInt32(mWrapW);
}
