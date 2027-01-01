#include "Kyoto/Animation/CEventStreamDataSet.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Streams/CDataStream.hpp"
#include "rstl/new.hpp"

CEventStreamDataSet::SNode* CEventStreamDataSet::SNode::New(short anim, short size) {
  return new (CMemory::Alloc(size + sizeof(SNode), IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA", "uint8"))
      SNode(anim, size);
}

CEventStreamDataSet::CEventStreamDataSet(int count) : mCount(count), mNodes(nullptr) {
  if (count > 0) {
    mNodes = static_cast< SNode** >(CMemory::Alloc(count * sizeof(SNode*), IAllocator::kHI_None,
                                                   IAllocator::kSC_Default, 8, "NA", "SNode *"));
    CBasics::FastZeroMemory(mNodes, mCount * sizeof(SNode*));
  }
}

CEventStreamDataSet::~CEventStreamDataSet() {
  if (SNode** const nodes = mNodes) {
    mNodes = nullptr;
    for (int i = 0; i < mCount; ++i) {
      if (SNode* const node = nodes[i]) {
        nodes[i] = nullptr;
        operator delete(node);
      }
    }
    operator delete(nodes);
  }
}

CEventStreamDataSet* CEventStreamDataSet::New(int count) { return NEW CEventStreamDataSet(count); }

CEventStreamDataSet* CEventStreamDataSet::Load(CDataStream& in) {
  const int count = in.ReadInt32();
  CEventStreamDataSet* const set = NEW CEventStreamDataSet(count);
  for (int i = 0; i < count; ++i) {
    const short anim = in.ReadInt16();
    const short size = in.ReadInt16();
    SNode* const node = SNode::New(anim, size);
    in.Read(node + 1, size);
    set->mNodes[i] = node;
  }
  return set;
}
