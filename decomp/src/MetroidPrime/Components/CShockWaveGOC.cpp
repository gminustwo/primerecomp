#include "MetroidPrime/Components/CShockWaveGOC.hpp"

#include "Collision/CCollisionTriangle.hpp"
#include "Collision/CIncludeExcludeCollisionFilter.hpp"
#include "Kyoto/CResourceFactory.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Particles/CParticleDescription.hpp"
#include "Kyoto/Physics/CPhysicsNearList.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "Kyoto/TOptionalToken.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/CTerrainSurfaceIterator.hpp"
#include "MetroidPrime/Components/CApplyDamageGOC.hpp"
#include "MetroidPrime/Components/CTouchGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "MetroidPrime/SGOComponentInfo.hpp"
#include "MetroidPrime/ScriptLoader/SLdrShockWave.hpp"

extern "C" float tanf(float v);

static const int kSampleCount = 64;
static const float skEnded = -3.4028235e+38f;
static const float skSmall = 0.00001f;

[[clang::no_destroy]] static const CIncludeExcludeCollisionFilter
    skGroundFilter(CIncludeCollisionFilter(CCollisionFilterList(0x2000)), CExcludeCollisionFilter(CCollisionFilterList(0xd)));

static inline float RadiansOf(float degrees) { return degrees * (1.f / 360.f) * 6.2831855f; }
static inline float DegreesOf(float radians) { return radians * (1.f / 6.2831855f) * 360.f; }

// The angle from forward (or up) as a number with a sign.
static inline float SignedAngle(const CVector3f& v, const CVector3f& from) {
  const float angle = CVector3f::GetAngleDiff(v, from);
  return CVector3f::Dot(v, CVector3f(1.f, 0.f, 0.f)) >= 0.f ? angle : -angle;
}

template < typename It, typename Compare >
static inline It MaxElement(It first, It last, Compare less) {
  It best = first;
  if (first != last) {
    for (++first; first != last; ++first) {
      if (less(*best, *first)) {
        best = first;
      }
    }
  }
  return best;
}

template < typename It, typename Compare >
static inline It MinElement(It first, It last, Compare less) {
  It best = first;
  if (first != last) {
    for (++first; first != last; ++first) {
      if (less(*first, *best)) {
        best = first;
      }
    }
  }
  return best;
}

COMPONENT_CASTS_SOURCE(CShockWaveGOC, 0xcd85a847)

COMPONENT_TYPE_SOURCE(CShockWaveGOC, 0xcd85a847)

COMPONENT_INTERFACE_SOURCE(CShockWaveGOC, 0xcd85a847)

void CShockWaveGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  }
}

void CShockWaveGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive());
}

void CShockWaveGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  mTouchSlot.reset();
}

CShockWaveGOC::CShockWaveGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CShockWaveGOC::Think)
, mApplyDamageId(kInvalidUniqueId)
, mTouchId(kInvalidUniqueId)
, mIgnoredId(kInvalidUniqueId)
, mRadius(0.f)
, mInnerRadius(0.f)
, mPreviousRadius(0.f)
, mHeight(Properties< SLdrShockWave >().x24_)
, mBottom(0.f)
, mAngleCos(CMath::FastCosR(RadiansOf(Properties< SLdrShockWave >().x28_)))
, mSlopeCos(CMath::FastCosR(RadiansOf(Properties< SLdrShockWave >().x38_)))
, mSampleAngle(Properties< SLdrShockWave >().x3e_
                   ? (Properties< SLdrShockWave >().x28_ + Properties< SLdrShockWave >().x28_) * (1.f / kSampleCount)
                   : 0.f)
, mSpeed(Properties< SLdrShockWave >().x2c_)
, x1b4_(false)
, mFollowsGround(false) {}

void CShockWaveGOC::Think(CStateManager& mgr, float dt) {
  const SLdrShockWave& properties = Properties< SLdrShockWave >();
  mPreviousRadius = mRadius;
  mSpeed = mSpeed + AsReal(properties.x30_) * dt;
  mRadius = mSpeed * dt + mRadius;
  mInnerRadius = mRadius * properties.x1c_;
  if (properties.x3c_) {
    mInnerRadius = CMath::FastMin(CMath::FastMax(mRadius - AsReal(properties.x20_), mInnerRadius), mRadius);
  }
  if (properties.x3e_) {
    mFollowsGround = UpdateSamples(mgr, dt);
  }
  BuildPrimitiveShapeList(mgr);
  const CVector3f position = EntityGOC()->Placement().mTranslation;
  if (!Properties< SLdrShockWave >().x3e_) {
    if (mEffects.size() > 0) {
      CParticleGen& effect = *mEffects[0];
      effect.MPT_SetGlobalTranslation(position);
      effect.Update(dt, NParticle::TUpdateFlags(1));
    }
  } else {
    for (int i = 0; i < mEffects.size(); ++i) {
      if (mSamples[i].mHeight == skEnded) {
        if (mEffects[i]->GetSystemEnabled()) {
          mEffects[i]->EnableSystem(false);
        }
      } else {
        mEffects[i]->MPT_SetGlobalTranslation(mSamples[i].mPosition);
        mEffects[i]->Update(dt, NParticle::TUpdateFlags(1));
      }
    }
  }
  if (ShouldDeleteEntity(mgr)) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
}

CShockWaveGOC::~CShockWaveGOC() {}

void CShockWaveGOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const CGameObjectComponent* const creator = mgr.ObjectManager().GetComponentById(info.x4_);
  mIgnoredId = creator != nullptr ? creator->GetEntityUniqueId() : kInvalidUniqueId;
}

void CShockWaveGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (!CacheRequiredComponents()) {
    mgr.ObjectManager().DeleteComponentRequest(GetUniqueId());
    return;
  }
  mShapeData = rstl::make_ncrc_ptr< CCappedCylinderShapeData >(CalculateCappedCylinderShape());
  BuildSamples(mgr);
  BuildPrimitiveShapeList(mgr);
  mEffectDescription = TOptionalToken< CParticleDescription >::GetObjLocked(
      *gpResourceStore,
      CObjectTag('GENP', Properties< SLdrShockWave >().x8_, EntityGOC()->GetAreaAssetId(), nullptr));
  if (!mEffectDescription.valid()) {
    return;
  }
  const rstl::intrusive_ptr< CParticleExternalData >& external = mgr.GameData()->GetParticleExternalData();
  if (!Properties< SLdrShockWave >().x3e_) {
    mEffects.reserve(1);
    mEffects.push_back(rstl::single_ptr< CParticleGen >(NEffectUtils::construct_effect_generic(
        *mEffectDescription, mgr, *this, external, nullptr, NRenderGOC::kRTS_World)));
  } else {
    mEffects.reserve(kSampleCount);
    for (int i = 0; i < kSampleCount; ++i) {
      mEffects.push_back(rstl::single_ptr< CParticleGen >(NEffectUtils::construct_effect_generic(
          *mEffectDescription, mgr, *this, external, nullptr, NRenderGOC::kRTS_World)));
    }
  }
}

bool CShockWaveGOC::CacheRequiredComponents() {
  const CEntityGOC& entity = *EntityGOC();
  mApplyDamageId = entity.GetFirstComponentByComponentType(EGOComponentType(0x3175df36));
  const bool damage = kInvalidUniqueId != mApplyDamageId;
  mTouchId = entity.GetFirstComponentByComponentType(EGOComponentType(0x1a4117ab));
  return damage && kInvalidUniqueId != mTouchId;
}

CCappedCylinderShape CShockWaveGOC::CalculateCappedCylinderShape() const {
  const CVector3f up(0.f, 1.f, 0.f);
  return CCappedCylinderShape(up * mBottom, up * (mBottom + mHeight), CTransform4f::skIdentity, mRadius,
                              IPrimitiveShape::kOS_Local);
}

void CShockWaveGOC::BuildSamples(CStateManager& mgr) {
  if (!Properties< SLdrShockWave >().x3e_) {
    return;
  }
  mSamples.clear();
  mSamples.reserve(kSampleCount);
  CTransform4f xf =
      EntityGOC()->Placement().mTransform *
      CTransform4f::RotateY(CRelAngle::FromDegrees(mSampleAngle * 0.5f - Properties< SLdrShockWave >().x28_));
  for (int i = 0; i < kSampleCount; ++i) {
    mSamples.push_back(SSample(xf.GetColumn(2)));
    xf.RotateLocalY(CRelAngle::FromDegrees(mSampleAngle));
  }
}

void CShockWaveGOC::BuildPrimitiveShapeList(CStateManager& mgr) {
  TPrimitiveShapeList shapes;
  if (!close_enough(mRadius, 0.f, skSmall)) {
    mShapeData->SetShape(CalculateCappedCylinderShape());
    shapes.push_back(mShapeData);
  }
  GetTouchGOC(mgr)->SetPrimitiveShapeList(rstl::move(shapes));
}

void CShockWaveGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  const bool active = IsReallyActive();
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(active);
  mTouchSlot = GetTouchGOC(mgr)->ConnectTouchCallback(
      TFunctorR< void, CStateManager&, ITouchableGOC&, ITouchableGOC& >(this, &CShockWaveGOC::OnTouch));
}

void CShockWaveGOC::OnTouch(CStateManager& mgr, ITouchableGOC& self, ITouchableGOC& other) {
  const TUniqueId id = other.GetEntityUniqueId();
  if (id == mIgnoredId) {
    return;
  }
  const CTransform4f& xf = EntityGOC()->Placement().mTransform;
  CVector3f local = xf.TransposeRotate(other.EntityGOC()->Placement().mTranslation - xf.GetTranslation());
  const float height = local.GetY();
  local.SetY(0.f);
  const float angle = DegreesOf(CVector3f::GetAngleDiff(local, CVector3f::skForwardVector));
  if (!close_enough(mAngleCos, -1.f, skSmall) && angle > Properties< SLdrShockWave >().x28_) {
    return;
  }
  const float distance = local.MagSquared();
  if (distance > mRadius * mRadius || distance < mPreviousRadius * mPreviousRadius) {
    return;
  }
  const SLdrShockWave& properties = Properties< SLdrShockWave >();
  if (properties.x3e_) {
    const float side = CVector3f::Dot(local, CVector3f::skLeftVector) >= 0.f ? angle : -angle;
    const uint index = uint(int((properties.x28_ + side) / (properties.x28_ + properties.x28_) * float(kSampleCount)));
    if (index > uint(kSampleCount)) {
      return;
    }
    const SSample& sample = mSamples[index];
    if (sample.mHeight == skEnded) {
      return;
    }
    const CAABox bounds = other.GetTouchBounds(mgr);
    if (height + (bounds.GetMaxPoint().GetY() - bounds.GetMinPoint().GetY()) * 0.5f < sample.mHeight) {
      return;
    }
    if (height > sample.mHeight + Properties< SLdrShockWave >().x24_) {
      return;
    }
  }
  if (HasDamagedTarget(id)) {
    return;
  }
  GetApplyDamageGOC(mgr)->ApplyDamage(mgr, id, kInvalidUniqueId, rstl::optional_object< CTransform4f >());
  mDamaged.reserve_by_double_for_push_back_if_overflowed();
  mDamaged.push_back(id);
}

// How far the point is above the plane, going straight up or down; the lowest number when the plane is upright.
inline float CShockWaveGOC::DistanceAbove(const CPlane& plane, const CVector3f& point) {
  const float sine = CMath::FastSinR(SignedAngle(plane.GetNormal(), CVector3f::skUpVector) + 1.5707964f);
  if (close_enough(sine, 0.f, skSmall)) {
    return skEnded;
  }
  return -plane.GetHeight(point) * ReciprocalEstimateF(sine);
}

bool CShockWaveGOC::UpdateSamples(CStateManager& mgr, float dt) {
  if (mSamples.size() != kSampleCount) {
    return false;
  }
  const float middle = (mRadius + mInnerRadius) * 0.5f;
  const CVector3f& center = EntityGOC()->Placement().mTranslation;
  rstl::vector< SSample > left;
  left.reserve(kSampleCount);
  const CPhysicsWorld& world = *mgr.PhysicsWorld();
  NPhysicsTypes::CPhysicsNearList nearList;
  const float climb = mSpeed * dt * tanf(RadiansOf(Properties< SLdrShockWave >().x38_));
  const float height = Properties< SLdrShockWave >().x24_;
  const float step = CMath::FastMax(Properties< SLdrShockWave >().x34_, climb);
  const float halfWidth = mRadius * RadiansOf(mSampleAngle) * 0.5f;
  const float halfDepth = (mRadius - mInnerRadius) * 0.5f;
  const CVector3f front(halfWidth, height, halfDepth);
  const CVector3f back(halfWidth, height, halfDepth + __builtin_fabsf(mInnerRadius - mPreviousRadius));
  const CVector3f toFront = EntityGOC()->Placement().mTransform.Rotate(front);
  const CVector3f toBack = EntityGOC()->Placement().mTransform.Rotate(back);
  for (int i = 0; i < kSampleCount; ++i) {
    SSample& sample = mSamples[i];
    if (sample.mHeight == skEnded) {
      continue;
    }
    const CVector3f position =
        sample.mDirection * middle + center + CVector3f(0.f, 1.f, 0.f) * sample.mHeight;
    CAABox box = CAABox::skInvertedBox;
    box.AccumulateBounds(position - toBack);
    box.AccumulateBounds(toFront + position);
    sample.mPosition = position;
    nearList.clear();
    NPhysicsCollision::FindOverlap(world, box, kInvalidPhysicsObjectId, skGroundFilter, nearList);
    CTerrainSurfaceIterator surfaces(nearList, box, position);
    const rstl::optional_object< CPlane > plane = FindBestSurfacePlane(
        mgr, surfaces, position, sample.mDirection, height + height, step + 0.001f, mSlopeCos);
    if (plane.valid()) {
      const float distance = DistanceAbove(*plane, position);
      if (distance != skEnded) {
        const float now = distance + position.GetY() - center.GetY();
        if (!close_enough(now, sample.mHeight, skSmall)) {
          sample.mHeight = now;
          sample.mPosition.SetY(now + center.GetY());
        }
        left.push_back(sample);
        continue;
      }
    }
    sample.mHeight = skEnded;
  }
  const rstl::vector< SSample >::iterator highest = MaxElement(left.begin(), left.end(), IsLower);
  const rstl::vector< SSample >::iterator lowest = MinElement(left.begin(), left.end(), IsLower);
  if (lowest != left.end()) {
    if (!close_enough(lowest->mHeight, mBottom, skSmall)) {
      mBottom = lowest->mHeight;
    }
  } else {
    mBottom = 0.f;
  }
  if (highest != left.end()) {
    const float wanted = highest->mHeight + Properties< SLdrShockWave >().x24_ - mBottom;
    if (!close_enough(wanted, mHeight, skSmall)) {
      mHeight = wanted;
    }
  } else {
    mHeight = Properties< SLdrShockWave >().x24_;
  }
  return !left.empty();
}

// The ground under the point, or a step above it, unless a wall that faces the wave is closer.
rstl::optional_object< CPlane >
CShockWaveGOC::FindBestSurfacePlane(const CStateManager& mgr, CTerrainSurfaceIterator& surfaces,
                                    const CVector3f& point, const CVector3f& direction, float maxDistance,
                                    float stepUp, float slopeCos) const {
  const CVector3f up(0.f, 1.f, 0.f);
  const CVector3f raised = up * stepUp + point;
  rstl::optional_object< CPlane > raisedGround;
  rstl::optional_object< CPlane > ground;
  float raisedDistance = maxDistance;
  float distance = maxDistance;
  bool raisedWall = false;
  float raisedWallDistance = maxDistance;
  bool wall = false;
  float wallDistance = maxDistance;
  surfaces.Reset(point);
  while (surfaces.NextSurface(mgr)) {
    if (!surfaces.GetTriangle().valid()) {
      continue;
    }
    const CCollisionTriangle& triangle = *surfaces.GetTriangle();
    const CPlane& plane = surfaces.GetPlane();
    const CVector3f& normal = plane.GetNormal();
    if (close_enough(normal.GetY(), 0.f, skSmall)) {
      const float away = __builtin_fabsf(plane.GetHeight(raised));
      if (away < raisedWallDistance && IsPointOnSurface(raised, triangle, normal) &&
          CVector3f::Dot(direction, normal) < 0.f) {
        raisedWall = true;
        raisedWallDistance = away;
      }
      continue;
    }
    const float above = DistanceAbove(plane, raised);
    if (above <= 0.f && -above < raisedDistance &&
        (IsPointOnSurface(raised, triangle, CVector3f::skUpVector) || IsPointOnSurface(raised, triangle, normal))) {
      if (CVector3f::IsAngleBetweenLessThanUsingCos(up, normal, slopeCos)) {
        raisedGround = plane;
        raisedDistance = -above;
      } else if (CVector3f::Dot(direction, normal) < 0.f) {
        raisedWall = true;
        raisedWallDistance = -above;
      }
    }
    const float below = DistanceAbove(plane, point);
    if (below <= 0.f && -below < wallDistance &&
        (IsPointOnSurface(point, triangle, CVector3f::skUpVector) || IsPointOnSurface(point, triangle, normal))) {
      if (CVector3f::IsAngleBetweenLessThanUsingCos(up, normal, slopeCos)) {
        ground = plane;
        distance = -below;
      } else if (CVector3f::Dot(direction, normal) < 0.f) {
        wall = true;
        wallDistance = -below;
      }
    }
  }
  if (raisedGround.valid()) {
    if (raisedWall && !(raisedDistance < raisedWallDistance)) {
      return rstl::optional_object< CPlane >();
    }
    return raisedGround;
  }
  if (!ground.valid() || (!wall && !(distance <= stepUp))) {
    return rstl::optional_object< CPlane >();
  }
  return ground;
}

bool CShockWaveGOC::IsPointOnSurface(const CVector3f& point, const CCollisionTriangle& surface,
                                     const CVector3f& normal) const {
  const CVector3f on = ProjectPointToSurface(point, surface, normal);
  const CVector3f& a = surface.GetPoint(0);
  const CVector3f& b = surface.GetPoint(1);
  const CVector3f& c = surface.GetPoint(2);
  return !(CVector3f::Dot(normal, CVector3f::Cross(on - a, c - a)) < 0.f) &&
         !(CVector3f::Dot(normal, CVector3f::Cross(on - b, a - b)) < 0.f) &&
         !(CVector3f::Dot(normal, CVector3f::Cross(on - c, b - c)) < 0.f);
}

CVector3f CShockWaveGOC::ProjectPointToSurface(const CVector3f& point, const CCollisionTriangle& surface,
                                               const CVector3f& normal) const {
  return point - normal * CVector3f::Dot(point - surface.GetPoint(0), normal);
}

bool CShockWaveGOC::HasDamagedTarget(TUniqueId id) const {
  for (const TUniqueId& damaged : mDamaged) {
    if (damaged == id) {
      return true;
    }
  }
  return false;
}

bool CShockWaveGOC::ShouldDeleteEntity(CStateManager& mgr) const {
  const SLdrShockWave& properties = Properties< SLdrShockWave >();
  if (mRadius > properties.x18_ || (properties.x3e_ && !mFollowsGround)) {
    return true;
  }
  for (int i = 0; i < mEffects.size(); ++i) {
    if (mEffects[i].get() != nullptr && mEffects[i]->IsSystemDeletable()) {
      return true;
    }
  }
  return false;
}

CApplyDamageGOC* CShockWaveGOC::GetApplyDamageGOC(const CStateManager& mgr) const {
  return const_cast< CApplyDamageGOC* >(
      CApplyDamageGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mApplyDamageId)));
}

CTouchGOC* CShockWaveGOC::GetTouchGOC(const CStateManager& mgr) const {
  return const_cast< CTouchGOC* >(CTouchGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTouchId)));
}

COMPONENT_CONSTRUCT(CShockWaveGOC)
COMPONENT_SIZE(CShockWaveGOC)
