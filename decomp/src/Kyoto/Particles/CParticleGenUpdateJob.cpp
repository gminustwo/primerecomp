#include "Kyoto/Particles/CParticleGenUpdateJob.hpp"

#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticleResourceRef.hpp"

CParticleGenUpdateJobData::CParticleGenUpdateJobData() : mDt(0.0), mGen(nullptr), mDone() {}

CParticleGenUpdateJobData::CParticleGenUpdateJobData(CParticleGen* gen, double dt, const NParticle::TUpdateFlags& flags,
                                                     TDoneCallback done)
: mDt(dt), mGen(gen), mFlags(flags), mDone(done) {}

CParticleGenUpdateJob::CParticleGenUpdateJob() : CJob(NJobSystem::EJobClass(2), 0, 0), mState(kS_Idle) {}

NJobSystem::EJobResult CParticleGenUpdateJob::PerformJob() {
  PerformReset();
  __atomic_store_n(&mState, int(kS_Running), __ATOMIC_RELEASE);
  CParticleGenUpdateJobData data;
  for (int i = 0; i < 10; ++i) {
    if (!CParticleResourceRef::PopParticleUpdateJobData(data)) {
      __atomic_store_n(&mState, int(i == 0 ? kS_Idle : kS_Running), __ATOMIC_RELEASE);
      break;
    }
    data.GetGen()->Update(data.GetDt(), data.GetFlags());
    CParticleResourceRef::NotifyParticleUpdateJobFinished();
    data.CallDone();
  }
  return __atomic_load_n(&mState, __ATOMIC_ACQUIRE) == kS_Running ? NJobSystem::kJR_Again : NJobSystem::kJR_Done;
}
