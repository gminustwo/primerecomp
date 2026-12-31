#include "MetroidPrime/Enemies/CWallCrawlerMP1.hpp"

#include "Collision/CCollidableObject.hpp"
#include "Collision/CCollidableSphere.hpp"
#include "Collision/CCollisionMaterial.hpp"
#include "Collision/CCollisionTriangle.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Physics/CPhysicsNearList.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "Kyoto/Physics/NPhysicsTypes.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CMotionStateMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CTerrainSurfaceIterator.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NGamePhysicsUtilsMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaypointMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"

static const char* const skBendingAnimation = "BendingAnimationHack";

CWallCrawlerMP1::CWallCrawlerMP1(
    EPatternedAIMP1 chr, CPatternedMP1::EFlavorType flavorType, const CEntityInfoMP1& info,
    const CTransform4f& xf, const CModelDataMP1& mData, const CPatternedInfoMP1& pInfo,
    CPatternedMP1::EMovementType moveType, CPatternedMP1::EColliderType colType,
    CBodyStateInfoMP1::EBodyType bodyType, const CActorParametersMP1& actParms,
    CKnockBackMgrMP1::ECreatureSize kbVariant, float collisionCloseMargin, float alignAngVel,
    float advanceWpRadius, float playerObstructionMinDist, CWallCrawlerMP1::EType walkerType,
    bool disableMove, float touchScale, float surfaceOffset)
: CPatternedMP1(chr, flavorType, info, xf, mData, pInfo, moveType, colType, bodyType, actParms,
                kbVariant)
, mAlignSurface(CVector3f(0.f, 0.f, 0.f), CVector3f(-1.f, 0.f, 0.f), CVector3f(0.f, 0.f, 1.f),
                CCollisionMaterial::DefaultCollisionMaterial())
, mAlignPlane(CUnitVector3f(0.f, 1.f, 0.f), 0.f)
, mColSphere(NEW CCollidableSphere(
      info.GetOwner()->GetUniqueId(), NGamePhysicsUtilsMP1::TranslateMP1Material(GetMaterialList()),
      CSphere(CVector3f(0.f, 0.f, 0.f), pInfo.GetHalfExtent()), CCollidableSphere::kTB_Unknown0))
, mCollisionCloseMargin(collisionCloseMargin)
, mAlignAngVel(alignAngVel)
, mTumbleAngle(0.f)
, mPatrolPauseRemTime(0.f)
, mAdvanceWpRadius(advanceWpRadius)
, mPlayerObstructionMinDist(playerObstructionMinDist)
, mBendingHackWeight(0.f)
, mBendingHackAnim(
      GetAnimationData()->GetAnimIdByName(string_hashed_case_l("BendingAnimationHack")))
, mWalkerType(walkerType)
, mThinkCounter(0)
, mAlignToFloor(false)
, mHasAlignSurface(false)
, mPlayerObstructed(false)
, mDisableMove(disableMove)
, mAddBendingWeight(false)
, mApplyBendingHack(false)
, mTouchScale(touchScale)
, mSurfaceOffset(surfaceOffset) {
  BodyCtrl()->SetRelativeFaceDirection(CBodyControllerMP1::kRFD_AroundUp);
}

void* CWallCrawlerMP1::TypesMatch(int type) const {
  if (type == kTI_CWallCrawlerMP1) {
    return const_cast< CWallCrawlerMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

CVector3f CWallCrawlerMP1::ProjectPointToPlane(const CVector3f& point, const CVector3f& planePoint,
                                               const CVector3f& normal) {
  return point - CVector3f::Dot(point - planePoint, normal) * normal;
}

CVector3f CWallCrawlerMP1::ProjectVectorToPlane(const CVector3f& vec, const CVector3f& planeDir) {
  return vec - CVector3f::Dot(vec, planeDir) * planeDir;
}

bool CWallCrawlerMP1::PointOnSurface(const CCollisionTriangle& surface, const CVector3f& point) {
  const CVector3f projected = ProjectPointToPlane(point, surface.GetPoint(0), surface.GetNormal());
  const CVector3f normal = surface.GetNormal();
  for (int i = 0; i < 3; ++i) {
    const CVector3f edge = surface.GetPoint((i + 2) % 3) - surface.GetPoint(i);
    const CVector3f delta = projected - surface.GetPoint(i);
    const CVector3f cross = CVector3f::Cross(delta, edge);
    if (CVector3f::Dot(normal, cross) < 0.f) {
      return false;
    }
  }
  return true;
}

void CWallCrawlerMP1::AlignToPlane(CStateManager& mgr, const CUnitVector3f& normal,
                                   float clampAngle) {
  const float dot = CVector3f::Dot(GetTransform().GetColumn(1), normal);
  if (dot < -0.999f || close_enough(dot, 1.f)) {
    return;
  }
  const CQuaternion rotation = CQuaternion::ShortestRotationArcClamped(
      GetTransform().GetColumn(1), normal, CRelAngle::FromDegrees(clampAngle));
  const CQuaternion localRotation(rotation.GetScalar(),
                                  GetTransform().TransposeRotate(rotation.GetVector()));
  const CQuaternion newRotation =
      CQuaternion::Multiply(CQuaternion::FromMatrix(GetTransform()), localRotation)
          .BuildNormalized();
  SetTransform(newRotation.BuildTransform4f(GetTranslation()));
  if (CPhysicsObject* object = PhysicsObject(mgr)) {
    object->TeleportObject(object->GetState().GetTranslation(),
                           CQuaternion::FromMatrix(GetTransform()), CPhysicsObject::kRP_Yes);
  }
}

void CWallCrawlerMP1::AlignToFloor(CStateManager& mgr, float radius, const CVector3f& newPos,
                                   float dt) {
  if (mHasAlignSurface) {
    mHasAlignSurface = PointOnSurface(mAlignSurface, newPos);
  }
  if (!mHasAlignSurface || !(mThinkCounter & 3)) {
    bool hasSurface = false;
    float margin = radius + mCollisionCloseMargin;
    const CAABox bounds(newPos - margin * CVector3f::skOneVector,
                        newPos + margin * CVector3f::skOneVector);
    NPhysicsTypes::CPhysicsNearList nearList;
    NPhysicsCollision::FindOverlap(*mgr.PhysicsWorld(), bounds, GetPhysicsObjectId(), nearList);
    CTerrainSurfaceIterator it(nearList, bounds, newPos);
    while (it.NextSurface(mgr)) {
      const rstl::optional_object< CCollisionTriangle >& triangle = it.GetTriangle();
      if (triangle.valid()) {
        const float dist = __builtin_fabsf(it.GetPlane().GetHeight(newPos));
        if (dist < margin && PointOnSurface(*triangle, newPos)) {
          margin = dist;
          mAlignSurface = *triangle;
          mAlignPlane = it.GetPlane();
          hasSurface = true;
        }
      }
    }
    mHasAlignSurface = hasSurface;
  }
  if (mHasAlignSurface) {
    AlignToPlane(mgr, mAlignSurface.GetNormal(), mAlignAngVel * dt);
    mTumbleAngle = 0.f;
    mAddBendingWeight = false;
  } else {
    const float angularVelocity =
        GetVelocityWR(mgr).Magnitude() * 57.295776f / GetColSphere().GetSphere().GetRadius();
    const float angle = angularVelocity * dt;
    const CVector3f forward = GetTransform().GetColumn(2);
    AlignToPlane(mgr, reinterpret_cast< const CUnitVector3f& >(forward), angle);
    if (GetBodyCtrl()->HasBodyState(pas::kAS_Step)) {
      BodyCtrl()->CommandMgr().DeliverCmd(CBCStepCmdMP1(pas::kSD_Down, pas::kStep_Normal));
    } else {
      mAddBendingWeight = true;
    }
    mTumbleAngle += angle;
  }
}

void CWallCrawlerMP1::PreThink(float dt, CStateManager& mgr) {
  CPatternedMP1::PreThink(dt, mgr);
  if (GetActive() && !mPlayerObstructed && mPatrolPauseRemTime <= 0.f && !mDisableMove &&
      close_enough(GetBodyCtrl()->GetPercentageFrozen(), 0.f) && mAlignToFloor) {
    const CQuaternion oldOrientation = CQuaternion::FromMatrix(GetTransform());
    const CMotionStateMP1 motion = PredictMotion(mgr, dt);
    AddMotionState(mgr, motion);
    const CQuaternion newOrientation = CQuaternion::FromMatrix(GetTransform());
    ClearForcesAndTorques(mgr);
    if (mHasAlignSurface) {
      const CVector3f position = GetTranslation();
      const float height = mAlignPlane.GetHeight(position) -
                           GetColSphere().GetSphere().GetRadius() - 0.01f - mSurfaceOffset;
      const CVector3f projected = GetTranslation() - height * mAlignPlane.GetNormal();
      SetTranslation(CVector3f::Lerp(GetTranslation(), projected, 10.f * dt));
    }
    MoveCollisionPrimitive(mgr, CVector3f::skZeroVector);
  }
}

void CWallCrawlerMP1::UpdateWPDestination(CStateManager& mgr) {
  if (CScriptWaypointMP1* waypoint =
          TCastToPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).ObjectById(mDestObj))) {
    const CVector3f position = waypoint->GetTranslation();
    const CVector3f delta = position - GetTranslation();
    if (delta.MagSquared() < mAdvanceWpRadius * mAdvanceWpRadius) {
      mDestObj = waypoint->NextWaypoint(mgr);
      if (!close_enough(waypoint->GetPause(), 0.f)) {
        mPatrolPauseRemTime = waypoint->GetPause();
        if (mWalkerType == kWT_Parasite) {
          BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
        }
      }
      GameLogicMP1(mgr).DeliverScriptMsg(waypoint, GetUniqueId(), kSM_Arrived);
    }
    SetDestPos(position);
  }
}

void CWallCrawlerMP1::Render(const CStateManager& mgr) const { CPatternedMP1::Render(mgr); }

void CWallCrawlerMP1::Think(float dt, CStateManager& mgr) {
  CPatternedMP1::Think(dt, mgr);
  if (mBendingHackAnim == -1) {
    return;
  }
  if (mAddBendingWeight) {
    if (mBendingHackWeight < 1.f) {
      const float speed = GetVelocityWR(mgr).Magnitude();
      const float weight = dt * speed / 0.6f;
      mBendingHackWeight += weight;
      if (mBendingHackWeight >= 1.f) {
        mBendingHackWeight = 1.f;
      }
    }
  } else if (mBendingHackWeight > 0.f) {
    const float speed = GetVelocityWR(mgr).Magnitude();
    const float weight = dt * speed / 1.5f;
    mBendingHackWeight -= weight;
    if (mBendingHackWeight <= 0.f) {
      mBendingHackWeight = 0.f;
    }
  }
  if (mBendingHackWeight > 0.f || mApplyBendingHack) {
    if (mBendingHackWeight > 0.0001f) {
      AnimationData()->AddAdditiveAnimation(mBendingHackAnim, mBendingHackWeight, true, false);
      mApplyBendingHack = true;
    } else {
      AnimationData()->DelAdditiveAnimation(mBendingHackAnim);
      mApplyBendingHack = false;
    }
  }
}

rstl::ncrc_ptr< CCollidableObject > CWallCrawlerMP1::GetCollisionPrimitive() const {
  return mColSphere;
}

rstl::optional_object< CAABox > CWallCrawlerMP1::GetTouchBounds() const {
  return GetBaseBoundingBox().GetTransformedAABox(GetPrimitiveTransform() *
                                                  CTransform4f::Scale(mTouchScale));
}
