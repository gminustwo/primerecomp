#pragma once

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Particles/CParticleGenUpdateJob.hpp"
#include "rstl/TSignal.hpp"
#include "types.h"

class CComponentInstance;
class CParticleGen;
class CToken;

// Particle effects can advance in jobs of their own. Only what others use.
class CParticleResourceRef {
public:
  CParticleResourceRef();
  ~CParticleResourceRef();

  static CToken* GetCustomTransformToken(); // null while nobody holds a reference
  static void EnableUpdateJobs(bool enable);
  static void EnableDuplicateGraveyardEntryDetection(bool enable);
  static void PermanentlyDisableUpdateJobs();
  // An ICollisionFilter for the rays that particles cast, and what deletes it.
  static void* GetRayCastEvalCollisionFilter();
  static void SetRayCastEvalCollisionFilter(void* filter, void (*destroy)(void* filter));
  static void AddParticleEffectToGraveyard(CParticleGen* gen);
  static void AddParticleSpawnEventInstanceToGraveyard(CComponentInstance* component);
  static void
  QueueParticleUpdateJobData(CParticleGen* gen, double dt, const NParticle::TUpdateFlags& flags,
                             const TFunctorR< void, const CParticleGenUpdateJobData& >& done);
  static void QueueParticleUpdateJobData(CParticleGen* gen, double dt, const NParticle::TUpdateFlags& flags);
  static bool PopParticleUpdateJobData(CParticleGenUpdateJobData& data);
  static void NotifyParticleUpdateJobFinished();
  static void ProcessAllParticleUpdateJobs();
  static void UpdateParticleGraveyard();
};
