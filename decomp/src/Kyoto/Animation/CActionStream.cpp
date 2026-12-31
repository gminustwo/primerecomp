#include "Kyoto/Animation/CActionStream.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/NFxOp.hpp"
#include "Kyoto/Streams/CDataStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "rstl/new.hpp"

CActionStream::CActionStream(NFxOp::EActionOpType type, int size) : mFunction(NFxOp::sActionFuncSet[type]), mSize(size) {}

CActionStream* CActionStream::New(NFxOp::EActionOpType type, int size) {
  return new (CMemory::Alloc(int(size + sizeof(CActionStream)), IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA",
                             "uint8")) CActionStream(type, size);
}

CActionStream* CActionStream::Load(CDataStream& in) {
  const int size = in.ReadInt16();
  const NFxOp::EActionOpType type = NFxOp::EActionOpType(in.ReadUInt8());
  CActionStream* const action = New(type, size);
  in.Read(action->GetData(), size);
  return action;
}

void CActionStream::ReadIntoMemory(CDataStream& in) { in.Read(GetData(), mSize); }

void CActionStream::PutTo(COutputStream& out) const {
  out.WriteUint16(ushort(mSize));
  out.WriteUint8(uchar(NFxOp::find_actionop_idx(mFunction)));
  out.Put(GetData(0), mSize);
}
