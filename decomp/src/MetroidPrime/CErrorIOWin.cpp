#include "MetroidPrime/CErrorIOWin.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/CScreenDimmingUtil.hpp"
#include "Kyoto/Graphics/CRenderJobProxy.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Input/CControllerGamepadData.hpp"
#include "Kyoto/Input/IController.hpp"
#include "Kyoto/Text/CMessageTable.hpp"
#include "MetroidPrime/CArchitectureMessage.hpp"
#include "MetroidPrime/CInputGenerator.hpp"
#include "MetroidPrime/NArchMsg.hpp"
#include "rstl/reserve_by_doubling.hpp"
#include "rstl/string.hpp"

static CErrorIOWin* sInstance = nullptr;

static const int skCloseButton = 32;

int CErrorIOWin::AddExternalError(EError error, uint code, const TFunctorR< void, int >& answered,
                                  const TFunctorR< void >& closed) {
  return sInstance != nullptr ? sInstance->AddPendingError(error, code, answered, closed, kPEGIF_No) : -1;
}

int CErrorIOWin::AddPendingError(EError error, uint code, const TFunctorR< void, int >& answered,
                                 const TFunctorR< void >& closed, EPendingErrorGoesInFront front) {
  mMutex.Lock();
  rstl::reserve_by_doubling_for_push_back(mPending);
  const int id = mNextId;
  if (front == kPEGIF_Yes) {
    mPending.insert(mPending.begin(), SError(error, code, id, answered, closed));
  } else {
    mPending.push_back(SError(error, code, id, answered, closed));
  }
  ++mNextId;
  mMutex.Unlock();
  return id;
}

void CErrorIOWin::RemoveExternalError(int id) {
  if (sInstance != nullptr) {
    sInstance->RemoveError(id);
  }
}

void CErrorIOWin::RemoveError(int id) {
  mMutex.Lock();
  for (TErrors::iterator it = mPending.begin(); it != mPending.end(); ++it) {
    if (it->mId == id) {
      mPending.erase(it);
      if (mPending.empty()) {
        mPending = TErrors();
      }
      break;
    }
  }
  mMutex.Unlock();
}

void CErrorIOWin::LoadExternalErrorMessageTable() {
  if (sInstance == nullptr) {
    return;
  }
  if (const CObjectTag* const tag = gpResourceFactory->GetResourceIdByName("ErrorMessageTable")) {
    sInstance->mMessages.assign(TLockedToken< CMessageTable >(gpResourceStore->GetObj(*tag)));
  }
}

CErrorIOWin::CErrorIOWin(const COsContext&)
: CIOWin(rstl::string_l("ErrorIOWin")), mMutex(CMutex::kR_Yes), mState(kES_None), mNextId(0), mTime(0.f) {
  sInstance = this;
}

CErrorIOWin::~CErrorIOWin() {
  sInstance = nullptr;
  if (mState != kES_None) {
    CAudioManager::UnpauseForMenuOrTools();
  }
}

CIOWin::EMessageResult CErrorIOWin::OnMessage(const CArchitectureMessage& message, CArchitectureQueue& queue,
                                              CIOWinUtils& utils) {
  switch (message.GetType()) {
  case kAM_TimerTick:
    if (mState != kES_None) {
      mTime += NArchMsg::GetParm_TimerTick(message).mDeltaTime;
    }
    break;
  case kAM_FrameBegin: {
    const EErrorState before = mState;
    if (before == kES_None) {
      ProcessErrorQueue();
    } else if (before == kES_Shown) {
      for (uint i = 0; i < uint(CInputGenerator::GetControllerPtr()->GetMaximumDeviceCount()); ++i) {
        const CControllerGamepadData& pad = CInputGenerator::GetControllerPtr()->GetGamepadData(int(i));
        if (pad.GetButton(skCloseButton).IsPressed()) {
          SetErrorState(kES_None);
        }
      }
    }
    if (before == kES_None && mState != kES_None) {
      CAudioManager::PauseForMenuOrTools();
      if (IController* const controller = CInputGenerator::GetControllerPtr()) {
        const int count = controller->GetMaximumDeviceCount();
        for (int i = 0; i != count; ++i) {
          controller->StopVibration(i);
        }
      }
    } else if (mState == kES_None && before != kES_None) {
      CAudioManager::UnpauseForMenuOrTools();
    }
    break;
  }
  default:
    break;
  }
  if (mState != kES_None) {
    return kMR_Exit;
  }
  return CIOWin::OnMessage(message, queue, utils);
}

void CErrorIOWin::SetErrorState(EErrorState state) {
  if (state != kES_None && mState == kES_None) {
    CScreenDimmingUtil::ForceEnableScreenDimmingOverrideRefCount(true);
  } else if (state == kES_None && mState != kES_None) {
    CScreenDimmingUtil::ForceEnableScreenDimmingOverrideRefCount(false);
  }
  mState = state;
}

void CErrorIOWin::ProcessErrorQueue() {
  mMutex.Lock();
  if (!mPending.empty()) {
    mCurrent = mPending.front();
    SetErrorState(kES_Shown);
  }
  mMutex.Unlock();
}

bool CErrorIOWin::RequiresDraw(const CGameDrawState&) const { return true; }

void CErrorIOWin::Draw(const CGameDrawState& state, const CIOWinUtils& utils) const { CIOWin::Draw(state, utils); }
