#pragma once

#include "rstl/deque.hpp"
#include "rstl/rc_ptr.hpp"
#include "types.h"

// The names of the values are guesses, but for those that the functions in NArchMsg have.
enum EArchMsgTarget { kAMT_IOWinManager, kAMT_Game };

enum EArchMsgType {
  kAM_DeleteIOWin,
  kAM_CreateIOWin,
  kAM_ChangeIOWinPriority,
  kAM_ReplaceMessage,
  kAM_PrepareForShutdown,
  kAM_BeginSimulationTick,
  kAM_EndSimulationTick,
  kAM_TimerTick,
  kAM_PausedTimerTick,
  kAM_FrontEndTimerTick,
  kAM_UpdateRenderState,
  kAM_UserInput,
  kAM_GameTypeSelected,
  kAM_GameFlowMessage,
  kAM_GameFlowEvent,
  kAM_QuitGameplay,
  kAM_GameSpecialEvent,
  kAM_FrameBegin,
  kAM_FrameEnd,
  kAM_ExtraProcessingTick,
  kAM_UpdateAreaLoadState,
  kAM_GameLoadBegin,
  kAM_GameLoadEnd,
};

class IArchitectureMessageParm {
public:
  virtual ~IArchitectureMessageParm();
};

class CArchitectureMessage {
public:
  inline CArchitectureMessage(EArchMsgTarget target, EArchMsgType type,
                              const rstl::rc_ptr< IArchitectureMessageParm >& parm)
  : mTarget(target), mType(type), mParm(parm) {}
  inline ~CArchitectureMessage() {} // written out: the messages are copied, never moved

  inline EArchMsgTarget GetTarget() const { return mTarget; }
  inline EArchMsgType GetType() const { return mType; }
  template < typename T >
  inline const T& GetParm() const {
    return static_cast< const T& >(*mParm);
  }

private:
  EArchMsgTarget mTarget;
  EArchMsgType mType;
  rstl::rc_ptr< IArchitectureMessageParm > mParm;
};
CHECK_SIZEOF(CArchitectureMessage, 0x18);

class CArchitectureQueue {
public:
  inline void Push(const CArchitectureMessage& message) { mQueue.push_back(message); }
  inline const CArchitectureMessage Pop() {
    const CArchitectureMessage message = mQueue.front();
    mQueue.pop_front();
    return message;
  }
  inline bool IsEmpty() const { return mQueue.empty(); } // the name is a guess

private:
  rstl::deque< CArchitectureMessage > mQueue;
};
CHECK_SIZEOF(CArchitectureQueue, 0x20);
