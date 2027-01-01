#include "MetroidPrime/CDyingParticleManager.hpp"

void CDyingParticleManager::UpdateParticles(float dt, NParticle::TUpdateFlags flags) {
  for (rstl::vector< rstl::single_ptr< CParticleGen > >::iterator it = mParticles.begin(); it != mParticles.end();) {
    if ((*it)->IsSystemDeletable()) {
      if (it != mParticles.end()) {
        *it = rstl::move(mParticles.back()); // the last one takes its place
        mParticles.pop_back();
      }
    } else {
      (*it)->Update(double(dt), flags);
      ++it;
    }
  }
}

void CDyingParticleManager::Clear() { mParticles.clear(); }

CDyingParticleManager::CDyingParticleManager() { mParticles.reserve(64); }

CDyingParticleManager::~CDyingParticleManager() {}

void CDyingParticleManager::TakeOwnership(rstl::single_ptr< CParticleGen >& gen) {
  if (ulong(long(mParticles.size() + 1)) > ulong(long(mParticles.capacity()))) {
    mParticles.reserve(ulong(long(mParticles.capacity())) + 16);
  }
  mParticles.push_back(rstl::move(gen));
}
