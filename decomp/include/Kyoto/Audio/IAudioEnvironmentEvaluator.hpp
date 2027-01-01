#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CAudioEmitterData;

// How a game's rooms change what is heard of a sound. The names of the functions are guesses.
class IAudioEnvironmentEvaluator {
public:
  virtual ~IAudioEnvironmentEvaluator() {}
  virtual float GetAreaFactor(const CObjectId& area,
                              const rstl::optional_object< CVector3f >& position) = 0;
  virtual float GetObstruction(const CVector3f& position) = 0;
  virtual void UpdateEmitter(CAudioEmitterData& emitter) = 0;
};
