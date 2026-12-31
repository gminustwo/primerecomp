#include "Kyoto/Animation/NAnimStream.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Streams/CDataStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "rstl/new.hpp"

namespace NAnimStream {

SFragDecode* SFragDecode::New(int id, const rstl::vector< ushort >& data) {
  const int size = data.size() * int(sizeof(ushort));
  SFragDecode* const decode =
      new (CMemory::Alloc(size + 4, IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA", "uint8"))
          SFragDecode(ushort(data.size()), ushort(id));
  CBasics::FastMemCopy(decode->mData, data.data(), size);
  return decode;
}

SFragDecode* SFragDecode::Load(CDataStream& in) {
  const ushort id = in.ReadUInt16();
  const ushort count = in.ReadUInt16();
  const uint size = count * uint(sizeof(ushort));
  SFragDecode* const decode =
      new (CMemory::Alloc(size + 4, IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA", "uint8"))
          SFragDecode(count, id);
  in.Read(decode->mData, int(size));
  return decode;
}

void SFragDecode::PutTo(COutputStream& out) const {
  const uint size = mCount * uint(sizeof(ushort));
  out.WriteUint16(mId);
  out.WriteUint16(mCount);
  out.Put(mData, size);
}

} // namespace NAnimStream
