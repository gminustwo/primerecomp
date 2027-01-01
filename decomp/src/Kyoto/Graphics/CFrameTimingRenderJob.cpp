#include "Kyoto/Graphics/CFrameTimingRenderJob.hpp"

#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"

CFrameTimingRenderJob::CFrameTimingRenderJob() : mWatch(CStopwatch::Now()) {}

CFrameTimingRenderJob::~CFrameTimingRenderJob() {}

CRenderJobMsg CFrameTimingRenderJob::MakeStartTimingMessage() {
  return CRenderJobMsg(kM_Start, rstl::rc_ptr< IRenderJobMsgData >());
}

CRenderJobMsg CFrameTimingRenderJob::MakeStopTimingMessage(const rstl::ncrc_ptr< STimingData >& data) {
  return TStopMsg::Build(data);
}

void CFrameTimingRenderJob::HandleMsg(CRenderManager&, const CRenderJobMsg& msg) {
  CGraphicsDeviceContext& context = CGraphicsServerDevice::DefaultContext();
  switch (msg.GetMsg()) {
  case kM_Start:
    mTimer.UpdateTimers(context);
    mTimer.StartTiming(context);
    mWatch.Reset();
    break;
  case kM_Stop: {
    mTimer.StopTiming(context);
    const float seconds = CStopwatch::ToSeconds(CStopwatch::Now() - mWatch.GetStart());
    const rstl::ncrc_ptr< STimingData > data = TStopMsg::Get(msg);
    if (data) {
      data->mLock.Lock();
      data->mGPU.mFrameTimeMS = mTimer.GetAverageTime(0.f);
      data->mGPU.x4_ = mTimer.GetFrame();
      data->mGPU.x0_ = mTimer.GetLastFrame();
      data->mGPU.mLastUpdatedFrameTimeMS = mTimer.GetLastTime();
      data->mCPUTime = seconds;
      data->mLock.Unlock();
    }
    break;
  }
  default:
    break;
  }
}

void CFrameTimingRenderJob::Execute(CRenderManager&, CScene*) {}
