#include "MetroidPrime/Cameras/CGameCameraMP1.hpp"

#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"

const float CGameCameraMP1::skParallelCosine = 0.999999f;

void* CGameCameraMP1::TypesMatch(int type) const {
  return type == kTI_CGameCameraMP1 ? const_cast< CGameCameraMP1* >(this) : CActorMP1::TypesMatch(type);
}

CGameCameraMP1::CGameCameraMP1(const CEntityInfoMP1& info, const CTransform4f& xf, float fovy, float nearz,
                               float farz, float aspect, TUniqueId watched, bool disableInput, int controller, bool x)
: CActorMP1(info, xf, CModelDataMP1(), CMaterialListMP1(kMT_NoStepLogic))
, mWatchedId(watched)
, mPerspective(CMatrix4f::skIdentity)
, mOriginalTransform(xf)
, mFov(fovy)
, mNear(nearz)
, mFar(farz)
, mAspect(aspect)
, mControllerIdx(0)
, mPerspectiveDirty(true)
, mDisableInput(disableInput)
, x274_(0.f)
, x278_(0.f)
, x27c_(0.f)
, x280_(fovy)
, x284_(fovy)
, mMorphballShadow(x) {
  SetRenderActive(false);
}

CGameCameraMP1::~CGameCameraMP1() {}

const CMatrix4f& CGameCameraMP1::GetPerspectiveMatrix() const {
  if (mPerspectiveDirty) {
    mPerspective = CGraphicsMath::BuildProjectionMatrix(
        SProjectionState::BuildPerspective(CAbsAngle::FromDegrees(mFov), mAspect, mNear, mFar));
    mPerspectiveDirty = false;
  }
  return mPerspective;
}

void CGameCameraMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  switch (msg) {
  case kSM_AddSplashInhabitant:
    GameLogicMP1(mgr).GetCameraManager()->SetInsideFluid(mgr, true, sender);
    break;
  case kSM_RemoveSplashInhabitant:
    GameLogicMP1(mgr).GetCameraManager()->SetInsideFluid(mgr, false, kInvalidUniqueId);
    break;
  default:
    CActorMP1::AcceptScriptMsg(msg, sender, mgr);
    break;
  }
}

void CGameCameraMP1::SetActive(bool active) {
  CActorMP1::SetActive(active);
  SetRenderActive(false);
}

CTransform4f CGameCameraMP1::ValidateCameraTransform(const CTransform4f& xf, const CTransform4f& old) {
  CTransform4f result = xf;
  if (!close_enough(xf.GetColumn(0).Magnitude(), 1.f, 0.00011920929f) ||
      !close_enough(xf.GetColumn(1).Magnitude(), 1.f, 0.00011920929f) ||
      !close_enough(xf.GetColumn(2).Magnitude(), 1.f, 0.00011920929f)) {
    result.Orthonormalize();
  }
  const float dot = CMath::Clamp(-1.f, CVector3f::Dot(xf.GetColumn(2), CVector3f::skUpVector), 1.f);
  if (__builtin_fabsf(dot) > 0.999f) {
    result = old;
  }
  if (result.Get(1, 1) < -0.2f) {
    result = CQuaternion::AxisAngle(CUnitVector3f(result.GetColumn(2)), CRelAngle::FromRadians(CMath::skPi))
                 .BuildTransform4f() *
             result;
  }
  if (!close_enough(result.Get(1, 0), 0.f, 0.00001f) && !close_enough(result.Get(1, 1), 0.f, 0.00001f)) {
    if (CVector3f(result.Get(0, 2), 0.f, result.Get(2, 2)).IsNormalizable()) {
      result = CTransform4f::LookAt(CVector3f::skZeroVector, result.GetColumn(2), CVector3f::skUpVector, 1.9073486e-06f);
    } else {
      result = old;
    }
  }
  result.SetTranslation(xf.GetTranslation());
  return result;
}

void CGameCameraMP1::ResetFOV() {
  if (x278_ > 0.f) {
    mFov = x284_;
    mPerspectiveDirty = true;
  }
  x274_ = 0.f;
  x278_ = 0.f;
}

void CGameCameraMP1::InterpolateFOV(float from, float to, float time, float delay) {
  if (time <= 0.f) {
    mFov = to;
    mPerspectiveDirty = true;
    x284_ = to;
    x274_ = 0.f;
    x278_ = 0.f;
    return;
  }
  x274_ = CMath::NeonMax(delay, 0.f);
  x27c_ = time;
  x278_ = time;
  x280_ = from;
  x284_ = to;
  mFov = from;
  mPerspectiveDirty = true;
}

void CGameCameraMP1::UpdateFOV(float dt) {
  if (x274_ > 0.f) {
    x274_ -= dt;
    return;
  }
  if (x278_ > 0.f) {
    x278_ -= dt;
    if (x278_ <= 0.f) {
      mFov = x284_;
    } else {
      mFov = x284_ + (x280_ - x284_) * CMath::Clamp(0.f, x278_ / x27c_, 1.f);
    }
    mPerspectiveDirty = true;
  }
}
