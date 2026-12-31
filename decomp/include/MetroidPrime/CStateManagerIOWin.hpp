#pragma once

#include "MetroidPrime/CGameStateManager.hpp"
#include "MetroidPrime/CIOWin.hpp"
#include "MetroidPrime/NArchMsg.hpp"
#include "MetroidPrime/NGameFlow.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/shared_ptr.hpp"
#include "types.h"

class CGameState;
class CStateManager;

// A window with a world of its own: hands each message to a function.
class CStateManagerIOWin : public CIOWin {
public:
  CStateManagerIOWin(const rstl::string& name, const rstl::ncrc_ptr< CGameStateManager >& gameState,
                     const rstl::strong_ptr< CStateManager >& mgr, EMessageResult defaultResult);
  ~CStateManagerIOWin() override;

  EMessageResult OnMessage(const CArchitectureMessage& message, CArchitectureQueue& queue,
                           CIOWinUtils& utils) override;
  virtual EMessageResult GetDefaultMessageResult() const;
  virtual EMessageResult FrameBegin(CArchitectureQueue& queue);
  virtual EMessageResult BeginSimulationTick(const CArchMsgParmBeginSimulationTick& tick, CArchitectureQueue& queue);
  virtual EMessageResult UserInput(const CArchMsgParmUserInput& input, CArchitectureQueue& queue);
  virtual EMessageResult TimerTick(const CArchMsgParmTimerTick& tick, CArchitectureQueue& queue);
  virtual EMessageResult PausedTimerTick(const CArchMsgParmTimerTick& tick, CArchitectureQueue& queue);
  virtual EMessageResult FrontEndTimerTick(const CArchMsgParmTimerTick& tick, CArchitectureQueue& queue);
  virtual EMessageResult EndSimulationTick(CArchitectureQueue& queue);
  virtual EMessageResult UpdateRenderState(float dt, CArchitectureQueue& queue);
  virtual EMessageResult UpdateAreaLoadState(const CArchMsgParmExtraProcessingTick& tick, CArchitectureQueue& queue);
  virtual EMessageResult ExtraProcessingTick(const CArchMsgParmExtraProcessingTick& tick, CArchitectureQueue& queue);
  virtual EMessageResult FrameEnd(CArchitectureQueue& queue);
  virtual EMessageResult QuitGameplay(CArchMsgParmQuitGameplay::EQuitGameplayType type, CArchitectureQueue& queue);
  virtual EMessageResult GameFlowMessage(NGameFlow::EGameFlowMessages message, CArchitectureQueue& queue);
  virtual EMessageResult GameFlowEvent(NGameFlow::EGameFlowEvents event, CArchitectureQueue& queue);
  virtual EMessageResult PrepareForShutdown(CArchitectureQueue& queue);
  virtual bool ShouldProcessFrame() const;
  virtual bool ShouldProcessSimulationTick() const;
  virtual bool ShouldClearScreen() const;

  void SetupClearFlags() const;
  bool HasGameState() const;
  const CGameState& GetGameState() const;
  CGameState& GameState();

protected:
  // The names of the fields are guesses.
  rstl::ncrc_ptr< CGameStateManager > mGameState;
  rstl::strong_ptr< CStateManager > mStateManager;
  EMessageResult mDefaultResult;
  bool mProcessFrame;
  bool mProcessSimulationTick;
  mutable bool mClearScreen;
};
CHECK_SIZEOF(CStateManagerIOWin, 0x48);
