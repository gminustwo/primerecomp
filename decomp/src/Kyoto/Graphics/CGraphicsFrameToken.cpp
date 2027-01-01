#include "Kyoto/Graphics/CGraphicsFrameToken.hpp"

CGraphicsFrameToken::CGraphicsFrameToken()
: mStatus(kS_Finished), mEvent(CSynchronizationEvent::kS_Signaled, CSynchronizationEvent::kM_Automatic) {}

CGraphicsFrameToken::~CGraphicsFrameToken() {}

void CGraphicsFrameToken::SetRunning() { __atomic_store_n(&mStatus, kS_Running, __ATOMIC_RELEASE); }

void CGraphicsFrameToken::SetFinished() {
  __atomic_store_n(&mStatus, kS_Finished, __ATOMIC_RELEASE);
  mEvent.Signal();
}

void CGraphicsFrameToken::WaitUntilFinished() {
  while (__atomic_load_n(&mStatus, __ATOMIC_ACQUIRE) != kS_Finished) {
    mEvent.Wait();
  }
}
