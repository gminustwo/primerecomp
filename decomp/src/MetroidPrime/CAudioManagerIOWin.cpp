#include "MetroidPrime/CAudioManagerIOWin.hpp"

#include "Kyoto/Audio/CAudioBusHierarchy.hpp"
#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Basics/COsContext.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CResourceFactory.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"

CAudioManagerIOWin::CAudioManagerIOWin(COsContext& context)
: CIOWin(rstl::string_l("AudioManagerIOWin")), mContext(context), mGameType('D', 'F', 'L', 'T'), mState(kS_None) {
  CAudioManager::Init(CAudioManager::ERuntimeEnvironment(0));
  mState = kS_Ready;
}

CAudioManagerIOWin::~CAudioManagerIOWin() {}

CIOWin::EMessageResult CAudioManagerIOWin::OnMessage(const CArchitectureMessage& message, CArchitectureQueue& queue,
                                                     CIOWinUtils& utils) {
  switch (message.GetType()) {
  case kAM_PrepareForShutdown:
    return PrepareForShutdown();
  case kAM_BeginSimulationTick:
    return OnBeginSimulationTick(NArchMsg::GetParm_BeginSimulationTick(message));
  case kAM_EndSimulationTick:
    return OnEndSimulationTick();
  case kAM_TimerTick:
    return OnTimerTick(NArchMsg::GetParm_TimerTick(message));
  case kAM_GameTypeSelected:
    return OnGameTypeSelected(NArchMsg::GetParm_GameTypeSelected(message));
  case kAM_QuitGameplay:
    return OnQuitGameplay(NArchMsg::GetParm_QuitGameplay(message));
  case kAM_GameSpecialEvent:
    return OnGameSpecialEvent(NArchMsg::GetParm_GameSpecialEvent(message));
  default:
    return CIOWin::OnMessage(message, queue, utils);
  }
}

CIOWin::EMessageResult CAudioManagerIOWin::OnBeginSimulationTick(const CArchMsgParmBeginSimulationTick& parm) {
  if (mState == kS_Ready) {
    mState = kS_Simulating;
    CAudioManager::SetHardwareMode(mContext.GetHardwareMode());
    mDeltaTime = parm.mDeltaTime;
    CAudioManager::PreScriptingUpdate(mDeltaTime);
  }
  return kMR_Normal;
}

CIOWin::EMessageResult CAudioManagerIOWin::OnEndSimulationTick() {
  if (mState == kS_Simulating) {
    CAudioManager::PostScriptingUpdate(mDeltaTime);
    mState = kS_Ready;
  }
  return kMR_Normal;
}

CIOWin::EMessageResult CAudioManagerIOWin::OnTimerTick(const CArchMsgParmTimerTick& parm) {
  if (mState == kS_ShuttingDown && parm.mLastCycle == CArchMsgParmTimerTick::kLTC_Yes) {
    CAudioManager::UpdateForShutdown();
    mShutdownTime -= parm.mDeltaTime;
    if (CAudioManager::CanShutdown() || mShutdownTime < 0.f) {
      mState = kS_ShutDown;
      return kMR_RemoveIOWin;
    }
  }
  return kMR_Normal;
}

CIOWin::EMessageResult CAudioManagerIOWin::OnGameSpecialEvent(NArchMsg::EGameSpecialEvent event) {
  if (event == 2) {
    InstallABHResource();
  } else if (event == 3) {
    CAudioManager::UnregisterAudioBusHierarchy();
  }
  return kMR_Normal;
}

CIOWin::EMessageResult CAudioManagerIOWin::OnGameTypeSelected(CFourCC type) {
  mGameType = type;
  return kMR_Normal;
}

CIOWin::EMessageResult CAudioManagerIOWin::OnQuitGameplay(const CArchMsgParmQuitGameplay& parm) {
  const CArchMsgParmQuitGameplay::EQuitGameplayType type = parm.GetQuitGameplayType();
  if (type == 3 || type == 0) {
    CAudioManager::StopSounds();
  }
  return kMR_Normal;
}

CIOWin::EMessageResult CAudioManagerIOWin::PrepareForShutdown() {
  CAudioManager::PrepareForShutdown();
  mState = kS_ShuttingDown;
  mShutdownTime = 2.f;
  return CAudioManager::CanShutdown() ? kMR_RemoveIOWin : kMR_Normal;
}

void CAudioManagerIOWin::InstallABHResource() {
  const CObjectTag* const tag = gpResourceFactoryImpl->GetResourceIdByName("AudioBusHierarchy");
  if (tag != nullptr && !(*tag == CObjectTag::Invalid())) {
    CToken token = gpResourceStore->GetObj(*tag);
    token.Lock();
    CAudioManager::RegisterAudioBusHierarchy(TLockedToken< CAudioBusHierarchy >(token));
    token.Unlock();
  }
}

template class rstl::rc_ptr_private::rc_ptr_emplace_control_block< CAudioManagerIOWin >;
