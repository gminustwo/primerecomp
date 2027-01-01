#include "MetroidPrime/CStateManagerUnloader.hpp"

#include "MetroidPrime/CStateManager.hpp"

CStateManagerUnloader::CStateManagerUnloader(const TStateManagers& mgrs)
: mStateManagers(mgrs), mPhase(kP_Initialize) {}

CStateManagerUnloader::~CStateManagerUnloader() {}

void CStateManagerUnloader::TickShutdown(float dt) {
  bool done = true;
  switch (mPhase) {
  case kP_Initialize:
    // One that isn't ready yet can't be ended.
    for (rstl::strong_ptr< CStateManager >& mgr : mStateManagers) {
      if (mgr.get() != nullptr && mgr->GetInitPhase() != CStateManager::kIP_Done) {
        done &= mgr->InitializeState();
      }
    }
    break;
  case kP_AutoSave:
    for (rstl::strong_ptr< CStateManager >& mgr : mStateManagers) {
      if (mgr.get() != nullptr && mgr->IsAutoSaving()) {
        mgr->UpdateAutoSave(dt);
        done = false;
      }
    }
    break;
  case kP_Shutdown:
    for (rstl::strong_ptr< CStateManager >& mgr : mStateManagers) {
      if (mgr.get() != nullptr) {
        done &= mgr->ShutdownState();
      }
    }
    break;
  case kP_Unload:
    for (rstl::strong_ptr< CStateManager >& mgr : mStateManagers) {
      if (mgr.get() != nullptr) {
        done &= !mgr->ObjectManager().UpdateUnloadtimeProcessQueue(*mgr, dt);
      }
    }
    if (done) {
      for (rstl::strong_ptr< CStateManager >& mgr : mStateManagers) {
        mgr = rstl::strong_ptr< CStateManager >();
      }
    }
    break;
  default:
    return;
  }
  if (done) {
    mPhase = EPhase(mPhase + 1);
  }
}
