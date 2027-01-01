#include "Kyoto/Animation/CParamSet32.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/Streams/CDataStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "rstl/new.hpp"

CParamSet32::CParamSet32(int nodeCount, int resultCount, int resultSize)
: mNodeCount(nodeCount), mResultSize(resultSize), mResultCount(resultCount) {}

CParamSet32* CParamSet32::New(int nodeCount, int resultCount, int resultSize) {
  return new (CMemory::Alloc(int(sizeof(CParamSet32) - sizeof(uint)) + nodeCount * int(sizeof(uint)) + resultSize,
                             IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA", "uint8"))
      CParamSet32(nodeCount, resultCount, resultSize);
}

CParamSet32* CParamSet32::Load(CDataStream& in) {
  const int nodeCount = in.ReadInt32();
  const int resultSize = in.ReadInt32();
  const int resultCount = in.ReadInt32();
  CParamSet32* const set = New(nodeCount, resultCount, resultSize);
  set->ReadIntoMemory(in);
  return set;
}

void CParamSet32::ReadIntoMemory(CDataStream& in) {
  in.Read(mNodes, mNodeCount * int(sizeof(uint)));
  in.Read(GetResults(), mResultSize);
}

void CParamSet32::PutTo(COutputStream& out) const {
  out.WriteInt32(mNodeCount);
  out.WriteInt32(mResultSize);
  out.WriteInt32(mResultCount);
  out.Put(mNodes, mNodeCount * long(sizeof(uint)));
  out.Put(GetResults(), mResultSize);
}

int CParamSet32::GetResultIdx(const CChar& chr) const {
  uint values[8];
  chr.GetPose().GetDwordValueSet(mNodeCount, mNodes, values);
  const SResult* result = GetResults();
  for (int i = 0; i < mResultCount; ++i) {
    int nodes = result->mValueNodes;
    int fits = 0;
    for (; fits < result->mValueCount; ++fits) {
      if (values[nodes & 7] != result->mValues[fits]) {
        break;
      }
      nodes >>= 3;
    }
    if (fits == result->mValueCount) {
      return result->mResult;
    }
    result = result->GetNext();
  }
  return -1;
}
