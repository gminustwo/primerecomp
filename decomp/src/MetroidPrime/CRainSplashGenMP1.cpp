#include "MetroidPrime/CRainSplashGenMP1.hpp"

#include "Kyoto/Animation/CAnimRenderData.hpp"
#include "Kyoto/Graphics/ISkinnedModelSurfaceDataMPT.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "MetroidPrime/CEnvFxManagerMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"

CRainSplashGenMP1::CSplash::CSplash()
: mPos(CVector3f::skZeroVector), mNormal(CVector3f::skZeroVector), mTime(0.f), mSpeed(0.f), mActive(false) {}

void CRainSplashGenMP1::CSplash::Reset(const CVector3f& pos, const CVector3f& normal) {
  mPos = pos;
  mNormal = normal;
  mTime = 0.f;
  mSpeed = 0.f;
  mActive = true;
}

void CRainSplashGenMP1::CSplash::Update(float dt, CStateManager& mgr) {
  if (!mActive) {
    return;
  }
  if (mSpeed < 4.f) {
    const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->CurrentArea();
    if (area && mgr.GetScriptMsgsAllowed()) {
      mSpeed = area->Random().RangeF(4.f, 8.f);
    }
  }
  if (mTime < 0.8f) {
    mTime += mSpeed * dt;
  } else {
    mActive = false;
  }
}

bool CRainSplashGenMP1::CSplash::IsActive() const { return mActive; }

CRainSplashGenMP1::CRainSplashGenMP1(const CVector3f& scale, int maxSplashes, int genRate, float minZ,
                                     float alpha)
: mRandom(99)
, mScale(scale)
, mGenerateTimer(0.f)
, mDt(0.f)
, mMinZ(minZ)
, mAlpha(alpha > 1.f ? 255.f : alpha * 255.f)
, mCurPoint(0)
, mQueueTail(0)
, mQueueHead(0)
, mQueueSize(0)
, mGenRate(genRate > maxSplashes ? maxSplashes : genRate)
, x48_0_(false)
, mRaining(true) {
  mSplashes.reserve(maxSplashes);
  for (int i = 0; i < maxSplashes; ++i) {
    mSplashes.push_back(CSplash());
  }
}

void CRainSplashGenMP1::AddSplash(const CVector3f& pos, const CVector3f& normal) {
  if (mQueueTail >= mSplashes.size()) {
    mQueueTail = 0;
  }
  mSplashes[mQueueTail].Reset(pos, normal);
  ++mQueueSize;
  ++mQueueTail;
}

void CRainSplashGenMP1::GeneratePoints(rstl::ncrc_ptr< ISkinnedModelSurfaceDataMPT >& surface,
                                       const CTransform4f& xf, const CAnimRenderDataRef& renderData) {
  if (!mRaining || !(mGenerateTimer > mGenerateInterval)) {
    return;
  }
  SModelSurfaceSampleMPT sample;
  for (int i = 0; i < mGenRate && mQueueSize < mSplashes.size(); ++i) {
    if (surface->GetNextSurfaceSampleTowardDirection(
            16, static_cast< const CUnitVector3f& >(CVector3f::skUpVector), 0.1f, mRandom, renderData, xf,
            sample)) {
      AddSplash(sample.mPosition, sample.mNormal.AsNormalizedOrZero());
    }
  }
  mGenerateTimer = 0.f;
}

void CRainSplashGenMP1::UpdateSplashList(float dt, CStateManager& mgr, int start, int end) {
  for (int i = start; i < end; ++i) {
    CSplash& splash = mSplashes[i];
    splash.Update(dt, mgr);
    if (!splash.IsActive()) {
      --mQueueSize;
      ++mQueueHead;
      if (mQueueHead >= mSplashes.size()) {
        mQueueHead = 0;
      }
    }
  }
}

void CRainSplashGenMP1::UpdateSplashes(float magnitude, float dt, CStateManager& mgr) {
  mGenerateTimer += dt;
  mGenerateInterval = 1.f / (70.f * magnitude);
  if (mQueueSize > 0) {
    if (mQueueTail <= mQueueHead) {
      UpdateSplashList(dt, mgr, mQueueHead, mSplashes.size());
      UpdateSplashList(dt, mgr, 0, mQueueTail);
    } else {
      UpdateSplashList(dt, mgr, mQueueHead, mQueueTail);
    }
  }
}

void CRainSplashGenMP1::Update(float dt, CStateManager& mgr) {
  const CEnvFxManagerMP1& envFx = *GameLogicMP1(mgr).GetEnvFxManager();
  mDt = dt;
  mRaining = false;
  if (envFx.IsSplashActive() && envFx.GetRainMagnitude() > 0.f &&
      GameLogicMP1(mgr).GetEnvFxManager()->IsEffectActive(NGameAreaMP1::kEFX_Rain)) {
    UpdateSplashes(envFx.GetRainMagnitude(), dt, mgr);
    mRaining = true;
  }
}

void CRainSplashGenMP1::Render(const CStateManager&, const CTransform4f&) const {}
