#pragma once

#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/TOneStatic.hpp"
#include "MetroidPrime/CArchitectureMessage.hpp"
#include "MetroidPrime/CIOWinManager.hpp"
#include "MetroidPrime/CInputGenerator.hpp"
#include "MetroidPrime/NArchMsg.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CGameDrawState;
class CGameGlobalObjects;
class COsContext;

// The windows of the game and the messages that keep them going, frame by frame. A new one is made when the game starts
// over. The names of the fields are guesses.
class CGameArchitectureSupport : public TOneStatic< CGameArchitectureSupport > {
public:
  CGameArchitectureSupport(COsContext& context, const rstl::ncrc_ptr< CGameGlobalObjects >& globals);
  ~CGameArchitectureSupport();

  static float GetSimulationTimeStep();
  static float GetTotalSimulationTimeStep();
  static float GetFramesPerSecond();

  void Update(float* seconds); // gets how long it took, if it isn't null
  void SendFrameEnd();
  void PrepareForShutdown();
  bool IsReadyToQuit() const;
  bool NeedsReset() const; // every window has gone, but not to quit

  bool DoesDrawCoverScreen(const CGameDrawState& state) const;
  bool RequiresDraw(const CGameDrawState& state) const;
  void Draw(const CGameDrawState& state) const;

private:
  CArchitectureQueue mQueue;
  CStopwatch mFrameWatch;
  CInputGenerator mInput;
  CIOWinManager mIOWins;
  int mFrame;
  int mSimulationTicks;
  float mTimeToSimulate;
  // The messages of every frame use these again.
  rstl::ncrc_ptr< CArchMsgParmInt32 > mFrameBegin;
  rstl::ncrc_ptr< CArchMsgParmBeginSimulationTick > mBeginSimulationTick;
  rstl::ncrc_ptr< CArchMsgParmTimerTick > mTimerTick;
  rstl::ncrc_ptr< CArchMsgParmExtraProcessingTick > mUpdateAreaLoadState;
  rstl::ncrc_ptr< CArchMsgParmExtraProcessingTick > mExtraProcessingTick;
  rstl::ncrc_ptr< CArchMsgParmReal32 > mUpdateRenderState;
  rstl::ncrc_ptr< CArchMsgParmInt32 > mFrameEnd;
  bool mShutdown;
};
CHECK_SIZEOF(CGameArchitectureSupport, 0x120);
