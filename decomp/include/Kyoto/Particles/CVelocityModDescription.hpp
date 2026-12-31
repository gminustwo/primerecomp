#pragma once

#include "Kyoto/Particles/IElement.hpp"
#include "types.h"

class CBuildContext;
class CParticleVelocity;

// What changes the speed of a particle, one after another. The names of the members are guesses.
class CVelocityModDescription : public IElement {
public:
  enum { kMaxModifiers = 4 };

  CVelocityModDescription();
  ~CVelocityModDescription() override;

  void Clear() override;
  void GatherInputs() override;
  bool SwapInput(IElement* from, IElement* to) override;
  void FinalizeRef(CBuildContext& ctx) override;

  void Fixup(); // closes the gaps
  CParticleVelocity* BuildInfo(CBuildContext& ctx) const;

  int x18_;
  IElement* mModifiers[kMaxModifiers];
  uchar mSpaces[kMaxModifiers]; // what each of them works in. 0: the particle's own
  int mCount;
  bool mIsEnabled : 1;
  bool x48_1_ : 1;
};
CHECK_SIZEOF(CVelocityModDescription, 0x50);
