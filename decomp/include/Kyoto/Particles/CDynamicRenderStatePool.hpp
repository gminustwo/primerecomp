#pragma once

#include "types.h"

class CParticleDynamicRenderState;

namespace NParticle {

// The pictures' data of one effect. Those that no scene node holds anymore are used again. The names of the members
// are guesses.
class CDynamicRenderStatePool {
public:
  CDynamicRenderStatePool();
  ~CDynamicRenderStatePool();

  void IncreaseCapacity(int capacity);
  void push_back_non_atomic(CParticleDynamicRenderState* state);
  CParticleDynamicRenderState* FindAvail(); // null if all are in use

private:
  CParticleDynamicRenderState** mStates; // mLocal, or its own memory
  short mCount;
  short mCapacity;
  CParticleDynamicRenderState* mLocal[4];
};
CHECK_SIZEOF(CDynamicRenderStatePool, 0x30);

} // namespace NParticle
