#include "MetroidPrime/CBoneTrackingMP1.hpp"

#include "Kyoto/Animation/CSegId.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/string.hpp"

CBoneTrackingMP1::CBoneTrackingMP1(const CAnimDataMP1& animData, const rstl::string& bone,
                                   float maxTrackingAngle, float angSpeed, uint flags)
: mRotation(CQuaternion::sNoRotation)
, x10_(0.f)
, mSegId(animData.GetLocatorSegId(bone))
, mTime(0.f)
, mMaxTrackingAngle(maxTrackingAngle)
, mAngSpeed(angSpeed)
, mTarget(kInvalidUniqueId)
, mActive(false)
, mHasTrackedRotation(false)
, mNoParent(flags & kBTF_NoParent)
, mNoParentOrigin(flags & kBTF_NoParentOrigin)
, mPitchOnly(flags & kBTF_PitchOnly)
, mParentIk(flags & kBTF_ParentIk) {}

void CBoneTrackingMP1::Update(float dt) { mTime += dt; }

void CBoneTrackingMP1::PreRender(const CStateManager& mgr, CAnimDataMP1& animData,
                                 const CTransform4f& xf, const CVector3f& scale,
                                 const CBodyControllerMP1& controller) {
  const CPatternedMP1* patterned = TCastToPtr< CPatternedMP1 >(controller.GetOwner());
  PreRender(mgr, animData, xf, scale,
            controller.GetBodyStateInfo().ApplyHeadTracking() &&
                (!patterned || patterned->ApplyBoneTracking()));
}

void CBoneTrackingMP1::PreRender(const CStateManager& mgr, CAnimDataMP1& animData,
                                 const CTransform4f& xf, const CVector3f& scale, bool tracking) {
  if (mSegId.GetId() != 0) {
    const CActorMP1* target =
        TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(mTarget));
    if (mActive && tracking && (target || mTargetPosition.valid())) {
      mHasTrackedRotation = true;
      const CSegId bone = mNoParent ? mSegId : animData.Pose_GetBoneParent(mSegId);
      CTransform4f parentXf = CTransform4f::skIdentity;
      animData.Pose_BuildTransform(bone, parentXf);
      CVector3f position = parentXf.GetTranslation();
      if (mNoParentOrigin && !mNoParent) {
        CTransform4f boneXf = CTransform4f::skIdentity;
        animData.Pose_BuildTransform(mSegId, boneXf);
        position = boneXf.GetTranslation();
      }
      parentXf.SetTranslation(CVector3f::ByElementMultiply(position, scale));
      const CTransform4f finalXf = xf * parentXf;
      const CVector3f targetPosition = target ? target->GetAimPosition(mgr, 0.f) : *mTargetPosition;
      CVector3f localDir =
          finalXf.TransposeRotate(targetPosition - finalXf.GetTranslation()).AsNormalized();
      if (mPitchOnly) {
        // Still the z-up axes of the GameCube game
        localDir.SetY(
            CMath::SqrtF(localDir.GetX() * localDir.GetX() + localDir.GetY() * localDir.GetY()));
        localDir.SetX(0.f);
      }
      if (mParentIk) {
        const float negativeElevation = -parentXf.Get(2, 2);
        const CVector3f ikBase(0.f, CMath::SqrtF(1.f - parentXf.Get(2, 2) * parentXf.Get(2, 2)),
                               negativeElevation);
        const float angle =
            CMath::FastMin(CVector3f::GetAngleDiff(ikBase, localDir), mMaxTrackingAngle);
        localDir = CVector3f::Slerp(ikBase, localDir, CRelAngle::FromRadians(angle));
      } else {
        const float angle = CMath::FastMin(
            CVector3f::GetAngleDiff(CVector3f::skForwardVector, localDir), mMaxTrackingAngle);
        localDir =
            CVector3f::Slerp(CVector3f::skForwardVector, localDir, CRelAngle::FromRadians(angle));
      }
      const CVector3f currentDir = mRotation.Transform(CVector3f::skForwardVector);
      const float angle = CVector3f::GetAngleDiff(currentDir, localDir);
      const float clampedAngle = CMath::FastMin(angle, mTime * mAngSpeed);
      if (clampedAngle > 1.e-5f) {
        const CQuaternion rotation =
            CQuaternion::LookAt(CUnitVector3f(CVector3f::skForwardVector), CUnitVector3f(localDir),
                                CRelAngle::FromRadians(6.2831855f));
        mRotation = CQuaternion::SlerpLocal(mRotation, rotation, clampedAngle / angle);
      }
      animData.Pose_SetSegRotation(mSegId, mRotation);
    } else if (mHasTrackedRotation) {
      const CVector3f currentDir = mRotation.Transform(CVector3f::skForwardVector);
      const CQuaternion rotation = animData.Pose_GetSegRotation(mSegId);
      const CVector3f animationDir = rotation.Transform(CVector3f::skForwardVector);
      const float angle = CVector3f::GetAngleDiff(currentDir, animationDir);
      const float maxAngleDelta = mTime * mAngSpeed;
      const float clampedAngle = CMath::FastMin(angle, maxAngleDelta);
      if (clampedAngle > 0.5f * maxAngleDelta) {
        mRotation = CQuaternion::SlerpLocal(mRotation, rotation, clampedAngle / angle);
        animData.Pose_SetSegRotation(mSegId, mRotation);
      } else {
        mHasTrackedRotation = false;
        mRotation = rotation;
      }
    } else {
      mRotation = animData.Pose_GetSegRotation(mSegId);
    }
  }
  mTime = 0.f;
}

void CBoneTrackingMP1::SetActive(bool active) { mActive = active; }

void CBoneTrackingMP1::SetTarget(TUniqueId target) { mTarget = target; }

void CBoneTrackingMP1::ClearTarget() { mTarget = kInvalidUniqueId; }

TUniqueId CBoneTrackingMP1::GetTarget() const { return mTarget; }

void CBoneTrackingMP1::SetTargetPosition(const CVector3f& target) { mTargetPosition = target; }

void CBoneTrackingMP1::ClearTargetPosition() { mTargetPosition.clear(); }

void CBoneTrackingMP1::SetPitchOnly(bool pitchOnly) { mPitchOnly = pitchOnly; }

void CBoneTrackingMP1::DrawDebugInfo(const CAnimDataMP1&, const CTransform4f&, const CVector3f&,
                                     const CStateManager&) const {}
