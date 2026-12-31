#define MPR_GUID_TEXT
#include "Kyoto/CObjectId.hpp"

#include "Kyoto/SResTag.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "rstl/string.hpp"

const CObjectId& CObjectId::Invalid() { return gkInvalidAssetId; }

CObjectId::CObjectId(CInputStream& in) : CGuid(in) {}

void CObjectId::PutTo(COutputStream& out) const { CGuid::PutTo(out); }

size_t CObjectId::GetPutToSize() const { return CGuid::GetPutToSize(); }

CObjectId CObjectId::FromString(const rstl::basic_string< char, rstl::char_traits< char >, rstl::rmemory_allocator >& str) { return CObjectId(CGuid::FromString(str)); }

bool CObjectId::operator<(const CObjectId& other) const { return CGuid::operator<(other); }

SResTag::SResTag(CInputStream& in) : mType(in.ReadUint32()), mId(in) {}

void SResTag::PutTo(COutputStream& out) const {
  out.WriteUint32(mType);
  mId.PutTo(out);
}
