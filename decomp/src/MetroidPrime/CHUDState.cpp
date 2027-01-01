#include "MetroidPrime/CHUDState.hpp"

#include "Kyoto/Graphics/CSimpleGeomSceneNodeProxy.hpp"

namespace NGameInstanceState {

CHUDState::CHUDState()
: mNormalizedToWorld(CTransform4f::skIdentity)
, mFlippedNormalizedToWorld(CTransform4f::skIdentity)
, mScreenShotReleaseRequested(false)
, mScreenShotReady(false)
, mScreenShotError(false)
, mScreenShotWaiting(false)
, mSuppressors(1) {}

CHUDState::~CHUDState() {}

bool CHUDState::RequestPreUIScreenShotCapture(const CStateManager&,
                                              const rstl::ncrc_ptr< CSimpleGeomSceneNodeCreateData >& data) {
  if (mScreenShotRequest.get() != nullptr) {
    return false;
  }
  mScreenShotRequest = data;
  return true;
}

bool CHUDState::ConsumePreUIScreenShotRequest(const CStateManager&,
                                              rstl::ncrc_ptr< CSimpleGeomSceneNodeCreateData >& data) {
  data = mScreenShotRequest;
  mScreenShotRequest.reset();
  return data.get() != nullptr;
}

void CHUDState::RequestScreenShotRelease(const CStateManager&) { mScreenShotReleaseRequested = true; }

bool CHUDState::ConsumeScreenShotReleaseRequest(const CStateManager&) {
  const bool requested = mScreenShotReleaseRequested;
  mScreenShotReleaseRequested = false;
  return requested;
}

void CHUDState::SetIsScreenShotReady(const CStateManager&, bool ready) { mScreenShotReady = ready; }

void CHUDState::SetIsScreenShotError(const CStateManager&, bool error) { mScreenShotError = error; }

void CHUDState::SetIsScreenShotWaiting(const CStateManager&, bool waiting) { mScreenShotWaiting = waiting; }

void CPauseState::SetShouldDraw(const CStateManager&, bool draw) { mShouldDraw = draw; }

void CPauseState::ReleasePause() {
  if (mPauses > 0) {
    --mPauses;
  }
}

} // namespace NGameInstanceState
