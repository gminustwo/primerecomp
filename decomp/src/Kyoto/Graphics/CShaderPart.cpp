#include "Kyoto/Graphics/CShaderPart.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

static inline rstl::rc_ptr< uchar > NewData(uint size) {
  return rstl::rc_ptr< uchar >(
      new ("NA", nullptr, IAllocator::EHint(0), IAllocator::ECategory(6)) uchar[size]);
}

CShaderPart::CShaderPart(ESource source, const rstl::string& name, const rstl::string& text)
: mSource(source), mState(kSt_Text), mName(name), mSize(0) {
  if (text.length() != 0) {
    mSize = uint(text.length());
    const rstl::rc_ptr< uchar > data = NewData(mSize);
    for (ulong i = 0; i < text.length(); ++i) {
      data.get()[i] = uchar(text.data()[i]);
    }
    mData = data;
  }
}

CShaderPart::CShaderPart(ESource source, EState state, const rstl::string& name,
                         const rstl::rc_ptr< uchar >& data, uint size)
: mSource(source), mState(state), mName(name), mSize(size), mData(data) {}

CShaderPart::CShaderPart(CInputStream& in)
: mSource(ESource(in.ReadUint8()))
, mState(EState(in.ReadUint8()))
, mName(in)
, mSize(in.ReadUint32()) {
  if (mSize != 0) {
    const rstl::rc_ptr< uchar > data = NewData(mSize);
    in.Get(data.get(), mSize, CInputStream::kRA_Advance);
    mData = data;
  }
}

void CShaderPart::PutTo(COutputStream& out) const {
  out.WriteUint8(uchar(mSource));
  out.WriteUint8(uchar(mState));
  mName.PutTo(out);
  out.WriteUint32(mSize);
  if (mSize != 0) {
    out.Put(mData.get(), mSize);
  }
}

rstl::string CShaderPart::GetAsString() const {
  return rstl::string(mData.get(), mData.get() + mSize);
}
