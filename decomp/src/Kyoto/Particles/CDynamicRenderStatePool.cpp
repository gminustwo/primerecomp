#include "Kyoto/Particles/CDynamicRenderStatePool.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Particles/CParticleDynamicRenderState.hpp"

namespace NParticle {

CDynamicRenderStatePool::CDynamicRenderStatePool() : mStates(mLocal), mCount(0), mCapacity(4), mLocal() {}

CDynamicRenderStatePool::~CDynamicRenderStatePool() {
  for (int i = 0; i < mCount; ++i) {
    CParticleDynamicRenderState::intrusive_dec_ref(mStates[i]);
  }
  if (mStates != mLocal) {
    delete[] mStates;
    mStates = mLocal;
  }
}

void CDynamicRenderStatePool::IncreaseCapacity(int capacity) {
  const int more = mCapacity + 4;
  mCapacity = short(more < capacity ? capacity : more);
  CParticleDynamicRenderState** const old = mStates;
  mStates = static_cast< CParticleDynamicRenderState** >(
      CMemory::Alloc(mCapacity * sizeof(CParticleDynamicRenderState*), IAllocator::kHI_None,
                     IAllocator::kSC_Default, 8, "NA", "CParticleDynamicRenderState *"));
  for (int i = 0; i < mCount; ++i) {
    mStates[i] = old[i];
  }
  if (old != mLocal) {
    delete[] old;
  }
}

void CDynamicRenderStatePool::push_back_non_atomic(CParticleDynamicRenderState* state) {
  if (mCount >= mCapacity) {
    IncreaseCapacity(mCount + 1);
  }
  ++state->mRefCount;
  mStates[mCount] = state;
  ++mCount;
}

CParticleDynamicRenderState* CDynamicRenderStatePool::FindAvail() {
  for (int i = 0; i < mCount; ++i) {
    CParticleDynamicRenderState* const state = mStates[i];
    if (state->mRefCount == 1) {
      for (; i < mCount - 1; ++i) {
        mStates[i] = mStates[i + 1];
      }
      mStates[i] = state;
      return state;
    }
  }
  return nullptr;
}

} // namespace NParticle
