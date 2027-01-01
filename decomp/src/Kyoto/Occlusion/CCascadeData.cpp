#include "Kyoto/Occlusion/CCascadeData.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Math/CTransform4f.hpp"

namespace NOcclusion {

CCascadeData::CCascadeData() : mCount(0), mTransforms(int(kMaxCascades)) {
  mPointers.resize_uninitialized(kMaxCascades);
  for (ulong i = 0; i < kMaxCascades; ++i) {
    mTransforms[i].reset(NEW CTransform4f(CTransform4f::skIdentity));
    mPointers[i] = mTransforms[i].get();
  }
}

CCascadeData::~CCascadeData() {}

void CCascadeData::Initialize(const rstl::vector< CTransform4f >& transforms,
                              const rstl::vector< SProjectionState >& projections, const CVector3f& cameraPosition) {
  mCount = transforms.size();
}

bool CCascadeData::IsValid() const { return mCount > 0; }

void CCascadeData::SetCount(int count) { mCount = count < kMaxCascades ? count : int(kMaxCascades); }

int CCascadeData::GetCount() const { return mCount; }

const CTransform4f* const* CCascadeData::Data() const { return mCount == 0 ? nullptr : mPointers.data(); }

} // namespace NOcclusion
