#pragma once

#include "Kyoto/CObjectId.hpp"
#include "types.h"

namespace NBakedLighting {

// What a file of a reflection probe says. The names of the fields are guesses.
class CReflectionProbeData {
public:
  CReflectionProbeData(const CObjectId& texture, float intensity);
  ~CReflectionProbeData();

  const CObjectId& GetTextureId() const;
  float GetIntensity() const;

private:
  CObjectId mTexture;
  float mIntensity;
};

} // namespace NBakedLighting
