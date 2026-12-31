#include "Kyoto/Animation/CEffectSet.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CParamSet32.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Streams/CDataStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

CEffectSet::CEffectSet(short effectCount, short paramSetCount)
: mEffectCount(effectCount), mParamSetCount(paramSetCount), mEffects(nullptr), mParamSets(nullptr), mTags(nullptr) {
  const ulong paramSetsSize = paramSetCount * sizeof(CParamSet32*);
  const ulong size = paramSetsSize + effectCount * (sizeof(CToken*) + sizeof(SResTag));
  char* at = nullptr;
  if (int(size) != 0) {
    at = static_cast< char* >(CMemory::Alloc(size, IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA", "uint8"));
    CBasics::FastZeroMemory(at, size);
  }
  if (effectCount > 0) {
    mEffects = reinterpret_cast< CToken** >(at);
    at += effectCount * sizeof(CToken*);
  }
  if (paramSetCount > 0) {
    mParamSets = reinterpret_cast< CParamSet32** >(at);
    at += paramSetsSize;
  }
  if (effectCount > 0) {
    mTags = reinterpret_cast< SResTag* >(at);
  }
}

CEffectSet* CEffectSet::New(short effectCount, short paramSetCount) {
  return NEW CEffectSet(effectCount, paramSetCount);
}

CEffectSet* CEffectSet::Load(CDataStream& in) {
  const short effectCount = in.ReadInt16();
  const short paramSetCount = in.ReadInt16();
  CEffectSet* const set = NEW CEffectSet(effectCount, paramSetCount);
  for (int i = 0; i < effectCount; ++i) {
    const CDataStream::STag tag = in.ReadTag();
    set->mTags[i].mType = tag.mType;
    set->mTags[i].mId = tag.mId;
  }
  for (int i = 0; i < paramSetCount; ++i) {
    set->mParamSets[i] = CParamSet32::Load(in);
  }
  return set;
}

bool CEffectSet::LockTokens(IObjectStore& store, const CObjectId& requester) {
  for (int i = 0; i < mEffectCount; ++i) {
    CToken* const token = NEW CToken(store.GetObj(CObjectTag(mTags[i].mType, mTags[i].mId, requester, nullptr)));
    token->Lock();
    SetEffectByIdx(i, token);
  }
  return true;
}

bool CEffectSet::SetEffectByIdx(int idx, CToken* token) const {
  if (idx >= 0 && idx < mEffectCount) {
    CToken* const old = mEffects[uint(idx)];
    mEffects[uint(idx)] = token;
    delete old;
    return true;
  }
  delete token;
  return false;
}

void CEffectSet::ReleaseTokens() const {
  CToken** const effects = mEffects;
  if (effects != nullptr) {
    for (int i = 0; i < mEffectCount; ++i) {
      if (CToken* const token = effects[i]) {
        effects[i] = nullptr;
        delete token;
      }
    }
  }
}

CEffectSet::~CEffectSet() {
  void* block = mEffects;
  ReleaseTokens();
  mEffects = nullptr;
  if (CParamSet32** const sets = mParamSets) {
    if (block == nullptr) {
      block = sets;
    }
    mParamSets = nullptr;
    for (int i = 0; i < mParamSetCount; ++i) {
      if (CParamSet32* const set = sets[i]) {
        sets[i] = nullptr;
        delete set;
      }
    }
  }
  if (mTags != nullptr) {
    mTags = nullptr;
  }
  if (block != nullptr) {
    operator delete(block);
  }
}

void CEffectSet::PutTo(COutputStream& out) const {
  out.WriteUint16(ushort(mEffectCount));
  out.WriteUint16(ushort(mParamSetCount));
  for (int i = 0; i < mEffectCount; ++i) {
    mTags[i].PutTo(out);
  }
  for (int i = 0; i < mParamSetCount; ++i) {
    mParamSets[i]->PutTo(out);
  }
}

CToken* CEffectSet::GetEffectByIdx(int idx) const {
  return idx >= 0 && idx < mEffectCount ? mEffects[uint(idx)] : nullptr;
}

// It goes by the number of effects.
bool CEffectSet::SetParamSetByIdx(int idx, CParamSet32* set) {
  if (idx >= 0 && idx < mEffectCount) {
    CParamSet32* const old = mParamSets[uint(idx)];
    mParamSets[uint(idx)] = set;
    delete old;
    return true;
  }
  delete set;
  return false;
}

const SResTag* CEffectSet::GetTagByIdx(int idx) const {
  return idx >= 0 && idx < mEffectCount ? &mTags[uint(idx)] : nullptr;
}

const CParamSet32* CEffectSet::GetParamSetByIdx(int idx) const {
  return idx >= 0 && idx < mEffectCount ? mParamSets[uint(idx)] : nullptr;
}
