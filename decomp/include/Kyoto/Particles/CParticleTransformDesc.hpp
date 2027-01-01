#pragma once

#include "Kyoto/Particles/CParticleDescription.hpp"
#include "types.h"

// An effect that is only a place for others.
class CParticleTransformDesc : public CParticleDescription {
public:
  CParticleTransformDesc();
  ~CParticleTransformDesc() override;
  bool Compile(CBuildContext& ctx) override;

  static uint ResType();
};
CHECK_SIZEOF(CParticleTransformDesc, 0xf8);
