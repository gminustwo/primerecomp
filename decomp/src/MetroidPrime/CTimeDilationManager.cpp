#include "MetroidPrime/CTimeDilationManager.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CGameArchitectureSupport.hpp"

uint CTimeScaleRequest::sNextId = 1;

CTimeScaleRequest::CTimeScaleRequest(float scale, float duration, float blendIn, float blendOut, float currentScale)
: mId(sNextId++)
, mScale(scale + -0.01f >= 0.f ? scale : 0.01f)
, mDuration(duration)
, mBlendIn(blendIn)
, mBlendOut(blendOut)
, mFrom(currentScale)
, mTo(scale)
, mCurrent(currentScale)
, mTimeLeft(blendIn)
, mState(kS_BlendIn) {}

void CTimeScaleRequest::UpdateTime(float dt, float currentScale) {
  mTimeLeft -= dt;
  if (!(mTimeLeft <= 0.f)) {
    return;
  }
  if (mState == kS_BlendIn) {
    mState = kS_Hold;
    mCurrent = mScale;
    const float hold = mDuration - (mBlendIn + mBlendOut);
    mTimeLeft += hold >= 0.f ? hold : 0.f;
  } else if (mState == kS_Hold) {
    mTimeLeft += mBlendOut;
    mState = kS_BlendOut;
    mTo = 1.f;
    mFrom = currentScale;
  }
}

bool CTimeScaleRequest::ReadyToExpire() const { return mTimeLeft <= 0.f && mState == kS_BlendOut; }

float CTimeScaleRequest::BlendTimeScale() {
  if (mState == kS_Hold) {
    mCurrent = mScale;
  } else {
    mCurrent = mFrom + GetFilteredBlendScalar() * (mTo - mFrom);
  }
  return mCurrent;
}

float CTimeScaleRequest::GetFilteredBlendScalar() const {
  if (mState == kS_Hold) {
    return 1.f;
  }
  const float duration = mState == kS_BlendIn ? mBlendIn : mBlendOut;
  const float part = 1.f - CMath::Clamp(0.f, mTimeLeft, duration) / duration;
  return CMath::FastSinR(part * 3.1415927f + -1.5707964f) * 0.5f + 0.5f;
}

void CTimeScaleRequest::ForceBlendOut(float currentScale) {
  if (mState == kS_Hold) {
    mTimeLeft = 0.f;
  } else if (mState == kS_BlendIn) {
    mTimeLeft = mBlendOut * GetFilteredBlendScalar();
    const float scalar = GetFilteredBlendScalar();
    if (!(__builtin_fabsf(1.f - scalar) < 0.00001f)) {
      const float from = (currentScale - scalar * mTo) / (1.f - scalar);
      mFrom = from >= 0.f ? from : 0.f;
    }
    mTo = 1.f;
    mState = kS_BlendOut;
  }
}

rstl::single_ptr< ISlot > CTimeScaleRequest::ConnectToOnRequestCompleteSignal(const TCompleteCallback& callback) {
  return mOnComplete.Connect(callback);
}

void CTimeScaleRequest::Emit(CStateManager& mgr, ERequestCompletionReason reason) { mOnComplete.Send(mgr, reason); }

CTimeDilationManager::CTimeDilationManager()
: mTimeScale(1.f), mTimeStep(CGameArchitectureSupport::GetSimulationTimeStep()) {}

uint CTimeDilationManager::RequestTimeScale(float scale, float duration, float blendIn, float blendOut) {
  if (mRequests.size() >= 8) {
    return 0;
  }
  mRequests.emplace_back(CTimeScaleRequest(scale, duration, blendIn, blendOut, mTimeScale));
  return mRequests.back().GetId();
}

void CTimeDilationManager::ForceBlendOutTimeScale(uint id) {
  CTimeScaleRequest* request = TimeScaleRequestById(id);
  if (request != mRequests.end()) {
    request->ForceBlendOut(mTimeScale);
  }
}

CTimeScaleRequest* CTimeDilationManager::TimeScaleRequestById(uint id) {
  if (id != 0) {
    for (CTimeScaleRequest* it = mRequests.begin(); it != mRequests.end(); ++it) {
      if (it->GetId() == id) {
        return it;
      }
    }
  }
  return mRequests.end();
}

void CTimeDilationManager::StopTimeScale(CStateManager& mgr, uint id) {
  CTimeScaleRequest* request = TimeScaleRequestById(id);
  if (request != mRequests.end()) {
    request->Emit(mgr, CTimeScaleRequest::kRCR_Unknown1);
    mRequests.erase(request, request + 1);
  }
}

int CTimeDilationManager::GetTimeScaleState(uint id) const {
  const CTimeScaleRequest* request = GetTimeScaleRequestById(id);
  return request != mRequests.end() ? request->GetState() : -1;
}

const CTimeScaleRequest* CTimeDilationManager::GetTimeScaleRequestById(uint id) const {
  if (id != 0) {
    for (const CTimeScaleRequest* it = mRequests.begin(); it != mRequests.end(); ++it) {
      if (it->GetId() == id) {
        return it;
      }
    }
  }
  return mRequests.end();
}

void CTimeDilationManager::Update(CStateManager& mgr, float dt) {
  for (CTimeScaleRequest* it = mRequests.begin(); it != mRequests.end(); ++it) {
    it->UpdateTime(dt, mTimeScale);
  }
  for (CTimeScaleRequest* it = mRequests.begin(); it != mRequests.end();) {
    if (it->ReadyToExpire()) {
      it->Emit(mgr, CTimeScaleRequest::kRCR_Unknown0);
      it = mRequests.erase(it, it + 1);
    } else {
      ++it;
    }
  }
  float scale = 1.f;
  for (CTimeScaleRequest* it = mRequests.begin(); it != mRequests.end(); ++it) {
    if (it->BlendTimeScale() < scale) {
      scale = it->BlendTimeScale();
    }
  }
  mTimeScale = scale;
  mTimeStep = dt;
}

rstl::single_ptr< ISlot >
CTimeDilationManager::ConnectToOnRequestCompleteSignal(uint id,
                                                       const CTimeScaleRequest::TCompleteCallback& callback) {
  for (CTimeScaleRequest* it = mRequests.begin(); it != mRequests.end(); ++it) {
    if (it->GetId() == id) {
      return it->ConnectToOnRequestCompleteSignal(callback);
    }
  }
  return rstl::single_ptr< ISlot >();
}
