#include "Kyoto/Particles/CParticleExternalData.hpp"

CParticleExternalData::CParticleExternalData()
: mVars{}, mActorInfoProxy(nullptr), mAnimContext(nullptr), mRefCount(0) {}

void CParticleExternalData::intrusive_dec_ref(CParticleExternalData* data) {
  if (__atomic_sub_fetch(&data->mRefCount, 1, __ATOMIC_ACQ_REL) <= 0 && data != nullptr) {
    CMemoryPooled::FreePooled(data);
  }
}
