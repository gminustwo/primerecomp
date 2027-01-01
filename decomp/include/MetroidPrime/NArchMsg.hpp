#pragma once

#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/CFourCC.hpp"
#include "Kyoto/Input/CFinalInput.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CArchitectureMessage.hpp"
#include "MetroidPrime/CIOWin.hpp"
#include "MetroidPrime/NGameFlow.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/string.hpp"
#include "types.h"

// What the messages carry. The names of the fields are guesses.
class CArchMsgParmInt32 : public IArchitectureMessageParm {
public:
  CArchMsgParmInt32(int value);
  ~CArchMsgParmInt32() override;

  int mInt;
};
CHECK_SIZEOF(CArchMsgParmInt32, 0x10);

class CArchMsgParmReal32 : public IArchitectureMessageParm {
public:
  CArchMsgParmReal32(float value);
  ~CArchMsgParmReal32() override;

  float mReal;
};
CHECK_SIZEOF(CArchMsgParmReal32, 0x10);

class CArchMsgParmString : public IArchitectureMessageParm {
public:
  CArchMsgParmString(const rstl::string& string);
  ~CArchMsgParmString() override;

  rstl::string mString;
};
CHECK_SIZEOF(CArchMsgParmString, 0x20);

class CArchMsgParmInt32Int32String : public IArchitectureMessageParm {
public:
  CArchMsgParmInt32Int32String(int first, int second, const rstl::string& string);
  ~CArchMsgParmInt32Int32String() override;

  int mInt1;
  int mInt2;
  rstl::string mString;
};
CHECK_SIZEOF(CArchMsgParmInt32Int32String, 0x28);

class CArchMsgParmInt32Int32CIOWinPtr : public IArchitectureMessageParm {
public:
  CArchMsgParmInt32Int32CIOWinPtr(int first, int second, const rstl::ncrc_ptr< CIOWin >& win);
  ~CArchMsgParmInt32Int32CIOWinPtr() override;

  int mInt1;
  int mInt2;
  rstl::ncrc_ptr< CIOWin > mIOWin;
};
CHECK_SIZEOF(CArchMsgParmInt32Int32CIOWinPtr, 0x20);

class CArchMsgParmArchitectureMessage : public IArchitectureMessageParm {
public:
  CArchMsgParmArchitectureMessage(const CArchitectureMessage& message);
  ~CArchMsgParmArchitectureMessage() override;

  CArchitectureMessage mMessage;
};
CHECK_SIZEOF(CArchMsgParmArchitectureMessage, 0x20);

class CArchMsgParmBeginSimulationTick : public IArchitectureMessageParm {
public:
  CArchMsgParmBeginSimulationTick(float dt);
  ~CArchMsgParmBeginSimulationTick() override;

  float mDeltaTime;
};
CHECK_SIZEOF(CArchMsgParmBeginSimulationTick, 0x10);

class CArchMsgParmTimerTick : public IArchitectureMessageParm {
public:
  enum ETimerTickSource {};
  enum ELastTickCycle { kLTC_No, kLTC_Yes };

  CArchMsgParmTimerTick(float dt, ETimerTickSource source, ELastTickCycle lastCycle);
  ~CArchMsgParmTimerTick() override;

  float mDeltaTime;
  ETimerTickSource mSource;
  ELastTickCycle mLastCycle;
};
CHECK_SIZEOF(CArchMsgParmTimerTick, 0x18);

class CArchMsgParmExtraProcessingTick : public IArchitectureMessageParm {
public:
  CArchMsgParmExtraProcessingTick(float seconds);
  CArchMsgParmExtraProcessingTick(float dt, float seconds, CStopwatch& watch);
  ~CArchMsgParmExtraProcessingTick() override;

  // The game inlines it; the name is a guess.
  inline float GetSecondsLeft() const {
    const float elapsed = CStopwatch::ToSeconds(CStopwatch::Now() - mWatch.GetStart()) - mDeltaTime;
    return CMath::FastMax(0.f, mSeconds - elapsed);
  }

  float mDeltaTime;
  float mSeconds;
  CStopwatch mWatch;
};
CHECK_SIZEOF(CArchMsgParmExtraProcessingTick, 0x18);

class CArchMsgParmUserInput : public IArchitectureMessageParm {
public:
  enum EInputType {};

  CArchMsgParmUserInput(const CFinalInput& input, EInputType type);
  ~CArchMsgParmUserInput() override;

  EInputType mType;
  CFinalInput mInput;
};
CHECK_SIZEOF(CArchMsgParmUserInput, 0x390);

class CArchMsgParmQuitGameplay : public IArchitectureMessageParm {
public:
  enum EQuitGameplayType {};

  CArchMsgParmQuitGameplay(EQuitGameplayType type, const CGameState::SInitialState& state);

  EQuitGameplayType GetQuitGameplayType() const;
  const CGameState::SInitialState& GetInitialState() const;

private:
  EQuitGameplayType mType;
  int xc_; // never set
  CGameState::SInitialState mInitialState;
};
CHECK_SIZEOF(CArchMsgParmQuitGameplay, 0x28);

// Makes each kind of message and gets what it carries.
namespace NArchMsg {

enum EGameSpecialEvent {};

CArchitectureMessage CreateMsg_DeleteIOWin(const rstl::string& name);
CArchitectureMessage CreateMsg_CreateIOWin(IOWinPriorities::EIOWinMsgPriority msgPriority,
                                           IOWinPriorities::EIOWinDrawPriority drawPriority,
                                           const rstl::ncrc_ptr< CIOWin >& win);
CArchitectureMessage CreateMsg_ChangeIOWinPriority(IOWinPriorities::EIOWinMsgPriority msgPriority,
                                                   IOWinPriorities::EIOWinDrawPriority drawPriority,
                                                   const rstl::string& name);
CArchitectureMessage CreateMsg_ReplaceMessage(const CArchitectureMessage& message);
CArchitectureMessage CreateMsg_PrepareForShutdown();
CArchitectureMessage CreateMsg_BeginSimulationTick(const rstl::rc_ptr< CArchMsgParmBeginSimulationTick >& parm);
CArchitectureMessage CreateMsg_BeginSimulationTick(float dt);
CArchitectureMessage CreateMsg_EndSimulationTick();
CArchitectureMessage CreateMsg_TimerTick(const rstl::rc_ptr< CArchMsgParmTimerTick >& parm);
CArchitectureMessage CreateMsg_TimerTick(float dt, CArchMsgParmTimerTick::ETimerTickSource source,
                                         CArchMsgParmTimerTick::ELastTickCycle lastCycle);
CArchitectureMessage CreateMsg_PausedTimerTick(float dt, CArchMsgParmTimerTick::ETimerTickSource source,
                                               CArchMsgParmTimerTick::ELastTickCycle lastCycle);
CArchitectureMessage CreateMsg_FrontEndTimerTick(float dt, CArchMsgParmTimerTick::ETimerTickSource source,
                                                 CArchMsgParmTimerTick::ELastTickCycle lastCycle);
CArchitectureMessage CreateMsg_ExtraProcessingTick(const rstl::rc_ptr< CArchMsgParmExtraProcessingTick >& parm);
CArchitectureMessage CreateMsg_ExtraProcessingTick(float dt, float seconds, CStopwatch& watch);
CArchitectureMessage CreateMsg_UpdateAreaLoadState(const rstl::rc_ptr< CArchMsgParmExtraProcessingTick >& parm);
CArchitectureMessage CreateMsg_UpdateAreaLoadState(float seconds);
CArchitectureMessage CreateMsg_GameLoadBegin();
CArchitectureMessage CreateMsg_GameLoadEnd();
CArchitectureMessage CreateMsg_UpdateRenderState(const rstl::rc_ptr< CArchMsgParmReal32 >& parm);
CArchitectureMessage CreateMsg_UpdateRenderState(float dt);
CArchitectureMessage CreateMsg_UserInput(const rstl::rc_ptr< CArchMsgParmUserInput >& parm);
CArchitectureMessage CreateMsg_UserInput(const CFinalInput& input, CArchMsgParmUserInput::EInputType type);
CArchitectureMessage CreateMsg_GameTypeSelected(CFourCC gameType);
CArchitectureMessage CreateMsg_GameFlowMessage(NGameFlow::EGameFlowMessages message);
CArchitectureMessage CreateMsg_GameFlowEvent(NGameFlow::EGameFlowEvents event);
CArchitectureMessage CreateMsg_QuitGameplay(CArchMsgParmQuitGameplay::EQuitGameplayType type);
CArchitectureMessage CreateMsg_QuitGameplay(CArchMsgParmQuitGameplay::EQuitGameplayType type,
                                            const CGameState::SInitialState& state);
CArchitectureMessage CreateMsg_FrameBegin(const rstl::rc_ptr< CArchMsgParmInt32 >& parm);
CArchitectureMessage CreateMsg_FrameBegin(int frame);
CArchitectureMessage CreateMsg_FrameEnd(const rstl::rc_ptr< CArchMsgParmInt32 >& parm);
CArchitectureMessage CreateMsg_FrameEnd(int frame);
CArchitectureMessage CreateMsg_GameSpecialEvent(EGameSpecialEvent event);

const CArchMsgParmString& GetParm_DeleteIOWin(const CArchitectureMessage& message);
const CArchMsgParmInt32Int32CIOWinPtr& GetParm_CreateIOWin(const CArchitectureMessage& message);
const CArchMsgParmInt32Int32String& GetParm_ChangeIOWinPriority(const CArchitectureMessage& message);
const CArchMsgParmArchitectureMessage& GetParm_ReplaceMessage(const CArchitectureMessage& message);
const CArchMsgParmBeginSimulationTick& GetParm_BeginSimulationTick(const CArchitectureMessage& message);
const CArchMsgParmTimerTick& GetParm_TimerTick(const CArchitectureMessage& message);
const CArchMsgParmTimerTick& GetParm_PausedTimerTick(const CArchitectureMessage& message);
const CArchMsgParmTimerTick& GetParm_FrontEndTimerTick(const CArchitectureMessage& message);
const CArchMsgParmExtraProcessingTick& GetParm_ExtraProcessingTick(const CArchitectureMessage& message);
const CArchMsgParmExtraProcessingTick& GetParm_UpdateAreaLoadState(const CArchitectureMessage& message);
const CArchMsgParmReal32& GetParm_UpdateRenderState(const CArchitectureMessage& message);
const CArchMsgParmUserInput& GetParm_UserInput(const CArchitectureMessage& message);
CFourCC GetParm_GameTypeSelected(const CArchitectureMessage& message);
const CArchMsgParmInt32& GetParm_GameFlowMessage(const CArchitectureMessage& message);
const CArchMsgParmInt32& GetParm_GameFlowEvent(const CArchitectureMessage& message);
const CArchMsgParmQuitGameplay& GetParm_QuitGameplay(const CArchitectureMessage& message);
const CArchMsgParmInt32& GetParm_FrameBegin(const CArchitectureMessage& message);
const CArchMsgParmInt32& GetParm_FrameEnd(const CArchitectureMessage& message);
EGameSpecialEvent GetParm_GameSpecialEvent(const CArchitectureMessage& message);

} // namespace NArchMsg
