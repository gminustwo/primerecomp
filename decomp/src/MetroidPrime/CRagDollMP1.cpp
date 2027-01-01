#include "MetroidPrime/CRagDollMP1.hpp"

#include "Collision/CCollidableSphere.hpp"
#include "Collision/CCollisionInfoList.hpp"
#include "Collision/CCollisionMaterial.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharSolver.hpp"
#include "Kyoto/Animation/CSegId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/NCollisionRayCast.hpp"
#include "Kyoto/Physics/CPhysicsNearList.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "Kyoto/Physics/NPhysicsTypes.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArchitectureSupport.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CRagdollSolverMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"

#include <float.h>

static const CMaterialFilterMP1 skMaterialFilter = CMaterialFilterMP1::MakeIncludeExclude(
    CMaterialListMP1(kMT_Solid, kMT_AIBlock), CMaterialListMP1(kMT_Player, kMT_Character));
static const CMaterialFilterMP1 skNoAiMaterialFilter =
    CMaterialFilterMP1::MakeIncludeExclude(CMaterialListMP1(kMT_Solid), CMaterialListMP1(kMT_Player, kMT_Character));
static const CIncludeExcludeCollisionFilterMP1 skFilter(skMaterialFilter);
static const CIncludeExcludeCollisionFilterMP1 skNoAiFilter(skNoAiMaterialFilter);

CRagDollMP1::CRagDollMP1(const rstl::intrusive_ptr< CCharSolver >& solver, float normalGravity, float floatingGravity,
                         float overTime, uint flags)
: mSolver(solver)
, mNormalGravity(normalGravity)
, mFloatingGravity(floatingGravity)
, mImpactCount(0)
, mOverTimer(overTime)
, mImpactVel(0.f)
, mAverageVel(0.f, 0.f, 0.f)
, mAngTimer(0.f)
, mPrevMovingSlowly(false)
, mOver(false)
, mPrimed(false)
, mContinueSmallMovements((flags & 1) != 0)
, mNoOverTimer((flags & 2) != 0)
, mNoAiCollision((flags & 4) != 0) {}

CRagDollMP1::~CRagDollMP1() {}

void CRagDollMP1::SatisfyWorldConstraintsOnConstruction(CStateManager& mgr) {
  for (int i = 0; i < mParticles.size(); ++i) {
    mParticles[i].mImpactPending = true;
  }
  SatisfyWorldConstraints(mgr, 2);
  RS14_ClearVelocity();
}

bool CRagDollMP1::SatisfyWorldConstraints(CStateManager& mgr, int pass) {
  CAABox bounds = CAABox::skInvertedBox;
  for (int i = 0; i < mParticles.size(); ++i) {
    if (pass == 1 || mParticles[i].mImpactPending) {
      const float radius = mParticles[i].mRadius;
      const CVector3f extent(radius, radius, radius);
      bounds.AccumulateBounds(mParticles[i].mPrevPos - extent);
      bounds.AccumulateBounds(mParticles[i].mPrevPos + extent);
      bounds.AccumulateBounds(mParticles[i].mCurPos - extent);
      bounds.AccumulateBounds(mParticles[i].mCurPos + extent);
    }
  }
  const CPhysicsWorld& world = *mgr.PhysicsWorld();
  NPhysicsTypes::CPhysicsNearList nearList;
  NPhysicsCollision::FindOverlap(world, bounds, kInvalidPhysicsObjectId, nearList);
  bool collided = false;
  for (int i = 0; i < mParticles.size(); ++i) {
    if (pass == 1 || mParticles[i].mImpactPending) {
      CVector3f delta = mParticles[i].mCurPos - mParticles[i].mPrevPos;
      const float magnitude = delta.Magnitude();
      if (magnitude > 0.0001f) {
        delta *= 1.f / magnitude;
        CCollisionInfoList list;
        const CSphere sphere(mParticles[i].mPrevPos, mParticles[i].mRadius);
        const CCollidableSphere object(kInvalidUniqueId, CCollisionMaterial::DefaultCollisionMaterial(), sphere,
                                       CCollidableSphere::kTB_Unknown0);
        float distance = magnitude;
        if (NPhysicsCollision::GetSweptCollision(world, object, CTransform4f::skIdentity, nearList,
                                                 mNoAiCollision ? skNoAiFilter : skFilter, AsUnitVector(delta),
                                                 distance, list) == NCollisionRayCast::ERayResult(2)) {
          const CCollisionContact& contact = list.GetImpact(0).GetOtherContact(kInvalidUniqueId);
          switch (pass) {
          case 1: {
            const CVector3f normal = contact.GetNormal();
            mParticles[i].mImpactPending = true;
            const float dot = CVector3f::Dot(normal, delta);
            mParticles[i].mImpactFrameVel = -dot * magnitude;
            mParticles[i].mImpactResponseDelta = normal * (magnitude * (-0.125f * dot));
            const float penetration = (magnitude - distance) * dot;
            mParticles[i].mCurPos += normal * (0.0001f - penetration);
            break;
          }
          case 2:
            mParticles[i].mCurPos = mParticles[i].mPrevPos + delta * float(distance - 0.0001);
            break;
          }
          collided = true;
        }
      } else if (!mContinueSmallMovements) {
        mParticles[i].mCurPos = mParticles[i].mPrevPos;
      }
    }
  }
  return collided;
}

void CRagDollMP1::Prime(CStateManager& mgr, const CTransform4f& xf, CModelDataMP1& modelData) {
  CAnimDataMP1& animData = *modelData.AnimationData();
  animData.BuildPose();
  CChar& chr = *animData.GetChar();
  chr.EnableRagdoll(true);
  for (int i = 0; i < mParticles.size(); ++i) {
    const CSegId bone = mParticles[i].GetBone();
    const CTransform4f modelToWorld = chr.GetModelToWorld();
    if (bone.IsValid()) {
      mParticles[i].mCurPos = modelToWorld * chr.GetAbsTransform(bone.GetId()).GetTranslation();
    }
  }
  if (CRagdollSolverMP1* const solver = static_cast< CRagdollSolverMP1* >(mSolver.get())) {
    solver->Enable(true);
    for (int i = 0; i < mParticles.size(); ++i) {
      solver->GetInst()->SetParticlePosWorld(i, mParticles[i].mCurPos);
    }
    solver->Prime(chr);
  }
  SatisfyWorldConstraints(mgr, 2);
  for (int i = 0; i < mParticles.size(); ++i) {
    mParticles[i].mImpactPending = false;
    CRagDollParticle& particle = mParticles[i];
    CVector3f delta(particle.mCurPos.GetX() - particle.mPrevPos.GetX(), 0.f,
                    particle.mCurPos.GetZ() - particle.mPrevPos.GetZ());
    const CVector3f velocity = delta * (1.f / CGameArchitectureSupport::GetSimulationTimeStep());
    if (velocity.MagSquared() > 15.f * 15.f) {
      delta = delta.AsNormalizedOrZero() * 15.f * CGameArchitectureSupport::GetSimulationTimeStep();
      particle.mPrevPos.SetX(particle.mCurPos.GetX() - delta.GetX());
      particle.mPrevPos.SetZ(particle.mCurPos.GetZ() - delta.GetZ());
    }
  }
  mPrimed = true;
}

void CRagDollMP1::Verlet(float dt) {
  for (int i = 0; i < mParticles.size(); ++i) {
    CRagDollParticle& particle = mParticles[i];
    const CVector3f oldPos = particle.mCurPos;
    const float friction = particle.mImpactPending ? particle.mFriction : 0.f;
    if (mGrowingFriction) {
      particle.mFriction = particle.mImpactPending ? CMath::FastMin(particle.mFriction + 0.025f, 1.f) : 0.1f;
    }
    particle.mCurPos += (particle.mCurPos - particle.mPrevPos) * (1.f - friction);
    particle.mCurPos += mParticles[i].mVelocity * dt * dt;
    particle.mCurPos += mParticles[i].mImpactResponseDelta;
    particle.mPrevPos = oldPos;
    const CVector3f delta = particle.mCurPos - particle.mPrevPos;
    if (delta.MagSquared() > 4.f) {
      particle.mCurPos = particle.mPrevPos + delta.AsNormalized() * 2.f;
    }
    mParticles[i].mImpactPending = false;
    mParticles[i].mImpactResponseDelta = CVector3f(0.f, 0.f, 0.f);
  }
}

void CRagDollMP1::AccumulateForces(float dt, float waterTop) {
  const float inverseDt = 1.f / dt;
  mAngTimer += dt;
  if (mAngTimer > 4.f) {
    mAngTimer -= 4.f;
  }
  const float targetY = waterTop - 0.2f + CMath::FastSinR(mAngTimer * 1.5707964f) * 0.1f;
  CVector3f centerOfVolume(0.f, 0.f, 0.f);
  float totalVolume = 0.f;
  for (int i = 0; i < mParticles.size(); ++i) {
    CRagDollParticle& particle = mParticles[i];
    const float volume = particle.mRadius * particle.mRadius * particle.mRadius;
    totalVolume += volume;
    centerOfVolume += particle.mCurPos * volume;
    const float fromTarget = particle.mCurPos.GetY() - targetY;
    float verticalAcc = mFloatingGravity;
    float terminalCoefficient = 0.f;
    if (__builtin_fabsf(fromTarget) < 0.5f) {
      terminalCoefficient = fromTarget * 0.5f / 0.5f + 0.5f;
      verticalAcc *= -fromTarget / 0.5f;
    } else if (fromTarget > 0.f) {
      verticalAcc = mNormalGravity;
      terminalCoefficient = 1.f;
    }
    particle.mVelocity.SetY(particle.mVelocity.GetY() + verticalAcc);
    const CVector3f velocity = (particle.mCurPos - particle.mPrevPos) * inverseDt;
    const float speed = velocity.Magnitude();
    if (speed > 1.1920929e-07f) {
      const CVector3f direction = velocity * (1.f / speed);
      const float drag = (terminalCoefficient * 1.2f + (1.f - terminalCoefficient) * 1000.f) * 0.75f;
      const float acceleration = drag * speed * speed / (particle.mRadius * 8000.f);
      particle.mVelocity -= direction * acceleration;
    }
  }
  const float inverseVolume = 1.f / totalVolume;
  CVector3f averageTorque(0.f, 0.f, 0.f);
  centerOfVolume *= inverseVolume;
  for (int i = 0; i < mParticles.size(); ++i) {
    const CRagDollParticle& particle = mParticles[i];
    const float volume = particle.mRadius * particle.mRadius * particle.mRadius;
    averageTorque += CVector3f::Cross(particle.mCurPos - centerOfVolume, particle.mCurPos - particle.mPrevPos) * volume;
  }
  averageTorque *= inverseDt * inverseVolume;
  if (averageTorque.IsNormalizable()) {
    for (int i = 0; i < mParticles.size(); ++i) {
      CRagDollParticle& particle = mParticles[i];
      particle.mVelocity -= CVector3f::Cross(averageTorque, particle.mCurPos - centerOfVolume) * 25.f;
    }
  }
}

void CRagDollMP1::SatisfyConstraints(CStateManager& mgr) {
  for (int i = 0; i < mLengthConstraints.size(); ++i) {
    mLengthConstraints[i].Update();
  }
  for (int i = 0; i < mJointConstraints.size(); ++i) {
    mJointConstraints[i].Update();
  }
  for (int i = 0; i < mPlaneConstraints.size(); ++i) {
    mPlaneConstraints[i].Update();
  }
  if (SatisfyWorldConstraints(mgr, 1)) {
    SatisfyWorldConstraints(mgr, 2);
  }
}

void CRagDollMP1::CRagDollLengthConstraint::Update() {
  CVector3f& p1 = mP1->Position();
  CVector3f& p2 = mP2->Position();
  const CVector3f delta = p2 - p1;
  const float magSquared = delta.MagSquared();
  const float lengthSquared = mLength * mLength;
  bool solve = true;
  switch (mType) {
  case kIT_Min:
    solve = magSquared < lengthSquared;
    break;
  case kIT_Max:
    solve = magSquared > lengthSquared;
    break;
  default:
    break;
  }
  if (solve) {
    const CVector3f correction = delta * (lengthSquared / (lengthSquared + magSquared) - 0.5f);
    p1 -= correction;
    p2 += correction;
  }
}

void CRagDollMP1::CRagDollJointConstraint::Update() {
  const CVector3f plane =
      CVector3f::Cross(mP3->GetPosition() - mP1->GetPosition(), mP2->GetPosition() - mP1->GetPosition());
  const CVector3f limb = mP5->GetPosition() - mP4->GetPosition();
  const CVector3f cross = CVector3f::Cross(limb, plane);
  if (cross.IsNormalizable()) {
    const CVector3f normal = CVector3f::Cross(cross, limb).AsNormalized();
    const CVector3f delta = mP6->GetPosition() - mP5->GetPosition();
    const float distance = CVector3f::Dot(normal, delta);
    if (distance > 0.f) {
      const CVector3f correction = normal * (distance * 0.5f);
      mP6->Position() -= correction;
      mP5->Position() += correction;
    }
  }
}

void CRagDollMP1::CRagDollPlaneConstraint::Update() {
  const CVector3f normal = (mP2->GetPosition() - mP1->GetPosition()).AsNormalized();
  const CVector3f delta = mP4->GetPosition() - mP3->GetPosition();
  const float distance = CVector3f::Dot(normal, delta);
  if (distance < 0.f) {
    const CVector3f correction = normal * (distance * 0.5f);
    mP4->Position() -= correction;
    mP5->Position() += correction;
  }
}

void CRagDollMP1::ClearForces() {
  for (int i = 0; i < mParticles.size(); ++i) {
    mParticles[i].mVelocity = CVector3f(0.f, 0.f, 0.f);
  }
}

void CRagDollMP1::CheckStatic(float dt) {
  mImpactCount = 0;
  mImpactVel = 0.f;
  mAverageVel = CVector3f(0.f, 0.f, 0.f);
  const float halfDt = dt * 0.5f;
  const float threshold = halfDt * halfDt;
  bool movingSlowly = true;
  for (int i = 0; i < mParticles.size(); ++i) {
    const CVector3f delta = mParticles[i].mCurPos - mParticles[i].mPrevPos;
    mAverageVel += delta;
    if (delta.MagSquared() > threshold) {
      movingSlowly = false;
    }
    if (mParticles[i].mImpactPending) {
      ++mImpactCount;
      mImpactVel = CMath::FastMax(mImpactVel, mParticles[i].mImpactFrameVel);
    }
  }
  if (!mParticles.empty()) {
    mAverageVel *= 1.f / (mParticles.size() * dt);
  }
  mImpactVel /= dt;
  if (!mNoOverTimer) {
    mOverTimer -= dt;
    if (mOverTimer <= 0.f) {
      mOver = true;
    }
  }
  if (mPrevMovingSlowly && movingSlowly) {
    mOver = true;
  }
  mPrevMovingSlowly = movingSlowly;
}

void CRagDollMP1::Update(CStateManager& mgr, float dt, float waterTop) {
  if (!mOver || mContinueSmallMovements) {
    AccumulateForces(dt, waterTop);
    Verlet(dt);
    SatisfyConstraints(mgr);
    ClearForces();
    CheckStatic(dt);
  }
}

void CRagDollMP1::AddParticle(const CSegId& id, const CVector3f& prevPos, const CVector3f& curPos, float radius) {
  mParticles.push_back(CRagDollParticle(id, curPos, radius, prevPos));
}

void CRagDollMP1::AddLengthConstraint(int i1, int i2, float length) {
  mLengthConstraints.push_back(
      CRagDollLengthConstraint(&mParticles[i1], &mParticles[i2], length, CRagDollLengthConstraint::kIT_Exact));
}

void CRagDollMP1::AddLengthConstraint(int i1, int i2) {
  AddLengthConstraint(i1, i2, (mParticles[i1].GetPosition() - mParticles[i2].GetPosition()).Magnitude());
}

void CRagDollMP1::AddMinLengthConstraint(int i1, int i2, float length) {
  mLengthConstraints.push_back(
      CRagDollLengthConstraint(&mParticles[i1], &mParticles[i2], length, CRagDollLengthConstraint::kIT_Min));
}

void CRagDollMP1::AddMaxLengthConstraint(int i1, int i2, float length) {
  mLengthConstraints.push_back(
      CRagDollLengthConstraint(&mParticles[i1], &mParticles[i2], length, CRagDollLengthConstraint::kIT_Max));
}

void CRagDollMP1::AddJointConstraint(int i1, int i2, int i3, int i4, int i5, int i6) {
  mJointConstraints.push_back(CRagDollJointConstraint(&mParticles[i1], &mParticles[i2], &mParticles[i3],
                                                      &mParticles[i4], &mParticles[i5], &mParticles[i6]));
}

void CRagDollMP1::AddPlaneConstraint(int i1, int i2, int i3, int i4, int i5) {
  mPlaneConstraints.push_back(
      CRagDollPlaneConstraint(&mParticles[i1], &mParticles[i2], &mParticles[i3], &mParticles[i4], &mParticles[i5]));
}

CQuaternion CRagDollMP1::BoneAlign(CAnimDataMP1& animData, int i1, int i2, const CQuaternion& rotation) {
  const CQuaternion current = CQuaternion::Multiply(rotation, animData.Pose_GetSegRotation(mParticles[i1].GetBone()));
  CVector3f fromParent = animData.Pose_GetFromParentUnrotated(mParticles[i2].GetBone());
  fromParent = current.Transform(fromParent);
  const CVector3f delta = mParticles[i2].GetPosition() - mParticles[i1].GetPosition();
  const CQuaternion arc = CQuaternion::ShortestRotationArc(fromParent, delta);
  const CQuaternion result = CQuaternion::Multiply(arc, current).BuildNormalized();
  animData.Pose_SetSegRotation(mParticles[i1].GetBone(),
                               CQuaternion::Multiply(CQuaternion(rotation.GetScalar(), -rotation.GetVector()), result));
  return result;
}

CAABox CRagDollMP1::GetRenderBounds() const {
  CVector3f min(FLT_MAX, FLT_MAX, FLT_MAX);
  CVector3f max(-FLT_MAX, -FLT_MAX, -FLT_MAX);
  for (int i = 0; i < mParticles.size(); ++i) {
    const CVector3f& pos = mParticles[i].GetPosition();
    const float radius = mParticles[i].GetRadius();
    min.SetX(CMath::FastMin(min.GetX(), pos.GetX() - radius));
    max.SetX(CMath::FastMax(max.GetX(), pos.GetX() + radius));
    min.SetY(CMath::FastMin(min.GetY(), pos.GetY() - radius));
    max.SetY(CMath::FastMax(max.GetY(), pos.GetY() + radius));
    min.SetZ(CMath::FastMin(min.GetZ(), pos.GetZ() - radius));
    max.SetZ(CMath::FastMax(max.GetZ(), pos.GetZ() + radius));
  }
  return CAABox(min, max);
}

void CRagDollMP1::PreRender(const CVector3f& pos, CModelDataMP1& modelData) {}

void CRagDollMP1::Render(const CStateManager& mgr) const {}

void CRagDollMP1::RS14_ClearVelocity() {
  for (int i = 0; i < mParticles.size(); ++i) {
    mParticles[i].mPrevPos = mParticles[i].mCurPos;
  }
}
