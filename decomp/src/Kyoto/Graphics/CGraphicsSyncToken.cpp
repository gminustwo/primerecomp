#include "Kyoto/Graphics/CGraphicsSyncToken.hpp"

#include "Kyoto/Threads/CThread.hpp"

CGraphicsSyncToken::CGraphicsSyncToken() : mStatus(kS_Pending) {}

void CGraphicsSyncToken::SetStatus(EStatus status) { __atomic_exchange_n(&mStatus, status, __ATOMIC_SEQ_CST); }

void CGraphicsSyncToken::WaitUntilHandled() const {
  while (mStatus != kS_Handled) {
    CThread::YieldCurrentThread();
  }
}
