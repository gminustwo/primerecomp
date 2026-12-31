#include "MetroidPrime/NArchMsg.hpp"

CArchMsgParmExtraProcessingTick::CArchMsgParmExtraProcessingTick(float seconds) : mDeltaTime(0.f), mSeconds(seconds) {}

CArchMsgParmExtraProcessingTick::CArchMsgParmExtraProcessingTick(float dt, float seconds, CStopwatch& watch)
: mDeltaTime(dt), mSeconds(seconds), mWatch(watch) {}

CArchMsgParmExtraProcessingTick::~CArchMsgParmExtraProcessingTick() {}

CArchMsgParmInt32::CArchMsgParmInt32(int value) : mInt(value) {}

CArchMsgParmInt32::~CArchMsgParmInt32() {}

CArchMsgParmReal32::CArchMsgParmReal32(float value) : mReal(value) {}

CArchMsgParmReal32::~CArchMsgParmReal32() {}

CArchMsgParmTimerTick::CArchMsgParmTimerTick(float dt, ETimerTickSource source, ELastTickCycle lastCycle)
: mDeltaTime(dt), mSource(source), mLastCycle(lastCycle) {}

CArchMsgParmTimerTick::~CArchMsgParmTimerTick() {}

CArchMsgParmUserInput::CArchMsgParmUserInput(const CFinalInput& input, EInputType type) : mType(type), mInput(input) {}

CArchMsgParmUserInput::~CArchMsgParmUserInput() {}

CArchMsgParmBeginSimulationTick::CArchMsgParmBeginSimulationTick(float dt) : mDeltaTime(dt) {}

CArchMsgParmBeginSimulationTick::~CArchMsgParmBeginSimulationTick() {}

CArchMsgParmString::CArchMsgParmString(const rstl::string& string) : mString(string) {}

CArchMsgParmString::~CArchMsgParmString() {}

CArchMsgParmQuitGameplay::CArchMsgParmQuitGameplay(EQuitGameplayType type, const CGameState::SInitialState& state)
: mType(type), mInitialState(state) {}

CArchMsgParmQuitGameplay::EQuitGameplayType CArchMsgParmQuitGameplay::GetQuitGameplayType() const { return mType; }

const CGameState::SInitialState& CArchMsgParmQuitGameplay::GetInitialState() const { return mInitialState; }

CArchMsgParmInt32Int32String::CArchMsgParmInt32Int32String(int first, int second, const rstl::string& string)
: mInt1(first), mInt2(second), mString(string) {}

CArchMsgParmInt32Int32String::~CArchMsgParmInt32Int32String() {}

CArchMsgParmArchitectureMessage::CArchMsgParmArchitectureMessage(const CArchitectureMessage& message)
: mMessage(message) {}

CArchMsgParmArchitectureMessage::~CArchMsgParmArchitectureMessage() {}

CArchMsgParmInt32Int32CIOWinPtr::CArchMsgParmInt32Int32CIOWinPtr(int first, int second,
                                                                 const rstl::ncrc_ptr< CIOWin >& win)
: mInt1(first), mInt2(second), mIOWin(win) {}

CArchMsgParmInt32Int32CIOWinPtr::~CArchMsgParmInt32Int32CIOWinPtr() {}

namespace NArchMsg {

CArchitectureMessage CreateMsg_DeleteIOWin(const rstl::string& name) {
  return CArchitectureMessage(kAMT_IOWinManager, kAM_DeleteIOWin, rstl::make_ncrc_ptr< CArchMsgParmString >(name));
}

CArchitectureMessage CreateMsg_CreateIOWin(IOWinPriorities::EIOWinMsgPriority msgPriority,
                                           IOWinPriorities::EIOWinDrawPriority drawPriority,
                                           const rstl::ncrc_ptr< CIOWin >& win) {
  return CArchitectureMessage(kAMT_IOWinManager, kAM_CreateIOWin, rstl::make_ncrc_ptr< CArchMsgParmInt32Int32CIOWinPtr >(msgPriority, drawPriority, win));
}

CArchitectureMessage CreateMsg_ChangeIOWinPriority(IOWinPriorities::EIOWinMsgPriority msgPriority,
                                                   IOWinPriorities::EIOWinDrawPriority drawPriority,
                                                   const rstl::string& name) {
  return CArchitectureMessage(kAMT_IOWinManager, kAM_ChangeIOWinPriority, rstl::make_ncrc_ptr< CArchMsgParmInt32Int32String >(msgPriority, drawPriority, name));
}

CArchitectureMessage CreateMsg_ReplaceMessage(const CArchitectureMessage& message) {
  return CArchitectureMessage(kAMT_IOWinManager, kAM_ReplaceMessage, rstl::make_ncrc_ptr< CArchMsgParmArchitectureMessage >(message));
}

CArchitectureMessage CreateMsg_PrepareForShutdown() {
  return CArchitectureMessage(kAMT_Game, kAM_PrepareForShutdown, rstl::rc_ptr< IArchitectureMessageParm >());
}

CArchitectureMessage CreateMsg_BeginSimulationTick(const rstl::rc_ptr< CArchMsgParmBeginSimulationTick >& parm) {
  return CArchitectureMessage(kAMT_Game, kAM_BeginSimulationTick, parm);
}

CArchitectureMessage CreateMsg_BeginSimulationTick(float dt) {
  return CreateMsg_BeginSimulationTick(rstl::make_ncrc_ptr< CArchMsgParmBeginSimulationTick >(dt));
}

CArchitectureMessage CreateMsg_EndSimulationTick() {
  return CArchitectureMessage(kAMT_Game, kAM_EndSimulationTick, rstl::rc_ptr< IArchitectureMessageParm >());
}

CArchitectureMessage CreateMsg_TimerTick(const rstl::rc_ptr< CArchMsgParmTimerTick >& parm) {
  return CArchitectureMessage(kAMT_Game, kAM_TimerTick, parm);
}

CArchitectureMessage CreateMsg_TimerTick(float dt, CArchMsgParmTimerTick::ETimerTickSource source,
                                         CArchMsgParmTimerTick::ELastTickCycle lastCycle) {
  return CreateMsg_TimerTick(rstl::make_ncrc_ptr< CArchMsgParmTimerTick >(dt, source, lastCycle));
}

CArchitectureMessage CreateMsg_PausedTimerTick(float dt, CArchMsgParmTimerTick::ETimerTickSource source,
                                               CArchMsgParmTimerTick::ELastTickCycle lastCycle) {
  return CArchitectureMessage(kAMT_Game, kAM_PausedTimerTick, rstl::make_ncrc_ptr< CArchMsgParmTimerTick >(dt, source, lastCycle));
}

CArchitectureMessage CreateMsg_FrontEndTimerTick(float dt, CArchMsgParmTimerTick::ETimerTickSource source,
                                                 CArchMsgParmTimerTick::ELastTickCycle lastCycle) {
  return CArchitectureMessage(kAMT_Game, kAM_FrontEndTimerTick, rstl::make_ncrc_ptr< CArchMsgParmTimerTick >(dt, source, lastCycle));
}

CArchitectureMessage CreateMsg_ExtraProcessingTick(const rstl::rc_ptr< CArchMsgParmExtraProcessingTick >& parm) {
  return CArchitectureMessage(kAMT_Game, kAM_ExtraProcessingTick, parm);
}

CArchitectureMessage CreateMsg_ExtraProcessingTick(float dt, float seconds, CStopwatch& watch) {
  return CreateMsg_ExtraProcessingTick(rstl::make_ncrc_ptr< CArchMsgParmExtraProcessingTick >(dt, seconds, watch));
}

CArchitectureMessage CreateMsg_UpdateAreaLoadState(const rstl::rc_ptr< CArchMsgParmExtraProcessingTick >& parm) {
  return CArchitectureMessage(kAMT_Game, kAM_UpdateAreaLoadState, parm);
}

CArchitectureMessage CreateMsg_UpdateAreaLoadState(float seconds) {
  return CreateMsg_UpdateAreaLoadState(rstl::make_ncrc_ptr< CArchMsgParmExtraProcessingTick >(seconds));
}

CArchitectureMessage CreateMsg_GameLoadBegin() {
  return CArchitectureMessage(kAMT_Game, kAM_GameLoadBegin, rstl::rc_ptr< IArchitectureMessageParm >());
}

CArchitectureMessage CreateMsg_GameLoadEnd() {
  return CArchitectureMessage(kAMT_Game, kAM_GameLoadEnd, rstl::rc_ptr< IArchitectureMessageParm >());
}

CArchitectureMessage CreateMsg_UpdateRenderState(const rstl::rc_ptr< CArchMsgParmReal32 >& parm) {
  return CArchitectureMessage(kAMT_Game, kAM_UpdateRenderState, parm);
}

CArchitectureMessage CreateMsg_UpdateRenderState(float dt) {
  return CreateMsg_UpdateRenderState(rstl::make_ncrc_ptr< CArchMsgParmReal32 >(dt));
}

CArchitectureMessage CreateMsg_UserInput(const rstl::rc_ptr< CArchMsgParmUserInput >& parm) {
  return CArchitectureMessage(kAMT_Game, kAM_UserInput, parm);
}

CArchitectureMessage CreateMsg_UserInput(const CFinalInput& input, CArchMsgParmUserInput::EInputType type) {
  return CreateMsg_UserInput(rstl::make_ncrc_ptr< CArchMsgParmUserInput >(input, type));
}

CArchitectureMessage CreateMsg_GameTypeSelected(CFourCC gameType) {
  return CArchitectureMessage(kAMT_Game, kAM_GameTypeSelected, rstl::make_ncrc_ptr< CArchMsgParmInt32 >(int(__builtin_bswap32(gameType.GetValue()))));
}

CArchitectureMessage CreateMsg_GameFlowMessage(NGameFlow::EGameFlowMessages message) {
  return CArchitectureMessage(kAMT_Game, kAM_GameFlowMessage, rstl::make_ncrc_ptr< CArchMsgParmInt32 >(message));
}

CArchitectureMessage CreateMsg_GameFlowEvent(NGameFlow::EGameFlowEvents event) {
  return CArchitectureMessage(kAMT_Game, kAM_GameFlowEvent, rstl::make_ncrc_ptr< CArchMsgParmInt32 >(event));
}

CArchitectureMessage CreateMsg_QuitGameplay(CArchMsgParmQuitGameplay::EQuitGameplayType type) {
  return CreateMsg_QuitGameplay(type, CGameState::SInitialState(CObjectId::Invalid()));
}

CArchitectureMessage CreateMsg_QuitGameplay(CArchMsgParmQuitGameplay::EQuitGameplayType type,
                                            const CGameState::SInitialState& state) {
  return CArchitectureMessage(kAMT_Game, kAM_QuitGameplay, rstl::make_ncrc_ptr< CArchMsgParmQuitGameplay >(type, state));
}

CArchitectureMessage CreateMsg_FrameBegin(const rstl::rc_ptr< CArchMsgParmInt32 >& parm) {
  return CArchitectureMessage(kAMT_Game, kAM_FrameBegin, parm);
}

CArchitectureMessage CreateMsg_FrameBegin(int frame) {
  return CreateMsg_FrameBegin(rstl::make_ncrc_ptr< CArchMsgParmInt32 >(frame));
}

CArchitectureMessage CreateMsg_FrameEnd(const rstl::rc_ptr< CArchMsgParmInt32 >& parm) {
  return CArchitectureMessage(kAMT_Game, kAM_FrameEnd, parm);
}

CArchitectureMessage CreateMsg_FrameEnd(int frame) {
  return CreateMsg_FrameEnd(rstl::make_ncrc_ptr< CArchMsgParmInt32 >(frame));
}

CArchitectureMessage CreateMsg_GameSpecialEvent(EGameSpecialEvent event) {
  return CArchitectureMessage(kAMT_Game, kAM_GameSpecialEvent, rstl::make_ncrc_ptr< CArchMsgParmInt32 >(event));
}

const CArchMsgParmString& GetParm_DeleteIOWin(const CArchitectureMessage& message) {
  return message.GetParm< CArchMsgParmString >();
}

const CArchMsgParmInt32Int32CIOWinPtr& GetParm_CreateIOWin(const CArchitectureMessage& message) {
  return message.GetParm< CArchMsgParmInt32Int32CIOWinPtr >();
}

const CArchMsgParmInt32Int32String& GetParm_ChangeIOWinPriority(const CArchitectureMessage& message) {
  return message.GetParm< CArchMsgParmInt32Int32String >();
}

const CArchMsgParmArchitectureMessage& GetParm_ReplaceMessage(const CArchitectureMessage& message) {
  return message.GetParm< CArchMsgParmArchitectureMessage >();
}

const CArchMsgParmBeginSimulationTick& GetParm_BeginSimulationTick(const CArchitectureMessage& message) {
  return message.GetParm< CArchMsgParmBeginSimulationTick >();
}

const CArchMsgParmTimerTick& GetParm_TimerTick(const CArchitectureMessage& message) {
  return message.GetParm< CArchMsgParmTimerTick >();
}

const CArchMsgParmTimerTick& GetParm_PausedTimerTick(const CArchitectureMessage& message) {
  return message.GetParm< CArchMsgParmTimerTick >();
}

const CArchMsgParmTimerTick& GetParm_FrontEndTimerTick(const CArchitectureMessage& message) {
  return message.GetParm< CArchMsgParmTimerTick >();
}

const CArchMsgParmExtraProcessingTick& GetParm_ExtraProcessingTick(const CArchitectureMessage& message) {
  return message.GetParm< CArchMsgParmExtraProcessingTick >();
}

const CArchMsgParmExtraProcessingTick& GetParm_UpdateAreaLoadState(const CArchitectureMessage& message) {
  return message.GetParm< CArchMsgParmExtraProcessingTick >();
}

const CArchMsgParmReal32& GetParm_UpdateRenderState(const CArchitectureMessage& message) {
  return message.GetParm< CArchMsgParmReal32 >();
}

const CArchMsgParmUserInput& GetParm_UserInput(const CArchitectureMessage& message) {
  return message.GetParm< CArchMsgParmUserInput >();
}

CFourCC GetParm_GameTypeSelected(const CArchitectureMessage& message) {
  return CFourCC(__builtin_bswap32(message.GetParm< CArchMsgParmInt32 >().mInt));
}

const CArchMsgParmInt32& GetParm_GameFlowMessage(const CArchitectureMessage& message) {
  return message.GetParm< CArchMsgParmInt32 >();
}

const CArchMsgParmInt32& GetParm_GameFlowEvent(const CArchitectureMessage& message) {
  return message.GetParm< CArchMsgParmInt32 >();
}

const CArchMsgParmQuitGameplay& GetParm_QuitGameplay(const CArchitectureMessage& message) {
  return message.GetParm< CArchMsgParmQuitGameplay >();
}

const CArchMsgParmInt32& GetParm_FrameBegin(const CArchitectureMessage& message) {
  return message.GetParm< CArchMsgParmInt32 >();
}

const CArchMsgParmInt32& GetParm_FrameEnd(const CArchitectureMessage& message) {
  return message.GetParm< CArchMsgParmInt32 >();
}

EGameSpecialEvent GetParm_GameSpecialEvent(const CArchitectureMessage& message) {
  return EGameSpecialEvent(message.GetParm< CArchMsgParmInt32 >().mInt);
}

} // namespace NArchMsg
