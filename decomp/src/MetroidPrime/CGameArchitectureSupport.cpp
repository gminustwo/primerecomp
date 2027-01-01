#include "MetroidPrime/CGameArchitectureSupport.hpp"

#include "Kyoto/Graphics/CSceneNodeProxyGraveyard.hpp"
#include "Kyoto/Input/IController.hpp"
#include "MetroidPrime/CGameStartupIOWin.hpp"
#include "Reprimed.hpp"

static const float skTimeStep = 1.f / 60.f;
static const float skAreaLoadTime = 0.0005f;
static const float skFrameTime = 0.014f; // what is left of it goes to loading

CGameArchitectureSupport::CGameArchitectureSupport(COsContext& context,
                                                   const rstl::ncrc_ptr< CGameGlobalObjects >& globals)
: mFrameWatch(CStopwatch::Now())
, mInput(context)
, mFrame(0)
, mSimulationTicks(0)
, mTimeToSimulate(0.f)
, mFrameBegin(rstl::make_ncrc_ptr< CArchMsgParmInt32 >(0))
, mBeginSimulationTick(rstl::make_ncrc_ptr< CArchMsgParmBeginSimulationTick >(1.f))
, mTimerTick(rstl::make_ncrc_ptr< CArchMsgParmTimerTick >(1.f, CArchMsgParmTimerTick::ETimerTickSource(0),
                                                           CArchMsgParmTimerTick::kLTC_Yes))
, mUpdateAreaLoadState(rstl::make_ncrc_ptr< CArchMsgParmExtraProcessingTick >(1.f))
, mExtraProcessingTick(rstl::make_ncrc_ptr< CArchMsgParmExtraProcessingTick >(1.f))
, mUpdateRenderState(rstl::make_ncrc_ptr< CArchMsgParmReal32 >(1.f))
, mFrameEnd(rstl::make_ncrc_ptr< CArchMsgParmInt32 >(0))
, mShutdown(false) {
  mIOWins.AddIOWin(rstl::make_ncrc_ptr< CGameStartupIOWin >(context, globals), IOWinPriorities::EIOWinMsgPriority(8),
                   IOWinPriorities::EIOWinDrawPriority(0x12));
  NSceneNodeProxy::CSceneNodeProxyGraveyard::AddRef();
}

CGameArchitectureSupport::~CGameArchitectureSupport() {
  mIOWins.RemoveAllIOWins();
  NSceneNodeProxy::CSceneNodeProxyGraveyard::DecRef();
}

float CGameArchitectureSupport::GetSimulationTimeStep() { return PORT_TIME_STEP; }

float CGameArchitectureSupport::GetTotalSimulationTimeStep() { return PORT_TIME_STEP; }

float CGameArchitectureSupport::GetFramesPerSecond() { return 60.f; }

void CGameArchitectureSupport::Update(float* seconds) {
  const float elapsed = CStopwatch::ToSeconds(CStopwatch::Now() - mFrameWatch.GetStart());
  mFrameWatch.Reset();
#ifdef REPRIMED
  mTimeToSimulate = reprimed_frame_time(elapsed, mTimeToSimulate);
#else
  // The game would rather run slower than do several steps in a frame.
  mTimeToSimulate += skTimeStep - elapsed >= 0.f ? elapsed : skTimeStep;
#endif
  mIOWins.ClearFrameData();
  *mFrameBegin = CArchMsgParmInt32(mFrame);
  mQueue.Push(NArchMsg::CreateMsg_FrameBegin(mFrameBegin));

  float simulated = 0.f;
  float left;
  float step = skTimeStep;
  do {
    const CStopwatch unused(CStopwatch::Now());
#ifdef REPRIMED
    step = reprimed_begin_tick();
#endif
    left = mTimeToSimulate - step;
    if (!(left + step >= 0.f)) {
      left = -step;
    }
    *mBeginSimulationTick = CArchMsgParmBeginSimulationTick(step);
    mQueue.Push(NArchMsg::CreateMsg_BeginSimulationTick(mBeginSimulationTick));
    mIOWins.PumpMessages(mQueue);
    mInput.Update(step, mQueue);
    mIOWins.PumpMessages(mQueue);
    *mTimerTick = CArchMsgParmTimerTick(step, CArchMsgParmTimerTick::ETimerTickSource(0),
                                        left < step ? CArchMsgParmTimerTick::kLTC_Yes
                                                          : CArchMsgParmTimerTick::kLTC_No);
    mQueue.Push(NArchMsg::CreateMsg_TimerTick(mTimerTick));
    mIOWins.PumpMessages(mQueue);
    *mUpdateAreaLoadState = CArchMsgParmExtraProcessingTick(skAreaLoadTime);
    mQueue.Push(NArchMsg::CreateMsg_UpdateAreaLoadState(mUpdateAreaLoadState));
    mIOWins.PumpMessages(mQueue);
    mQueue.Push(NArchMsg::CreateMsg_EndSimulationTick());
    mIOWins.PumpMessages(mQueue);
    mInput.UpdateVibration();
    NSceneNodeProxy::CSceneNodeProxyGraveyard::QueueGraveyardProcessingJob();
    simulated += step;
    ++mSimulationTicks;
    mTimeToSimulate = left;
  } while (!(left < step));

  *mUpdateRenderState = CArchMsgParmReal32(simulated);
  mQueue.Push(NArchMsg::CreateMsg_UpdateRenderState(mUpdateRenderState));
  mIOWins.PumpMessages(mQueue);

  CStopwatch watch(mFrameWatch);
  const float used = CStopwatch::ToSeconds(CStopwatch::Now() - watch.GetStart());
  if (used < skFrameTime) {
    *mExtraProcessingTick = CArchMsgParmExtraProcessingTick(used, skFrameTime - used, watch);
    mQueue.Push(NArchMsg::CreateMsg_ExtraProcessingTick(mExtraProcessingTick));
    mIOWins.PumpMessages(mQueue);
  }
  const float usedNow = CStopwatch::ToSeconds(CStopwatch::Now() - watch.GetStart());
  if (usedNow < skFrameTime) {
    NSceneNodeProxy::CSceneNodeProxyGraveyard::ProcessGraveyard(skFrameTime - usedNow);
  }
  if (seconds != nullptr) {
    *seconds = CStopwatch::ToSeconds(CStopwatch::Now() - mFrameWatch.GetStart());
  }
}

void CGameArchitectureSupport::SendFrameEnd() {
  *mFrameEnd = CArchMsgParmInt32(mFrame);
  mQueue.Push(NArchMsg::CreateMsg_FrameEnd(mFrameEnd));
  mIOWins.PumpMessages(mQueue);
  ++mFrame;
}

void CGameArchitectureSupport::PrepareForShutdown() {
  mShutdown = true;
  mQueue.Push(NArchMsg::CreateMsg_PrepareForShutdown());
  mIOWins.PumpMessages(mQueue);
}

bool CGameArchitectureSupport::IsReadyToQuit() const { return mShutdown && mIOWins.IsEmpty() && mQueue.IsEmpty(); }

bool CGameArchitectureSupport::NeedsReset() const { return !mShutdown && mIOWins.IsEmpty(); }

bool CGameArchitectureSupport::DoesDrawCoverScreen(const CGameDrawState& state) const {
  return mIOWins.DoesDrawCoverScreen(state);
}

bool CGameArchitectureSupport::RequiresDraw(const CGameDrawState& state) const { return mIOWins.RequiresDraw(state); }

void CGameArchitectureSupport::Draw(const CGameDrawState& state) const { mIOWins.Draw(state); }
