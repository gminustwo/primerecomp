#include "MetroidPrime/Tweaks/CTweakParticleMP1.hpp"

#include "MetroidPrime/ScriptLoader/SLdrTwk_Particle_MP1Typedef.hpp"

CTweakParticleMP1::CTweakParticleMP1(const SLdrTwk_Particle_MP1Typedef& from)
: mParticlePak(from.mParticlePak), mPrimaryFx(from.mPrimaryFx), mSecondaryFx(from.mSecondaryFx) {}

const rstl::string& CTweakParticleMP1::GetParticlePak() const { return mParticlePak; }

const rstl::string& CTweakParticleMP1::GetPrimaryFx() const { return mPrimaryFx; }

const rstl::string& CTweakParticleMP1::GetSecondaryFx() const { return mSecondaryFx; }
