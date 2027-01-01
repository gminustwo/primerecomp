#include "Kyoto/Materials/CMaterialInstance.hpp"

#include "Kyoto/Materials/CMaterialData.hpp"

CMaterialInstance::CMaterialInstance(const std::initializer_list< const CMaterialInstance* >& parts)
: CMaterialInstance() {
  for (const CMaterialInstance* part : parts) {
    Append(part);
  }
}

void CMaterialInstance::Append(const CMaterialInstance* other) {
  if (other == nullptr || (other->mState.mTopCount == 0 && other->mState.mBottomCount == 0)) {
    return;
  }
  if (mMaterial == kInvalidMaterialHandle) {
    mMaterial = other->mMaterial;
  }
  mDataMask.Add(other->mDataMask);
  mFlags = TMaterialFlags(mFlags.GetBits() | other->mFlags.GetBits());
  if (other->mState.mTopCount != 0) {
    const uint first = mState.mTopCount;
    for (uint i = 0; i < other->mState.mTopCount; ++i) {
      mPartMasks[first + i] = other->mPartMasks[i];
      mParts[first + i] = other->mParts[i];
    }
    mState.mTopCount = first + other->mState.mTopCount;
  }
  if (other->mState.mBottomCount != 0) {
    const uint count = mState.mBottomCount;
    for (uint left = other->mState.mBottomCount; left != 0; --left) {
      const uint at = kMaxParts - left;
      mPartMasks[at - count] = other->mPartMasks[at];
      mParts[at - count] = other->mParts[at];
    }
    mState.mBottomCount = count + other->mState.mBottomCount;
  }
}

inline void CMaterialInstance::AddFrom(const CMaterialInstanceData* data) {
  mDataMask.Add(data->DataMask());
  mFlags = TMaterialFlags(mFlags.GetBits() | data->GetFlags().GetBits());
}

CMaterialInstance::CMaterialInstance(
    const std::initializer_list< const CMaterialInstanceData* >& parts)
: CMaterialInstance() {
  for (const CMaterialInstanceData* part : parts) {
    Append(part);
  }
}

void CMaterialInstance::Append(const CMaterialInstanceData* data) {
  if (data != nullptr) {
    if (mMaterial == kInvalidMaterialHandle) {
      mMaterial = data->GetMaterialHandle();
    }
    AddFrom(data);
    mPartMasks[mState.mTopCount] = data->DataMask();
    mParts[mState.mTopCount] = data;
    ++mState.mTopCount;
  }
}

CMaterialInstance::CMaterialInstance(const CMaterialInstance& other) { *this = other; }
CMaterialInstance& CMaterialInstance::operator=(const CMaterialInstance& other) {
  mMaterial = other.mMaterial;
  mDataMask = other.mDataMask;
  mFlags = other.mFlags;
  mState = other.mState;
  CopyArrays(other);
  return *this;
}
CMaterialInstance::CMaterialInstance(CMaterialInstance&& other) {
  *this = static_cast< const CMaterialInstance& >(other);
}
CMaterialInstance& CMaterialInstance::operator=(const CMaterialInstance&& other) {
  return *this = static_cast< const CMaterialInstance& >(other);
}

// Only the parts there are.
void CMaterialInstance::CopyArrays(const CMaterialInstance& other) {
  for (uint i = 0; i < mState.mTopCount; ++i) {
    mPartMasks[i] = other.mPartMasks[i];
    mParts[i] = other.mParts[i];
  }
  for (uint i = kMaxParts - mState.mBottomCount; i < kMaxParts; ++i) {
    mPartMasks[i] = other.mPartMasks[i];
    mParts[i] = other.mParts[i];
  }
}

CMaterialInstance CMaterialInstance::MakeMaskedView(const TMaterialDataMask& data,
                                                    const TMaterialFlags& flags) const {
  CMaterialInstance out(*this);
  out.mDataMask.Keep(data);
  out.mFlags = TMaterialFlags(out.mFlags.GetBits() & flags.GetBits());
  return out;
}

CMaterialInstance CMaterialInstance::MakeViewWithoutMtrlType(uint handle) const {
  CMaterialInstance out;
  for (uint i = 0; i < mState.mTopCount; ++i) {
    const CMaterialInstanceData* part = mParts[i];
    if (part != nullptr && uint(part->GetMaterialHandle()) != handle) {
      out.Append(part);
    }
  }
  for (uint i = kMaxParts - mState.mBottomCount; i < kMaxParts; ++i) {
    const CMaterialInstanceData* part = mParts[i];
    if (part != nullptr && uint(part->GetMaterialHandle()) != handle) {
      out.AppendBottom(part);
    }
  }
  return out;
}

void CMaterialInstance::AppendBottom(const CMaterialInstanceData* data) {
  if (data != nullptr) {
    AddFrom(data);
    const uint at = kMaxParts - 1 - mState.mBottomCount;
    mPartMasks[at] = data->DataMask();
    mParts[at] = data;
    ++mState.mBottomCount;
  }
}

bool CMaterialInstance::IsReady() const {
  for (uint i = 0; i < mState.mTopCount; ++i) {
    if (!mParts[i]->IsReady()) {
      return false;
    }
  }
  for (uint i = kMaxParts - mState.mBottomCount; i < kMaxParts; ++i) {
    if (!mParts[i]->IsReady()) {
      return false;
    }
  }
  return true;
}

// Looks at the top parts even for one that a bottom part has; so do the first five of those below.
bool CMaterialInstance::IsMaterialDataReady(EMaterialDataId id, EMaterialDataType type) const {
  if (GetDataMask().Has(id)) {
    for (ulong i = 0; i < mState.mTopCount; ++i) {
      if (mPartMasks[i].Has(id)) {
        return mParts[i]->IsMaterialDataReady(id, type);
      }
    }
    for (ulong i = 0; i < mState.mBottomCount; ++i) {
      if (mPartMasks[kMaxParts - 1 - uint(i)].Has(id)) {
        return mParts[i]->IsMaterialDataReady(id, type);
      }
    }
  }
  return false;
}

void CMaterialInstance::Prepend(const CMaterialInstanceData* data) {
  if (data != nullptr) {
    if (data->GetMaterialHandle() != kInvalidMaterialHandle) {
      mMaterial = data->GetMaterialHandle();
    }
    AddFrom(data);
    for (int i = mState.mTopCount; i > 0; --i) {
      mPartMasks[i] = mPartMasks[i - 1];
      mParts[i] = mParts[i - 1];
    }
    mPartMasks[0] = data->DataMask();
    mParts[0] = data;
    ++mState.mTopCount;
  }
}

void CMaterialInstance::PrependBottom(const CMaterialInstanceData* data) {
  if (data != nullptr) {
    AddFrom(data);
    for (int left = mState.mBottomCount; left > 0; --left) {
      const uint at = kMaxParts - left;
      mPartMasks[at - 1] = mPartMasks[at];
      mParts[at - 1] = mParts[at];
    }
    mPartMasks[kMaxParts - 1] = data->DataMask();
    mParts[kMaxParts - 1] = data;
    ++mState.mBottomCount;
  }
}

#define FIND_DATA(Getter, BottomIndex)                                                             \
  if (GetDataMask().Has(id)) {                                                                     \
    for (ulong i = 0; i < mState.mTopCount; ++i) {                                                 \
      if (mPartMasks[i].Has(id)) {                                                                 \
        if (auto* data = mParts[i]->Getter(id)) {                                                  \
          return data;                                                                             \
        }                                                                                          \
      }                                                                                            \
    }                                                                                              \
    for (ulong i = 0; i < mState.mBottomCount; ++i) {                                              \
      const uint at = kMaxParts - 1 - uint(i);                                                     \
      if (mPartMasks[at].Has(id)) {                                                                \
        if (auto* data = mParts[BottomIndex]->Getter(id)) {                                        \
          return data;                                                                             \
        }                                                                                          \
      }                                                                                            \
    }                                                                                              \
  }                                                                                                \
  return nullptr

const CMaterialTextureData* CMaterialInstance::GetTextureData(EMaterialDataId id) const {
  FIND_DATA(GetTextureData, i);
}
const CMaterialData* CMaterialInstance::GetComplexData(EMaterialDataId id) const {
  FIND_DATA(GetComplexData, i);
}
const CMaterialData* CMaterialInstance::GetDebugData(EMaterialDataId id) const {
  FIND_DATA(GetDebugData, i);
}
const CColor4f* CMaterialInstance::GetColor(EMaterialDataId id) const { FIND_DATA(GetColor, i); }
const float* CMaterialInstance::GetScalar(EMaterialDataId id) const { FIND_DATA(GetScalar, i); }
const int* CMaterialInstance::GetInt(EMaterialDataId id) const { FIND_DATA(GetInt, at); }
const CVector4i* CMaterialInstance::GetInt4(EMaterialDataId id) const { FIND_DATA(GetInt4, at); }
const CMatrix4f* CMaterialInstance::GetMatrix4(EMaterialDataId id) const {
  FIND_DATA(GetMatrix4, at);
}

CMaterialData* CMaterialInstance::ComplexData(EMaterialDataId id) {
  return const_cast< CMaterialData* >(GetComplexData(id));
}

CMaterialInstance::SMaterialInstanceLinkState CMaterialInstance::GetState() const { return mState; }

void CMaterialInstance::RestoreState(SMaterialInstanceLinkState state) {
  if (mState.mTopCount == state.mTopCount && mState.mBottomCount == state.mBottomCount) {
    return;
  }
  mState = state;
  if (mMaterial != kInvalidMaterialHandle) {
    RecacheMaterialHandle();
  }
  RecacheMasks();
}

void CMaterialInstance::RecacheMaterialHandle() {
  mMaterial = kInvalidMaterialHandle;
  for (uint i = 0; i < mState.mTopCount; ++i) {
    if (mParts[i]->GetMaterialHandle() != kInvalidMaterialHandle) {
      mMaterial = mParts[i]->GetMaterialHandle();
      return;
    }
  }
  for (uint i = kMaxParts - mState.mBottomCount; i < kMaxParts; ++i) {
    if (mParts[i]->GetMaterialHandle() != kInvalidMaterialHandle) {
      mMaterial = mParts[i]->GetMaterialHandle();
      return;
    }
  }
}

void CMaterialInstance::RecacheMasks() {
  TMaterialDataMask data;
  uint flags = 0;
  for (uint i = 0; i < mState.mTopCount; ++i) {
    mPartMasks[i] = mParts[i]->DataMask();
    data.Add(mParts[i]->DataMask());
    flags |= mParts[i]->GetFlags().GetBits();
  }
  for (uint i = kMaxParts - mState.mBottomCount; i < kMaxParts; ++i) {
    mPartMasks[i] = mParts[i]->DataMask();
    data.Add(mParts[i]->DataMask());
    flags |= mParts[i]->GetFlags().GetBits();
  }
  mDataMask = data;
  mFlags = TMaterialFlags(flags);
}
