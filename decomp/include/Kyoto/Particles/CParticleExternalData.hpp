#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "types.h"

class CActorInfoProxy;
class IParticleChar;

// What particles are told by whoever has them, counted by itself.
class CParticleExternalData {
public:
  CParticleExternalData();

  static void intrusive_dec_ref(CParticleExternalData* data);
  static inline void intrusive_add_ref(CParticleExternalData* data) {
    __atomic_add_fetch(&data->mRefCount, 1, __ATOMIC_ACQ_REL);
  }

  // The last variable is a number, not a float: the list that draws them. The name is a guess.
  inline void SetRenderListId(uint id) { __builtin_memcpy(&mVars[7], &id, sizeof(id)); }

  float mVars[8]; // guess
  const CActorInfoProxy* mActorInfoProxy;
  const IParticleChar* mAnimContext;
  int mRefCount;
};
CHECK_SIZEOF(CParticleExternalData, 0x38);
