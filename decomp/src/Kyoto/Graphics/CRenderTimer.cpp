#include "Kyoto/Graphics/CRenderTimer.hpp"

#include "Kyoto/Graphics/CGraphicsTokenFactory.hpp"
#include "Kyoto/Graphics/NGraphicsPerf.hpp"

namespace NRenderUtil {

CRenderTimer::CRenderTimer() : mInitialized(false), mTimes(), mFrame(0), mLastFrame(0), mLastTime(0.0f) { mTimes.clear(); }

void CRenderTimer::StartTiming(CGraphicsDeviceContext& context) {
  if (!mInitialized) {
    Initialize();
  }
  mCurrent = rstl::move(mFree.back());
  mFree.pop_back();
  mCurrent->mProfile->Begin(context);
  mCurrent->mFrame = mFrame;
}

void CRenderTimer::Initialize() {
  for (int i = 0; i < kFrames; ++i) {
    rstl::ncrc_ptr< NGraphicsPerf::CGraphicsProfile > profile = CGraphicsTokenFactory::BuildProfileToken();
    profile->SetMetricMask(NGraphicsPerf::TMetricMask(1ul << NGraphicsPerf::kM_GpuTime));
    mFree.push_back(rstl::make_ncrc_ptr< SFrameTimerInfo >(rstl::move(profile)));
  }
  mInitialized = true;
}

void CRenderTimer::StopTiming(CGraphicsDeviceContext& context) {
  mCurrent->mProfile->End(context);
  mPending.emplace_back(rstl::move(mCurrent));
}

void CRenderTimer::UpdateTimers(CGraphicsDeviceContext& context) {
  ++mFrame;
  while (!mPending.empty()) {
    const rstl::ncrc_ptr< SFrameTimerInfo > info = mPending[0];
    if (!info->mProfile->IsComplete(context)) {
      return;
    }
    const float time = NGraphicsPerf::get_gpu_time_in_milliseconds(*info->mProfile);
    mTimes.push_front(time);
    mFree.push_back(info);
    mPending.erase(mPending.begin(), mPending.begin() + 1);
    mLastFrame = info->mFrame;
    mLastTime = time;
  }
}

float CRenderTimer::GetAverageTime(float unknown) const {
  if (mTimes.empty()) {
    return unknown;
  }
  const auto begin = mTimes.begin();
  const auto end = mTimes.end();
  auto time = begin;
  float sum = *time;
  for (++time; time != end; ++time) {
    sum += *time;
  }
  return sum / float(end - begin);
}

CRenderTimer::SFrameTimerInfo::SFrameTimerInfo(rstl::ncrc_ptr< NGraphicsPerf::CGraphicsProfile >&& profile)
: mProfile(rstl::move(profile)), mFrame(0) {}

} // namespace NRenderUtil
