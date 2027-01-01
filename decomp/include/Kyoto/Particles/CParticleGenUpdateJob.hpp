#pragma once

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Threads/CJob.hpp"
#include "rstl/TSignal.hpp"
#include "types.h"

class CParticleGen;

// An effect that waits for a job to advance it. The names of the fields are guesses.
class CParticleGenUpdateJobData {
public:
  typedef TFunctorR< void, const CParticleGenUpdateJobData& > TDoneCallback;

  CParticleGenUpdateJobData();
  CParticleGenUpdateJobData(CParticleGen* gen, double dt, const NParticle::TUpdateFlags& flags, TDoneCallback done);

  // The game inlines these; the names are guesses.
  inline CParticleGen* GetGen() const { return mGen; }
  inline double GetDt() const { return mDt; }
  inline const NParticle::TUpdateFlags& GetFlags() const { return mFlags; }
  inline void CallDone() const {
    if (mDone) {
      mDone(*this);
    }
  }

private:
  double mDt;
  CParticleGen* mGen;
  NParticle::TUpdateFlags mFlags;
  TDoneCallback mDone;
};
CHECK_SIZEOF(CParticleGenUpdateJobData, 0x38);

// Takes effects that wait and advances them, up to ten each time it runs.
class CParticleGenUpdateJob : public NJobSystem::CJob {
public:
  CParticleGenUpdateJob();
  ~CParticleGenUpdateJob() override {}
  NJobSystem::EJobResult PerformJob() override;

  // The game inlines these; the names are guesses.
  inline bool IsIdle() const { return __atomic_load_n(&mState, __ATOMIC_ACQUIRE) == kS_Idle; }
  inline void SetQueued() { __atomic_store_n(&mState, int(kS_Queued), __ATOMIC_RELEASE); }

private:
  enum EState { kS_Queued, kS_Running, kS_Idle }; // names are guesses

  int mState;
};
CHECK_SIZEOF(CParticleGenUpdateJob, 0x40);
