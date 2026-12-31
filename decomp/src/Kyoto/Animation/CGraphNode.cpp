#include "Kyoto/Animation/CGraphNode.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CAnim.hpp"
#include "Kyoto/Animation/CGraphAnim.hpp"
#include "Kyoto/Animation/CGraphBlendTransition.hpp"
#include "Kyoto/Animation/CNodeIdList.hpp"

static int sLastId = 1; // name guessed

static const CGraphNodeStructureAnim sStructureAnim;
static const CGraphNodeStructureChild sStructureChild(0x20);
static const CGraphNodeStructurePair sStructurePair;
static const CGraphNodeStructureSequence sStructureSequence;

const CGraphNodeStructure* const CGraphNodeStructure::sStructureTable[4] = {
    &sStructureAnim,
    &sStructureChild,
    &sStructurePair,
    &sStructureSequence,
};

CGraphNode::CGraphNode(NAnim::EGraphNodeType type, EGraphNodeStructureType structure) : mRefCount(0) {
  uint id = __atomic_add_fetch(&sLastId, 1, __ATOMIC_SEQ_CST) & 0xfffffff;
  if (id == 0xfffffff) {
    id = __atomic_add_fetch(&sLastId, 1, __ATOMIC_SEQ_CST);
  }
  mId = (id & 0xfffffff) | uint(type) << 28;
  mFlags = (type <= NAnim::kGNT_Grid ? 0x7f0 : 0x3f0) | (uint(structure) & 0xf);
}

CGraphNode::~CGraphNode() {}

void CGraphNode::intrusive_dec_ref(CGraphNode* node) {
  if (--node->mRefCount <= 0) {
    delete node;
  }
}

bool CGraphNode::AddNode(CChar& chr, CGraphNode* node) { return false; }

CGraphNode* CGraphNode::FindPrev(CGraphNode* first) {
  CGraphNode* previous = nullptr;
  for (CGraphNode* node = first; node != nullptr; node = node->GetNext()) {
    if (node == this) {
      return previous;
    }
    previous = node;
  }
  return nullptr;
}

bool CGraphNode::ReachedAnimEnd(CChar& chr, CGraphNodePath& path) { return false; }

CGraphNodeStructureChild::CGraphNodeStructureChild(int offset) : mOffset(offset) {}

CGraphNodeStructureSequence::CGraphNodeStructureSequence() : CGraphNodeStructureChild(0x30) {}

CGraphNode* CGraphNodeStructureAnim::FindNodeById(const CGraphNode* node, int id) const {
  if (node->GetId() == uint(id)) {
    return const_cast< CGraphNode* >(node);
  }
  const CGraphNode* next = node->GetNext();
  return next != nullptr ? Of(next).FindNodeById(next, id) : nullptr;
}

CGraphNode* CGraphNodeStructureChild::FindNodeById(const CGraphNode* node, int id) const {
  if (node->GetId() == uint(id)) {
    return const_cast< CGraphNode* >(node);
  }
  if (const CGraphNode* child = GetChild(node)) {
    if (CGraphNode* found = Of(child).FindNodeById(child, id)) {
      return found;
    }
  }
  const CGraphNode* next = node->GetNext();
  return next != nullptr ? Of(next).FindNodeById(next, id) : nullptr;
}

CGraphNode* CGraphNodeStructurePair::FindNodeById(const CGraphNode* node, int id) const {
  if (node->GetId() == uint(id)) {
    return const_cast< CGraphNode* >(node);
  }
  const CGraphBlendTransition* blend = static_cast< const CGraphBlendTransition* >(node);
  if (CGraphNode* found = Of(blend->GetTo()).FindNodeById(blend->GetTo(), id)) {
    return found;
  }
  if (CGraphNode* found = Of(blend->GetFrom()).FindNodeById(blend->GetFrom(), id)) {
    return found;
  }
  const CGraphNode* next = node->GetNext();
  return next != nullptr ? Of(next).FindNodeById(next, id) : nullptr;
}

static inline CGraphAnim* AsAnim(const CGraphNode* node) {
  return const_cast< CGraphAnim* >(static_cast< const CGraphAnim* >(node));
}

CGraphAnim* CGraphNodeStructureAnim::FindRightMostAnim(const CGraphNode* node, bool sequence) const {
  return AsAnim(node);
}

CGraphAnim* CGraphNodeStructureChild::FindRightMostAnim(const CGraphNode* node, bool sequence) const {
  const CGraphNode* child = GetChild(node);
  return child != nullptr ? child->FindRightMostAnim(sequence) : nullptr;
}

CGraphAnim* CGraphNodeStructurePair::FindRightMostAnim(const CGraphNode* node, bool sequence) const {
  return static_cast< const CGraphBlendTransition* >(node)->GetTo()->FindRightMostAnim(sequence);
}

CGraphAnim* CGraphNodeStructureSequence::FindRightMostAnim(const CGraphNode* node, bool sequence) const {
  if (sequence) {
    return AsAnim(node);
  }
  const CGraphNode* child = GetChild(node);
  return child != nullptr ? child->FindRightMostAnim(false) : nullptr;
}

CGraphAnim* CGraphNodeStructureAnim::FindRightMostWithAnimId(const CGraphNode* node, int animId) const {
  if (const CGraphNode* next = node->GetNext()) {
    if (CGraphAnim* found = Of(next).FindRightMostWithAnimId(next, animId)) {
      return found;
    }
  }
  return static_cast< const CGraphAnim* >(node)->GetAnim()->GetId() == animId ? AsAnim(node) : nullptr;
}

CGraphAnim* CGraphNodeStructurePair::FindRightMostWithAnimId(const CGraphNode* node, int animId) const {
  if (const CGraphNode* next = node->GetNext()) {
    if (CGraphAnim* found = Of(next).FindRightMostWithAnimId(next, animId)) {
      return found;
    }
  }
  const CGraphNode* to = static_cast< const CGraphBlendTransition* >(node)->GetTo();
  return Of(to).FindRightMostWithAnimId(to, animId);
}

CGraphAnim* CGraphNodeStructureChild::FindRightMostWithAnimId(const CGraphNode* node, int animId) const {
  if (const CGraphNode* next = node->GetNext()) {
    if (CGraphAnim* found = Of(next).FindRightMostWithAnimId(next, animId)) {
      return found;
    }
  }
  const CGraphNode* child = GetChild(node);
  return child != nullptr ? Of(child).FindRightMostWithAnimId(child, animId) : nullptr;
}

CGraphAnim* CGraphNodeStructureSequence::FindRightMostWithAnimId(const CGraphNode* node, int animId) const {
  if (const CGraphNode* next = node->GetNext()) {
    if (CGraphAnim* found = Of(next).FindRightMostWithAnimId(next, animId)) {
      return found;
    }
  }
  if (static_cast< const CGraphAnim* >(node)->GetAnim()->GetId() == animId) {
    return AsAnim(node);
  }
  const CGraphNode* child = GetChild(node);
  return child != nullptr ? Of(child).FindRightMostWithAnimId(child, animId) : nullptr;
}

void CGraphNodeStructureAnim::BuildAnimNodeIds(const CGraphNode* node, CNodeIdList& ids) const {
  ids.push_back(node->GetId());
  if (const CGraphNode* next = node->GetNext()) {
    Of(next).BuildAnimNodeIds(next, ids);
  }
}

void CGraphNodeStructureChild::BuildAnimNodeIds(const CGraphNode* node, CNodeIdList& ids) const {
  ids.push_back(node->GetId());
  if (const CGraphNode* child = GetChild(node)) {
    Of(child).BuildAnimNodeIds(child, ids);
  }
  if (const CGraphNode* next = node->GetNext()) {
    Of(next).BuildAnimNodeIds(next, ids);
  }
}

void CGraphNodeStructurePair::BuildAnimNodeIds(const CGraphNode* node, CNodeIdList& ids) const {
  const CGraphBlendTransition* blend = static_cast< const CGraphBlendTransition* >(node);
  Of(blend->GetTo()).BuildAnimNodeIds(blend->GetTo(), ids);
  Of(blend->GetFrom()).BuildAnimNodeIds(blend->GetFrom(), ids);
  if (const CGraphNode* next = node->GetNext()) {
    Of(next).BuildAnimNodeIds(next, ids);
  }
}

CGraphAnim* CGraphNodeStructureAnim::FindMostSignificantAnim(const CGraphNode* node, float* weight) const {
  if (weight != nullptr) {
    *weight *= static_cast< const CGraphAnim* >(node)->GetAnimBlend();
  }
  return AsAnim(node);
}

CGraphAnim* CGraphNodeStructureChild::FindMostSignificantAnim(const CGraphNode* node, float* weight) const {
  const CGraphNode* child = GetChild(node);
  return child != nullptr ? Of(child).FindMostSignificantAnim(child, weight) : nullptr;
}

// What this reads isn't the blend but a part of the transition's address: the game's own mistake, probably from when the
// class had one field less.
static inline float GetPairBlend(const CGraphBlendTransition* node) {
  return *reinterpret_cast< const float* >(reinterpret_cast< const char* >(node) + 0x30);
}

CGraphAnim* CGraphNodeStructurePair::FindMostSignificantAnim(const CGraphNode* node, float* weight) const {
  const CGraphBlendTransition* blend = static_cast< const CGraphBlendTransition* >(node);
  float fromWeight = 1.f - GetPairBlend(blend);
  CGraphAnim* const from = Of(blend->GetFrom()).FindMostSignificantAnim(blend->GetFrom(), &fromWeight);
  float toWeight = GetPairBlend(blend);
  CGraphAnim* const to = Of(blend->GetTo()).FindMostSignificantAnim(blend->GetTo(), &toWeight);
  if (to != nullptr && (from == nullptr || !(toWeight < fromWeight))) {
    if (weight != nullptr) {
      *weight *= toWeight;
    }
    return to;
  }
  if (weight != nullptr) {
    *weight *= fromWeight;
  }
  return from;
}

CGraphAnim* CGraphNodeStructureSequence::FindMostSignificantAnim(const CGraphNode* node, float* weight) const {
  if (weight != nullptr) {
    *weight *= static_cast< const CGraphAnim* >(node)->GetAnimBlend();
  }
  return AsAnim(node);
}

bool CGraphNodeStructureAnim::IsAdditive(const CGraphNode* node) const {
  return static_cast< const CGraphAnim* >(node)->GetAnim()->IsAdditive();
}

bool CGraphNodeStructureChild::IsAdditive(const CGraphNode* node) const {
  const CGraphNode* child = GetChild(node);
  return child != nullptr ? Of(child).IsAdditive(child) : false;
}

bool CGraphNodeStructurePair::IsAdditive(const CGraphNode* node) const {
  const CGraphBlendTransition* blend = static_cast< const CGraphBlendTransition* >(node);
  bool additive = false;
  if (const CGraphNode* from = blend->GetFrom()) {
    additive = Of(from).IsAdditive(from);
  }
  if (const CGraphNode* to = blend->GetTo()) {
    additive |= Of(to).IsAdditive(to);
  }
  return additive;
}

bool CGraphNodeStructureSequence::IsAdditive(const CGraphNode* node) const {
  return static_cast< const CGraphAnim* >(node)->GetAnim()->IsAdditive();
}

bool CGraphNodeStructureAnim::SkipMovement(CGraphNode* node) const {
  return static_cast< CGraphAnim* >(node)->SkipAnimMovement();
}

bool CGraphNodeStructureChild::SkipMovement(CGraphNode* node) const {
  CGraphNode* child = GetChild(node);
  return child != nullptr ? Of(child).SkipMovement(child) : false;
}

bool CGraphNodeStructurePair::SkipMovement(CGraphNode* node) const {
  CGraphBlendTransition* blend = static_cast< CGraphBlendTransition* >(node);
  if (CGraphNode* from = blend->GetFrom()) {
    Of(from).SkipMovement(from);
  }
  if (CGraphNode* to = blend->GetTo()) {
    Of(to).SkipMovement(to);
  }
  return true;
}

bool CGraphNodeStructureSequence::SkipMovement(CGraphNode* node) const {
  return static_cast< CGraphAnim* >(node)->SkipAnimMovement();
}

void CGraphNode::Solve() {}

CGraphNode* CGraphNode::Simplify(CChar& chr, CGraphNode* previous, bool& remove) { return nullptr; }

bool CGraphNode::UpdateParams(const CChar& chr) { return true; }

CAnimFragNode* CGraphNode::SetupEvent(CEventData& events, CAnimFragNode* node) { return nullptr; }

CGraphNode* CGraphNode::FadeOut(CChar& chr) { return nullptr; }

CNodeIdList::~CNodeIdList() {
  if (int* ids = mIds) {
    mIds = nullptr;
    CMemory::Free(ids + kCount);
  }
}

CNodeIdList& CNodeIdList::operator=(int* ids) {
  if (int* old = mIds) {
    mIds = nullptr;
    CMemory::Free(old + kCount);
  }
  mIds = ids;
  return *this;
}

void CNodeIdList::resize(int count) {
  if (mIds == nullptr) {
    reserve(count);
    return;
  }
  if (mIds[kCapacity] < count) {
    reserve(count);
  }
  mIds[kCount] = count;
}

void CNodeIdList::reserve(int capacity) {
  int* const old = mIds;
  const int count = old != nullptr ? old[kCount] : 0;
  int* const memory = static_cast< int* >(
      CMemory::Alloc((capacity + 2) * sizeof(int), IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA", "int32"));
  mIds = memory - kCount;
  memory[0] = count;
  mIds[kCapacity] = capacity;
  for (int i = 0; i < count; ++i) {
    mIds[i] = old[i];
  }
  if (old != nullptr) {
    CMemory::Free(old + kCount);
  }
}

int* CNodeIdList::release() {
  int* const ids = mIds;
  mIds = nullptr;
  return ids;
}

int CGraphNodePath::sPathAllocDepth = 6;

void CGraphNodePath::IncreaseMaxDepth() {
  mMaxDepth = mMaxDepth + (mMaxDepth >> 2);
  const CGraphNode** const nodes = static_cast< const CGraphNode** >(
      CMemory::Alloc(mMaxDepth * sizeof(const CGraphNode*), IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA",
                     "CGraphNode const *"));
  for (int i = 0; i < mDepth; ++i) {
    nodes[i] = mNodes[i];
  }
  if (mOwned) {
    FreeOwned();
  }
  mNodes = nodes;
  mOwned = true;
  sPathAllocDepth = mMaxDepth;
}

void CGraphNodePath::FreeOwned() {
  if (const CGraphNode** nodes = mNodes) {
    mNodes = nullptr;
    CMemory::Free(nodes);
  }
}
