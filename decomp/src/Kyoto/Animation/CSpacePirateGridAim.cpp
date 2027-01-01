#include "Kyoto/Animation/CSpacePirateGridAim.hpp"

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Animation/CAnimMath.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/Animation/CTimeMath.hpp"
#include "Kyoto/Math/CEulerAnglesD.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CQuaternionD.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "libm.h"

const CStringHashedCase CSpacePirateGridAim::skStaticName = string_hashed_case_l("SpacePirateGridAim");

int CResolvableHashedNodeId::SolveNodeId(const CChar& chr, NAnim::EAttrSpace space) const {
  return mNode = chr.GetNodeIdByHash(mHash, space);
}

// The angle between two directions in degrees.
static inline float GetAngle(const CVector3f& a, const CVector3f& b) {
  return float(acos(CVector3f::Dot(a, b))) * 57.295776f;
}

CSpacePirateGridAim::CSpacePirateGridAim()
: CCharSolver(skStaticName)
, mAimAtCamera(true)
, mUpdateTime(1.f)
, mAimWorld(0.f, 0.f, 0.f)
, mAimLocal(0.f, 0.f, 0.f)
, mGun(string_hashed_case_l("R_gun_LCTR").GetHash())
, mElbow(string_hashed_case_l("R_elbow").GetHash())
, mStabilizer(string_hashed_case_l("arm_r_stabilizer_bind").GetHash())
, mAimX(string_hashed_case_l("AimX").GetHash())
, mAimY(string_hashed_case_l("AimY").GetHash())
, mGridX(0.f)
, mGridY(0.f)
, mFadeTime(17.f)
, mFadeLeft(0.f)
, xa8_(1.f)
, mPrevDirection(CVector3f::skForwardVector)
, mTarget(CVector3f::skForwardVector)
, mDirection(CVector3f::skForwardVector)
, mStarting(false)
, mStopping(false)
, mLost(false)
, xd3_(false)
, mFadeMode(kFM_Off)
, mMaxAngle(130.f)
, mMaxAngleLost(118.f)
, mLimitAngle(90.f)
, mSpeed(16.f)
, mMinDistance(1.45f)
, mMinDistanceLost(2.5f) {}

CSpacePirateGridAim::~CSpacePirateGridAim() {}

inline bool CSpacePirateGridAim::SNode::Solve(const CChar& chr) {
  int found = 0;
  found += (x4_ = chr.GetNodeIdByHash(mHash, NAnim::EAttrSpace(0))) != -1;
  found += (mRelNode = chr.GetNodeIdByHash(mHash, NAnim::EAttrSpace(2))) != -1;
  found += (mAbsNode = chr.GetNodeIdByHash(mHash, NAnim::EAttrSpace(3))) != -1;
  return found != 0;
}

bool CSpacePirateGridAim::Init(const CChar* chr) {
  if (chr == nullptr) {
    return false;
  }
  if (!mGun.Solve(*chr) || !mElbow.Solve(*chr) || !mStabilizer.Solve(*chr)) {
    return false;
  }
  return mAimX.GetNodeId(*chr, NAnim::EAttrSpace(3)) != -1 && mAimY.GetNodeId(*chr, NAnim::EAttrSpace(3)) != -1;
}

void CSpacePirateGridAim::SetAimWorldPosition(const CVector3f& position) {
  mAimAtCamera = false;
  mUpdateTime = 0.f;
  mAimWorld = position;
}

void CSpacePirateGridAim::SetUpdateTime(float seconds) {
  mUpdateTime = CTimeMath::Round(CTimeMath::skNativeRate32 * seconds);
}

CSpacePirateGridAim::EFadeMode CSpacePirateGridAim::DetermineFadeMode() {
  return mLost || mStopping ? kFM_Out : IsEnabled() ? kFM_In : kFM_Off;
}

inline void CSpacePirateGridAim::SetFadeMode(EFadeMode mode, float left) {
  if (mode != mFadeMode) {
    if (mFadeMode == kFM_Off) {
      mFadeLeft = mFadeTime;
      xd3_ = true;
    } else {
      mFadeLeft = mFadeTime - left;
    }
    mFadeMode = mode;
  }
}

bool CSpacePirateGridAim::UpdateFadeMode(float dt) {
  const float left = mFadeLeft; // what a change of the mode goes by, without this step
  if (dt > 0.f && left > 0.f) {
    mFadeLeft = CTimeMath::Round(left - dt);
    if (mFadeLeft <= 0.f) {
      mFadeLeft = 0.f;
      mStarting = false;
      if (mStopping) {
        mFadeMode = kFM_Off;
        mStopping = false;
        SetIsEnabled(false);
        return false;
      }
    }
  }
  SetFadeMode(DetermineFadeMode(), left);
  return true;
}

bool CSpacePirateGridAim::Start() {
  CCharSolver::Start();
  mStarting = true;
  mStopping = false;
  SetFadeMode(DetermineFadeMode(), mFadeLeft);
  return true;
}

bool CSpacePirateGridAim::Stop(bool now) {
  if (IsEnabled()) {
    mStarting = false;
    mStopping = true;
    if (mFadeMode != kFM_Out) {
      mFadeLeft = mFadeTime;
      mFadeMode = kFM_Out;
    }
    if (now) {
      mFadeMode = kFM_Off;
      mFadeLeft = 0.f;
      SetIsEnabled(false);
    }
  }
  return true;
}

bool CSpacePirateGridAim::Update(CChar& chr, float dt) {
  if (!IsEnabled()) {
    return false;
  }
  if (dt == 0.f) {
    return true;
  }
  if (!ProcessLooking(chr, dt)) {
    mLost = true;
  }
  if (!UpdateFadeMode(dt)) {
    return false;
  }
  const float left = mFadeLeft / mFadeTime;
  const float t = CMath::Clamp(0.f, mFadeMode == kFM_Out ? left : 1.f - left, 1.f);
  mDirection = CVector3f::Lerp(CVector3f::skForwardVector, mTarget, t);
  mDirection.Normalize();
  CQuaternion rotation;
  if (!CAnimMath::ShortestArc_SafePreNorm(rotation, CVector3f::skForwardVector, mDirection)) {
    return false;
  }
  mPrevDirection = mDirection;
  const CVector3d angles =
      CEulerAnglesD::FromQuaternionD(CQuaternionD(rotation), kERO_ZYX).GetRotationVectorAsDegrees();
  const float x = float(angles.GetY()) / -90.f;
  const float y = float(angles.GetX()) / -90.f;
  mGridX = LimitGridMotion(mGridX, x, dt);
  mGridY = LimitGridMotion(mGridY, y, dt);
  chr.SetReal32Value(mAimX.GetNodeId(chr, NAnim::EAttrSpace(3)), mGridX);
  chr.SetReal32Value(mAimY.GetNodeId(chr, NAnim::EAttrSpace(3)), mGridY);
  return true;
}

bool CSpacePirateGridAim::ProcessLooking(CChar& chr, float dt) {
  if (mAimAtCamera) {
    mAimWorld = CParticleGen::GetCameraTransformById(1).GetTranslation();
  }
  mAimLocal = chr.GetModelToWorld().GetInverse() * mAimWorld;
  const CCharPose& pose = chr.GetPose();
  CTransform4f arm = *pose.GetTransformPtr(mStabilizer.mAbsNode);
  arm.SetTranslation(pose.GetTransformPtr(mElbow.mAbsNode)->GetTranslation());
  const CVector3f local = arm.GetInverse() * mAimLocal;
  const float distance =
      CMath::SqrtF(local.GetX() * local.GetX() + local.GetY() * local.GetY() * 0.f + local.GetZ() * local.GetZ());
  if (distance < (mLost ? mMinDistanceLost : mMinDistance)) {
    return false;
  }
  const CVector3f direction = local.AsNormalized();
  const float angle = GetAngle(direction, CVector3f::skForwardVector);
  if (angle > (mLost ? mMaxAngleLost : mMaxAngle)) {
    return false;
  }
  mTarget = direction;
  if (angle > mLimitAngle) {
    mTarget = CVector3f::Lerp(CVector3f::skForwardVector, direction, mLimitAngle / angle);
  }
  const float change = GetAngle(mPrevDirection, mTarget);
  const float step = mSpeed * dt;
  if (change > step) {
    mTarget = CVector3f::Lerp(mPrevDirection, mTarget, step / change);
    mTarget.Normalize();
  }
  mLost = false;
  return true;
}

float CSpacePirateGridAim::LimitGridMotion(float from, float to, float dt) {
  const float step = mSpeed * dt / 90.f;
  const float change = __builtin_fabsf(to - from);
  if (change <= step) {
    return to;
  }
  const float t = step / change;
  return (1.f - t) * from + t * to;
}

bool CSpacePirateGridAim::Process(CChar& chr) {
  if (mAimAtCamera) {
    return Update(chr, mUpdateTime);
  }
  return true;
}

rstl::intrusive_ptr< CCharSolver > CSpacePirateGridAim::Create(const CChar* chr) {
  void* const memory = CMemoryPooled::AllocPooled(sizeof(CSpacePirateGridAim), true, IAllocator::ECategory(10), nullptr);
  rstl::intrusive_ptr< CCharSolver > solver(new (memory) CSpacePirateGridAim());
  if (!static_cast< CSpacePirateGridAim* >(solver.get())->Init(chr)) {
    return rstl::intrusive_ptr< CCharSolver >();
  }
  return solver;
}
