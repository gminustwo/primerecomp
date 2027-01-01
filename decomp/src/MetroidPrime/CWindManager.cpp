#include "MetroidPrime/CWindManager.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CWindWakerGOC.hpp"
#include "MetroidPrime/NBlendUtils.hpp"
#include "MetroidPrime/NWind.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGlobalWindData.hpp"

CWindManager::CWindManager(CStateManager& mgr) : mImpulses(2, SRequest()), mStateTime(0.f) {
  if (mgr.GetType() == NStateManager::EStateManagerType(1)) {
    mNode = NSceneNodeProxy::make_scene_node_proxy_ptr(
        CWindContextSceneNodeProxy::Build(mgr.SceneManager()->GetMasterScene(), "CWindManager", true, 0));
  }
}

void CWindManager::Update(CStateManager& mgr, float dt) {
  if (mNode) {
    mState = SRequest();
    mImpulses[0] = SRequest();
    mImpulses[1] = SRequest();
  }
}

void CWindManager::AfterAllUpdates(CStateManager& mgr, float dt) {
  if (mNode) {
    SWindExternalData& wind = mNode->Wind();
    DoWindStateAnimation(mgr, wind, dt);
    DoWindImpulseAnimation(mgr, wind);
  }
}

void CWindManager::DoWindStateAnimation(CStateManager& mgr, SWindExternalData& wind, float dt) {
  const CWindWakerGOC* waker =
      CWindWakerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mState.mWaker));
  if (waker != nullptr) {
    const CMayaSpline& strength = waker->GetGlobalWindData().mSpline;
    const float duration = strength.GetDuration();
    if (duration > 0.f) {
      const float time = mStateTime + dt;
      mStateTime = time - duration * float(int(1.f / duration * time));
    } else {
      mStateTime = 0.f;
    }
    const float now = strength.EvaluateAt(mStateTime, nullptr);
    CVector3f direction(0.f, 0.f, 1.f);
    const int from = waker->GetGlobalWindData().mGlobalWindDirection;
    if (from == 1) {
      direction = waker->GetGlobalWindData().x0_;
    } else if (from == 0) {
      direction = waker->EntityGOC()->Placement().mTransform.GetColumn(2);
    }
    wind.mDirection = direction;
    wind.mStrength = now;
  } else {
    wind.mDirection = CVector3f(0.f, 0.f, -1.f);
    wind.mStrength = 0.3f;
  }
  mNotifyWindVelocity.Send(mgr, CVector3f(wind.mStrength * wind.mDirection.GetX(),
                                          wind.mStrength * wind.mDirection.GetY(),
                                          wind.mStrength * wind.mDirection.GetZ()));
}

// A gust swells, then it goes down.
static inline void AnimateImpulse(NWind::SWindImpulseTrackingData& impulse) {
  const SLdrWindImpulseData& data = impulse.mData;
  if (impulse.mTime < data.x20_) {
    const float t = NBlendUtils::LinearInterpolant(0.f, impulse.mTime, data.x20_);
    const float s = CMath::FastSinR(t * 1.5707964f);
    impulse.xc_ = data.x30_ + s * (data.x34_ - data.x30_);
    impulse.x10_ = data.x3c_ + s * (data.x40_ - data.x3c_);
  } else {
    const float t = NBlendUtils::LinearInterpolant(0.f, impulse.mTime - data.x20_, data.x24_);
    const float s = CMath::FastSinR(t * 3.1415927f + -1.5707964f);
    const float c = CMath::FastCosR((t + t) * 4.712389f + 1.5707964f);
    if (t < 0.5f) {
      impulse.xc_ = data.x34_;
      impulse.x10_ = data.x40_ + c * (data.x3c_ - data.x40_);
    } else {
      impulse.xc_ = data.x34_ + s * (data.x30_ - data.x34_);
      impulse.x10_ = data.x3c_;
    }
  }
}

void CWindManager::DoWindImpulseAnimation(CStateManager& mgr, SWindExternalData& wind) {
  for (int i = 0; i < 2; ++i) {
    SWindExternalImpulseData& out = wind.mImpulses[i];
    const CWindWakerGOC* waker =
        CWindWakerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mImpulses[i].mWaker));
    if (waker == nullptr) {
      out.mPosition = CVector3f(0.f, 0.f, 0.f);
      out.mScale = CVector3f(0.f, 0.f, 0.f);
      out.x18_ = 0.f;
      out.x1c_ = 0.f;
      out.x20_ = 0.f;
      out.x24_ = 0.f;
      continue;
    }
    NWind::SWindImpulseTrackingData& impulse =
        const_cast< CWindWakerGOC* >(waker)->Impulse(NWind::EWindImpulseChannel(i));
    AnimateImpulse(impulse);
    out.mPosition = impulse.mPosition;
    out.mScale = impulse.mData.xc_;
    out.x18_ = impulse.xc_;
    out.x1c_ = impulse.mData.x38_ * impulse.xc_;
    out.x20_ = impulse.x10_;
    out.x24_ = impulse.mData.x28_;
  }
}

void CWindManager::Shutdown() { mNode = rstl::ncrc_ptr< CWindContextSceneNodeProxy >(); }

void CWindManager::PushWindState(const CWindWakerGOC& waker) {
  const TUniqueId id = waker.GetUniqueId();
  const float priority = waker.GetGlobalWindData().x48_;
  if (priority > mState.mPriority) {
    mState.mWaker = id;
    mState.mPriority = priority;
  }
}

void CWindManager::PushWindImpulse(const CWindWakerGOC& waker, NWind::EWindImpulseChannel channel) {
  const TUniqueId id = waker.GetUniqueId();
  const float priority = waker.GetImpulse(channel).mData.x1c_;
  SRequest& request = mImpulses[channel];
  if (priority > request.mPriority) {
    request.mWaker = id;
    request.mPriority = priority;
  }
}

rstl::single_ptr< ISlot > CWindManager::ConnectNotifyWindVelocitySignal(TNotifyWindVelocityCallback callback) {
  return mNotifyWindVelocity.Connect(callback);
}
