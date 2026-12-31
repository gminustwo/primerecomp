#include "MetroidPrime/CLoadingScreenIOWin.hpp"

#include "Kyoto/CLooseDataObject.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CResourceFactory.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CRenderJobProxy.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "MetroidPrime/CArchitectureMessage.hpp"
#include "MetroidPrime/CGameArchitectureOptions.hpp"
#include "MetroidPrime/CLoadingScreenRenderJob.hpp"
#include "MetroidPrime/NArchMsg.hpp"
#include "MetroidPrime/ScriptLoader/CScriptLoadContext.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/string.hpp"

#include "libm.h"

static CLoadingScreenIOWin* sInstance = nullptr;

static inline rstl::optional_object< TToken< CLooseDataObject > > GetFile(const char* name) {
  if (gpResourceFactoryImpl == nullptr) {
    return rstl::optional_object< TToken< CLooseDataObject > >();
  }
  const CObjectTag* tag = gpResourceFactoryImpl->GetResourceIdByName(name);
  if (tag == nullptr || tag->GetId() == gkInvalidAssetId) {
    return rstl::optional_object< TToken< CLooseDataObject > >();
  }
  return TToken< CLooseDataObject >(gpResourceStore->GetObj(*tag));
}

static inline void LoadSetup(SLdrLoadingScreenSetup& setup) {
  rstl::optional_object< TToken< CLooseDataObject > > file = GetFile("LoadingScreenSetup");
  if (file.valid()) {
    file->Lock();
    const rstl::auto_ptr< CInputStream > in = file->GetT()->GetInputStream();
    CScriptLoadContext context(nullptr, nullptr);
    SLdrLoadingScreenSetup::Load(setup, *in, context);
  }
}

// Of something that takes that long.
static inline float GetRate(float seconds) { return __builtin_fabsf(seconds) < 0.00001f ? 0.f : 1.f / seconds; }

CLoadingScreenIOWin::SUpdateData::SUpdateData()
: mTime(0.f)
, mTickerAlpha(0.f)
, mBackgroundAlpha(0.f)
, mStaticAlpha(0.f)
, mShowBackground(kSB_Yes)
, mClearScreen(true) {}

CLoadingScreenIOWin::CLoadingScreenIOWin()
: CIOWin(rstl::string_l("LoadingScreenIOWin"))
, mRenderJob(NEW CRenderJobProxy(rstl::make_ncrc_ptr< CTemplatedRenderJobBuilder< CLoadingScreenRenderJob > >())) {
  LoadSetup(mSetup);
  mFadeRate = GetRate(mSetup.mFadeTime);
  mImageFadeInRate = GetRate(mSetup.mImageFadeInTime);
  mImageFadeOutRate = GetRate(mSetup.mImageFadeOutTime);
  mStaticFadeRate = GetRate(mSetup.mStaticFadeTime);
  mImageHoldEnd = mSetup.mImageFadeInTime + mSetup.mImageHoldTime;
  mImageCycle = mSetup.mImageFadeOutTime + mImageHoldEnd + mSetup.mImagePause;
  mTargetAlpha = 1.f;
  mUpdate = SUpdateData();
  mDeactivateMessage = NGameFlow::kGFM_None;
  sInstance = this;
}

CLoadingScreenIOWin::~CLoadingScreenIOWin() { sInstance = nullptr; }

CLoadingScreenIOWin* CLoadingScreenIOWin::Instance() { return sInstance; }

CIOWin::EMessageResult CLoadingScreenIOWin::OnMessage(const CArchitectureMessage& message, CArchitectureQueue& queue,
                                                      CIOWinUtils& utils) {
  EMessageResult result = CIOWin::OnMessage(message, queue, utils);
  if (!IsActive()) {
    return result;
  }
  switch (message.GetType()) {
  case kAM_TimerTick:
    if (mDeactivateMessage != NGameFlow::kGFM_None) {
      const CArchMsgParmTimerTick& tick = NArchMsg::GetParm_TimerTick(message);
      queue.Push(NArchMsg::CreateMsg_ReplaceMessage(NArchMsg::CreateMsg_PausedTimerTick(
          tick.mDeltaTime, CArchMsgParmTimerTick::ETimerTickSource(3), tick.mLastCycle)));
      result = kMR_Normal;
    }
    break;
  case kAM_UpdateRenderState:
    UpdateRenderState(NArchMsg::GetParm_UpdateRenderState(message).mReal);
    break;
  case kAM_GameFlowMessage: {
    const CArchMsgParmInt32 parm(NArchMsg::GetParm_GameFlowMessage(message));
    if (parm.mInt == mDeactivateMessage) {
      mDeactivateMessage = NGameFlow::kGFM_None;
      FadeOut();
    }
    break;
  }
  case kAM_QuitGameplay:
    mDeactivateMessage = NGameFlow::kGFM_None;
    if (NArchMsg::GetParm_QuitGameplay(message).GetQuitGameplayType() ==
        CArchMsgParmQuitGameplay::EQuitGameplayType(1)) {
      FadeOut();
    }
    break;
  default:
    break;
  }
  return result;
}

bool CLoadingScreenIOWin::IsActive() const {
  return mDeactivateMessage != NGameFlow::kGFM_None || mTargetAlpha > 0.f || mUpdate.mTickerAlpha > 0.f;
}

void CLoadingScreenIOWin::UpdateRenderState(float dt) {
  if (mUpdate.mTickerAlpha != mTargetAlpha) {
    const float step = mFadeRate * dt;
    mUpdate.mTickerAlpha = mUpdate.mTickerAlpha < mTargetAlpha
                               ? CMath::FastMin(mUpdate.mTickerAlpha + step, mTargetAlpha)
                               : CMath::FastMax(mUpdate.mTickerAlpha - step, mTargetAlpha);
  }
  mUpdate.mTime += dt;
  mUpdate.mBackgroundAlpha = 0.f;
  mUpdate.mStaticAlpha = 0.f;
  if (mUpdate.mTime > mSetup.mImageDelay) {
    const float time = fmodf(mUpdate.mTime - mSetup.mImageDelay, mImageCycle);
    float image;
    if (time < mSetup.mImageFadeInTime) {
      image = time * mImageFadeInRate;
      mUpdate.mStaticAlpha = mUpdate.mTickerAlpha * CMath::FastMin(time * mStaticFadeRate, 1.f);
    } else if (time < mImageHoldEnd) {
      image = 1.f;
      mUpdate.mStaticAlpha = mUpdate.mTickerAlpha;
    } else if (time < mImageHoldEnd + mSetup.mImageFadeOutTime) {
      image = 1.f - (time - mImageHoldEnd) * mImageFadeOutRate;
      mUpdate.mStaticAlpha = mUpdate.mTickerAlpha;
    } else {
      image = 0.f;
      mUpdate.mStaticAlpha =
          mUpdate.mTickerAlpha *
          CMath::FastMax(1.f - (time - (mImageHoldEnd + mSetup.mImageFadeOutTime)) * mStaticFadeRate, 0.f);
    }
    mUpdate.mBackgroundAlpha =
        CMath::FastSinR(image * 1.5707964f) * mSetup.mImageMaxAlpha * mUpdate.mTickerAlpha;
  }
  SendRenderJobMsg(CLoadingScreenRenderJob::MakeUpdateMsg(mUpdate));
}

void CLoadingScreenIOWin::FadeOut() {
  mUpdate.mClearScreen = false;
  mTargetAlpha = 0.f;
}

bool CLoadingScreenIOWin::DoesDrawCoverScreen(const CGameDrawState&) const { return mUpdate.mTickerAlpha >= 1.f; }

bool CLoadingScreenIOWin::RequiresDraw(const CGameDrawState&) const { return IsActive(); }

void CLoadingScreenIOWin::Draw(const CGameDrawState&, const CIOWinUtils&) const {
  if (!IsActive()) {
    return;
  }
  CGameArchitectureOptions* const options = CGameArchitectureOptions::Instance();
  if (options != nullptr && mRenderJob.get() == nullptr) {
    options->Setx40(false);
  }
  if (mRenderJob.get() != nullptr) {
    mRenderJob->Execute(rstl::ncrc_ptr< CSceneProxy >());
  }
}

void CLoadingScreenIOWin::SendRenderJobMsg(const CRenderJobMsg& msg) const {
  if (mRenderJob.get() != nullptr) {
    mRenderJob->SendMsg(msg);
  }
}

void CLoadingScreenIOWin::FadeIn(EShowBackground showBackground) {
  mUpdate.mShowBackground = showBackground;
  mUpdate.mClearScreen = true;
  if (mTargetAlpha != 1.f) {
    mTargetAlpha = 1.f;
    mUpdate.mTime = 0.f;
  }
}

void CLoadingScreenIOWin::SetDeactivateMsg(NGameFlow::EGameFlowMessages message) { mDeactivateMessage = message; }
