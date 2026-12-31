#pragma once

#include "types.h"

class CMaterialTextureData;
class CReflectionProbe;

// The names of the fields are guesses.
struct SReflectionProbeBlendEntry {
  SReflectionProbeBlendEntry();
  SReflectionProbeBlendEntry(CReflectionProbe* probe, float weight);

  CReflectionProbe* mProbe;
  float mWeight;
};

struct SReflectionProbeResolveResult {
  SReflectionProbeResolveResult();
  SReflectionProbeResolveResult(CMaterialTextureData* texture, float a, float b, float c);

  CMaterialTextureData* mTexture;
  float x8_;
  float xc_;
  float x10_;
};
