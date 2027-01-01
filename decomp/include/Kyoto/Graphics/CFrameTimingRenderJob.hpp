#pragma once

#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/Graphics/CRenderJobMsg.hpp"
#include "Kyoto/Graphics/CRenderJobProxy.hpp"
#include "Kyoto/Graphics/CRenderTimer.hpp"
#include "Kyoto/Threads/CSpinLock.hpp"
#include "MetroidPrime/SGPUFrameTimingData.hpp"

// Measures how long the graphics thread and the GPU take for what comes between two messages.
class CFrameTimingRenderJob : public IRenderJob {
public:
  // Both threads use it. The names of the fields are guesses.
  struct STimingData {
    inline STimingData() : mLock(0), mCPUTime(0.f) {}

    CSpinLock mLock;
    SGPUFrameTimingData mGPU;
    float mCPUTime; // in seconds
  };

  CFrameTimingRenderJob();
  ~CFrameTimingRenderJob() override;

  static CRenderJobMsg MakeStartTimingMessage();
  static CRenderJobMsg MakeStopTimingMessage(const rstl::ncrc_ptr< STimingData >& data);

  void Execute(CRenderManager& manager, CScene* scene) override;
  void HandleMsg(CRenderManager& manager, const CRenderJobMsg& msg) override;

private:
  enum EMessage { kM_Start, kM_Stop };
  typedef TRenderJobMsg1< kM_Stop, rstl::ncrc_ptr< STimingData >, 'STOP' > TStopMsg;

  NRenderUtil::CRenderTimer mTimer;
  CStopwatch mWatch;
};
CHECK_SIZEOF(CFrameTimingRenderJob::STimingData, 0x1c);
CHECK_SIZEOF(CFrameTimingRenderJob, 0xc8);
