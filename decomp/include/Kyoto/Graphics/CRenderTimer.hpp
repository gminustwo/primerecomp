#pragma once

#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_circular_buffer.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CGraphicsDeviceContext;

namespace NGraphicsPerf {
class CGraphicsProfile;
}

namespace NRenderUtil {

// How long the graphics processor takes for a frame. What it says about one comes a few frames later. The names of the
// fields are guesses.
class CRenderTimer {
public:
  struct SFrameTimerInfo {
    explicit SFrameTimerInfo(rstl::ncrc_ptr< NGraphicsPerf::CGraphicsProfile >&& profile);

    rstl::ncrc_ptr< NGraphicsPerf::CGraphicsProfile > mProfile;
    uint mFrame;
  };
  CHECK_SIZEOF(SFrameTimerInfo, 0x18);

  CRenderTimer();

  void StartTiming(CGraphicsDeviceContext& context);
  void Initialize();
  void StopTiming(CGraphicsDeviceContext& context);
  void UpdateTimers(CGraphicsDeviceContext& context);
  inline bool HasAllTimes() const { return mTimes.size() >= kFrames; } // the name is a guess
  // The names are guesses.
  inline uint GetFrame() const { return mFrame; }
  inline uint GetLastFrame() const { return mLastFrame; }
  inline float GetLastTime() const { return mLastTime; }
  float GetAverageTime(float unknown) const; // that when there is none yet

private:
  static const int kFrames = 3;
  typedef rstl::reserved_vector< rstl::ncrc_ptr< SFrameTimerInfo >, kFrames > TInfos;

  bool mInitialized;
  rstl::reserved_circular_buffer< float, kFrames > mTimes; // in milliseconds, the newest first
  TInfos mFree;
  TInfos mPending;
  rstl::ncrc_ptr< SFrameTimerInfo > mCurrent;
  uint mFrame;
  uint mLastFrame; // the newest one whose time is known
  float mLastTime;
};
CHECK_SIZEOF(CRenderTimer, 0xb8);

} // namespace NRenderUtil
