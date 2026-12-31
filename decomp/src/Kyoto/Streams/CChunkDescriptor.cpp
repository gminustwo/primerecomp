#include "Kyoto/Streams/CChunkDescriptor.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

const size_t CChunkDescriptor::skChunkDescSize = 24;

CChunkDescriptor::CChunkDescriptor(CInputStream& in)
: mType(in), mSize(in.ReadUint64()), mVersion(in.ReadUint32()), mSkip(in.ReadUint64()) {
  in.SkipAhead(mSkip);
}

CChunkDescriptor::CChunkDescriptor(const CFourCC& type) : mType(type), mSize(0), mVersion(1), mSkip(0) {}

void CChunkDescriptor::PutTo(COutputStream& out) const {
  mType.PutTo(out);
  out.WriteUint64(mSize);
  out.WriteUint32(mVersion);
  out.WriteUint64(mSkip);
}
