#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Particles/CParticlePooledArray.hpp"
#include "types.h"

class CAddVarSystem;
class CComponentDescription;

namespace NEvaluator {
class CVarContext;
}

// The variables of an effect that another one has started.
class CComponentInstance {
public:
  CComponentInstance(const CComponentDescription& description, NEvaluator::CVarContext& ctx);
  virtual ~CComponentInstance();

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(15), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

  void Update(NEvaluator::CVarContext& ctx);
  void HACK_ForceUpdate(NEvaluator::CVarContext& ctx);

  // The names of these two are guesses.
  inline const CComponentDescription& GetDescription() const { return mDescription; }
  inline float* GetVars() const { return mVars.get(); }

private:
  const CComponentDescription& mDescription;
  TParticlePooledBuffer< float > mVars;
  int mFrame;
};
CHECK_SIZEOF(CComponentInstance, 0x28);
