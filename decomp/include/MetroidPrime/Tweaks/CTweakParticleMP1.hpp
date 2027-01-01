#pragma once

#include "Kyoto/TOneStatic.hpp"
#include "MetroidPrime/Tweaks/ITweakObjectMP1.hpp"
#include "rstl/string.hpp"

struct SLdrTwk_Particle_MP1Typedef;

class CTweakParticleMP1 : public ITweakObjectMP1, public TOneStatic< CTweakParticleMP1 > {
public:
  CTweakParticleMP1(const SLdrTwk_Particle_MP1Typedef& from);

  const rstl::string& GetParticlePak() const;
  const rstl::string& GetPrimaryFx() const;
  const rstl::string& GetSecondaryFx() const;

private:
  rstl::string mParticlePak; // the GameCube game's particle, powerBeam and genThrust
  rstl::string mPrimaryFx;
  rstl::string mSecondaryFx;
};
CHECK_SIZEOF(CTweakParticleMP1, 0x50);

extern CTweakParticleMP1* gpTweakParticle;
