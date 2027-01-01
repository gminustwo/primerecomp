#include "Kyoto/Graphics/SReflectionProbeBlendEntry.hpp"

SReflectionProbeBlendEntry::SReflectionProbeBlendEntry() : mProbe(nullptr), mWeight(0.f) {}

SReflectionProbeBlendEntry::SReflectionProbeBlendEntry(CReflectionProbe* probe, float weight)
: mProbe(probe), mWeight(weight) {}

SReflectionProbeResolveResult::SReflectionProbeResolveResult() : mTexture(nullptr), x8_(0.f), xc_(1.f), x10_(1.f) {}

SReflectionProbeResolveResult::SReflectionProbeResolveResult(CMaterialTextureData* texture, float a, float b, float c)
: mTexture(texture), x8_(a), xc_(b), x10_(c) {}
