#pragma once

#include "Kyoto/CFourCC.hpp"
#include "MetroidPrime/CIOWin.hpp"
#include "MetroidPrime/NArchMsg.hpp"
#include "types.h"

class COsContext;

// Runs the audio engine: before and after each step of the game, and on the way out.
class CAudioManagerIOWin : public CIOWin {
public:
  CAudioManagerIOWin(COsContext& context);
  ~CAudioManagerIOWin() override;
  EMessageResult OnMessage(const CArchitectureMessage& message, CArchitectureQueue& queue, CIOWinUtils& utils) override;

private:
  // The names are guesses.
  enum EState { kS_None = -1, kS_Ready, kS_Simulating, kS_ShuttingDown, kS_ShutDown };

  EMessageResult OnBeginSimulationTick(const CArchMsgParmBeginSimulationTick& parm);
  EMessageResult OnEndSimulationTick();
  EMessageResult OnTimerTick(const CArchMsgParmTimerTick& parm);
  EMessageResult OnGameSpecialEvent(NArchMsg::EGameSpecialEvent event);
  EMessageResult OnGameTypeSelected(CFourCC type);
  EMessageResult OnQuitGameplay(const CArchMsgParmQuitGameplay& parm);
  EMessageResult PrepareForShutdown();
  void InstallABHResource();

  COsContext& mContext;
  CFourCC mGameType;
  EState mState;
  float mDeltaTime;
  float mShutdownTime; // how long the sounds still have to end
};
CHECK_SIZEOF(CAudioManagerIOWin, 0x38);
