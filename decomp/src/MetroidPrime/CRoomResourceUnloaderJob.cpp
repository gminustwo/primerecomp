#include "MetroidPrime/CGameAreaUnloader.hpp"
#include "MetroidPrime/CLoadUnitManager.hpp"

CRoomResourceUnloaderContext::CRoomResourceUnloaderContext(CLoadUnitManager& loadUnits)
: mRunning(false), mLoadUnits(loadUnits), mSeconds(0.003f) {}

CRoomResourceUnloaderContext::~CRoomResourceUnloaderContext() {}

CRoomResourceUnloaderJob::CRoomResourceUnloaderJob(CRoomResourceUnloaderContext* context)
: CJob(NJobSystem::EJobClass(2), 0, 0), mContext(context) {}

NJobSystem::EJobResult CRoomResourceUnloaderJob::PerformJob() {
  PerformJobForState();
  return ShouldResetAndRequeueAfterRun() ? NJobSystem::kJR_ResetAndAgain : NJobSystem::kJR_Done;
}

NJobSystem::EJobResult CRoomResourceUnloaderJob::PerformJobForState() {
  if (mContext->mRunning != true || ClearLoadUnitTokens(mContext->mSeconds)) {
    mContext->mRunning = false;
  }
  return NJobSystem::kJR_Done;
}

bool CRoomResourceUnloaderJob::ShouldResetAndRequeueAfterRun() const { return mContext->mRunning == true; }

bool CRoomResourceUnloaderJob::ClearLoadUnitTokens(float seconds) { return mContext->mLoadUnits.DumpTokenList(seconds); }
