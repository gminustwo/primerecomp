#include "Kyoto/Streams/CFormDescriptor.hpp"

#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "Kyoto/CFourCC.hpp"

namespace NChunkFormat {
extern const CFourCC kForm_RFRM;
const CFourCC kForm_RFRM('R', 'F', 'R', 'M');
} // namespace NChunkFormat

const size_t CFormDescriptor::skFormDescSize = 32;

CFormDescriptor CFormDescriptor::PeekForm(CInputStream& in) {
  char head[40];
  in.Get(head, sizeof(head), CInputStream::kRA_Peek);
  CMemoryInStream stream(head, sizeof(head), CMemoryInStream::kOS_NotOwned);
  return CFormDescriptor(stream);
}

CFormDescriptor::CFormDescriptor(CFourCC type, uint version, uint otherVersion, ulong x10)
: mForm('MRFR'), mSize(0), x10_(x10), mType(type), mVersion(version), mOtherVersion(otherVersion) {}

CFormDescriptor::CFormDescriptor(CInputStream& in)
: mForm(in)
, mSize(in.ReadUint64())
, x10_(in.ReadUint64())
, mType(in)
, mVersion(in.ReadUint32())
, mOtherVersion(in.ReadUint32()) {}

void CFormDescriptor::PutTo(COutputStream& out) const {
  mForm.PutTo(out);
  out.WriteUint64(mSize);
  out.WriteUint64(x10_);
  mType.PutTo(out);
  out.WriteUint32(mVersion);
  out.WriteUint32(mOtherVersion);
}
