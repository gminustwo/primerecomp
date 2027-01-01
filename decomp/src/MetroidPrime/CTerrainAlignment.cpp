#include "MetroidPrime/CTerrainAlignment.hpp"

#include "Collision/CCollidableObject.hpp"
#include "Collision/CCollisionTriangle.hpp"
#include "Collision/ICollisionFilter.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Math/NCollisionRayCast.hpp"
#include "Kyoto/Physics/CPhysicsNearList.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CTerrainSurfaceIterator.hpp"
#include "MetroidPrime/Components/IPhysicsGOC.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/vector.hpp"

// The names are guesses.
static const CVector3f skNearScale(1.2f, 1.2f, 1.2f);
static const float skMinDistance = 0.001f;
static const float skSamePoint = 0.0001f;
static const float skFrontDistance = 0.25f;

namespace {
// A surface near the point. The names are guesses.
struct SNearSurface {
  inline SNearSurface(const CPlane& plane, const CTerrainAlignment::STriangle& triangle, const CVector3f& point,
                      const CCollisionMaterial& material, float distance, float height)
  : mPlane(plane)
  , mTriangle(triangle)
  , mPoint(point)
  , mMaterial(material)
  , mDistance(distance)
  , mHeight(height)
  , mWeight(1.f) {}

  CPlane mPlane;
  CTerrainAlignment::STriangle mTriangle;
  CVector3f mPoint; // the nearest one
  CCollisionMaterial mMaterial;
  float mDistance;
  float mHeight;
  float mWeight;
};
CHECK_SIZEOF(SNearSurface, 0x60);

struct SNearerThan {
  inline bool operator()(const SNearSurface& surface, float distance) const { return surface.mDistance < distance; }
};
} // namespace

static inline CEntityGOC* EntityOf(CStateManager& mgr, const IPhysicsGOC& physics) {
  CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(physics.GetUniqueId());
  return component != nullptr ? component->EntityGOC() : nullptr;
}

static inline CVector3f UpOf(const CPhysicsObject& object) { return object.GetTransform().GetColumn(1); }

// A turn in the world as one in the object's own space.
static inline CQuaternion LocalTurn(const CPhysicsObject& object, const CQuaternion& turn) {
  return CQuaternion(turn.GetScalar(), object.GetTransform().TransposeRotate(turn.GetVector()));
}

static inline void PlaceActor(CStateManager& mgr, IPhysicsGOC& physics, CPhysicsObject& object,
                              const CQuaternion& rotation) {
  CEntityGOC* const entity = EntityOf(mgr, physics);
  entity->SetTransform(rotation.BuildTransform4f(entity->Placement().mTranslation));
  object.TeleportObject(object.GetState().GetTranslation(), rotation, CPhysicsObject::kRP_Yes);
}

CTerrainAlignment::CTerrainAlignment(const rstl::rc_ptr< ICollisionFilter >& filter)
: mFilter(filter)
, mMaterial(CCollisionMaterial::DefaultCollisionMaterial())
, x64_(CVector3f::skZeroVector)
, x70_(CVector3f::skZeroVector)
, x7c_(CVector3f::skZeroVector)
, xc0_(CVector3f::skUpVector)
, xcc_(CVector3f::skZeroVector)
, xd8_(CVector3f::skUpVector)
, xe4_(180.f)
, xe8_(0.5f)
, xec_(0.1f)
, mMode(kAM_Unknown0)
, xf4_(1)
, xf8_(1.f)
, xfc_(0.f)
, x100_(kInvalidUniqueId)
, x104_(0)
, x108_(0)
, x10c_(false)
, x10d_(false)
, x10e_(false)
, x10f_(false)
, x110_(false)
, x111_(false) {}

CTerrainAlignment::CTerrainAlignment(const CTerrainAlignment& other)
: x0_(other.x0_)
, x14_(other.x14_)
, x28_(other.x28_)
, mFilter(other.mFilter)
, mMaterial(other.mMaterial)
, x64_(other.x64_)
, x70_(other.x70_)
, x7c_(other.x7c_)
, x88_(other.x88_)
, xb0_(other.xb0_)
, xc0_(other.xc0_)
, xcc_(other.xcc_)
, xd8_(other.xd8_)
, xe4_(other.xe4_)
, xe8_(other.xe8_)
, xec_(other.xec_)
, mMode(other.mMode)
, xf4_(other.xf4_)
, xf8_(other.xf8_)
, xfc_(other.xfc_)
, x100_(other.x100_)
, x104_(0)
, x108_(0)
, x10c_(false)
, x10d_(other.x10d_)
, x10e_(false)
, x10f_(other.x10f_)
, x110_(other.x110_)
, x111_(other.x111_) {}

inline void CTerrainAlignment::ForgetSurfaces() {
  mMaterial = CCollisionMaterial::DefaultCollisionMaterial();
  x7c_ = CVector3f::skZeroVector;
  xc0_ = CVector3f::skZeroVector;
  x88_.clear();
  xb0_.clear();
}

void CTerrainAlignment::UpdateWithVelocityPrediction(CStateManager& mgr, IPhysicsGOC& physics,
                                                     const CVector3f& position, float dt,
                                                     const rstl::optional_object< CVector3f >& up) {
  if (const CPhysicsObject* const object = physics.GetPhysicsObject(mgr)) {
    // Where it will be in two frames.
    Update(mgr, physics, position + object->GetState().GetVelocity() * dt * 2.f, dt, up);
  }
}

void CTerrainAlignment::Update(CStateManager& mgr, IPhysicsGOC& physics, const CVector3f& position, float dt,
                               const rstl::optional_object< CVector3f >& up) {
  const CPhysicsObject* const object = physics.GetPhysicsObject(mgr);
  if (object == nullptr) {
    return;
  }
  x64_ = position;
  float target = 0.f;
  switch (mMode) {
  case kAM_Unknown1: {
    const CVector3f direction = UpOf(*object);
    const CVector3f offset = direction * xec_;
    const CVector3f center = offset + position;
    x64_ = center;
    AlignToSurface(physics, mgr, center, direction * skFrontDistance + position, dt, up);
    const rstl::optional_object< CPlane >& plane = GetPlane();
    if (plane.valid()) {
      const float height = plane->GetHeight(offset + object->GetState().GetTranslation());
      target = CMath::Clamp(-xe8_, xec_ - height, xe8_);
      x14_ = plane;
    }
    break;
  }
  case kAM_Unknown2:
    x0_ = CPlane(CUnitVector3f(0.f, 1.f, 0.f),
                 CVector3f::Dot(object->GetState().GetTranslation(), CVector3f::skUpVector));
    AlignToPlane(mgr, physics, static_cast< const CUnitVector3f& >(CVector3f::skUpVector), dt);
    break;
  case kAM_Unknown3: {
    const CUnitVector3f& normal = static_cast< const CUnitVector3f& >(xd8_);
    x0_ = CPlane(normal, CVector3f::Dot(object->GetState().GetTranslation(), normal));
    AlignToPlane(mgr, physics, normal, dt);
    break;
  }
  default:
    x0_.clear();
    x28_.clear();
    break;
  }
  const float step = xf8_ * dt;
  if (xfc_ < target) {
    const float next = xfc_ + step;
    xfc_ = next < target ? next : target;
  } else {
    const float next = xfc_ - step;
    xfc_ = target < next ? next : target;
  }
  x10c_ = true;
}

void CTerrainAlignment::AlignToSurface(IPhysicsGOC& physics, CStateManager& mgr, const CVector3f& position,
                                       const CVector3f& front, float dt,
                                       const rstl::optional_object< CVector3f >& up) {
  const float radius = x10e_ ? xcc_.Magnitude() * 0.5f : xe8_;
  ForgetSurfaces();
  x0_ = CalculatePlane(mgr, physics, position, radius, front, up);
  const rstl::optional_object< CPlane >& plane = GetPlane();
  if (plane.valid()) {
    const CUnitVector3f normal = x10d_ ? static_cast< const CUnitVector3f& >(x7c_) : plane->GetNormal();
    AlignToPlane(mgr, physics, normal, dt);
  }
}

void CTerrainAlignment::AlignToPlane(CStateManager& mgr, IPhysicsGOC& physics, const CUnitVector3f& normal,
                                     float dt) const {
  if (!x10f_) {
    RotateActorToPlane(mgr, physics, normal, CRelAngle::FromDegrees(xe4_), dt);
  }
}

void CTerrainAlignment::SetAlignmentMode(EAlignmentMode mode) {
  mMode = mode;
  x100_ = kInvalidUniqueId;
}

void CTerrainAlignment::UpdateAlignmentMode(CStateManager& mgr, IPhysicsGOC& physics, EAlignmentMode mode,
                                            const rstl::optional_object< CVector3f >& up) {
  if (mMode != mode) {
    SetAlignmentMode(mode);
    if (const CPhysicsObject* const object = physics.GetPhysicsObject(mgr)) {
      UpdateWithVelocityPrediction(mgr, physics, object->GetState().GetTranslation(), 0.f, up);
    }
  }
}

rstl::optional_object< CPlane >
CTerrainAlignment::SearchForTerrainAtPosition(CStateManager& mgr, const IPhysicsGOC& physics,
                                              const CVector3f& position,
                                              const rstl::optional_object< CVector3f >& a,
                                              const rstl::optional_object< CVector3f >& b) {
  ForgetSurfaces();
  const CPhysicsObject* const object = physics.GetPhysicsObject(mgr);
  if (object == nullptr) {
    return rstl::optional_object< CPlane >();
  }
  const CVector3f up = a.valid() ? *a : UpOf(*object);
  const CVector3f center = up * xec_ + position;
  const float radius = x10e_ ? xcc_.Magnitude() * 0.5f : xe8_;
  return CalculatePlane(mgr, physics, center, radius, up * skFrontDistance + position, b);
}

rstl::optional_object< CPlane >
CTerrainAlignment::CalculatePlane(const CStateManager& mgr, const IPhysicsGOC& physics, const CVector3f& position,
                                  float radius, const CVector3f& front,
                                  const rstl::optional_object< CVector3f >& point) {
  rstl::optional_object< CPlane > result;
  const CPhysicsObject* const object = physics.GetPhysicsObject(mgr);
  if (object == nullptr) {
    return result;
  }
  CVector3f normal = CVector3f::skZeroVector;
  xc0_ = CVector3f::skUpVector;
  mMaterial = CCollisionMaterial::DefaultCollisionMaterial();
  x100_ = kInvalidUniqueId;
  TUniqueId componentId = x100_;
  float distance;
  if (x108_ >= 1) {
    --x108_;
    distance = position.GetY() - object->GetState().GetTranslation().GetY() + 0.002f;
    normal = CVector3f::skUpVector;
  } else {
    const CVector3f extent = x10e_ ? xcc_ * 0.5f : CVector3f::skOneVector * radius;
    const CAABox box(position - extent, position + extent);
    const CPhysicsWorld& world = *mgr.PhysicsWorld();
    NPhysicsTypes::CPhysicsNearList nearList;
    NPhysicsCollision::FindOverlap(world, box.MakeScaledAABox(skNearScale), object->GetId(), nearList);

    rstl::vector< SNearSurface > surfaces;
    CTerrainSurfaceIterator it(nearList, box, position);
    while (it.NextSurface(mgr)) {
      const CCollisionMaterial material = it.GetMaterial();
      const CPhysicsObject* const other = world.GetPhysicsObjectById(it.GetPhysicsObjectId());
      if (!mFilter->SurfaceCollisionPasses(*other->GetState().GetCollisionObject(), material, it.GetNormal())) {
        continue;
      }
      const CPlane plane = it.GetPlane();
      if (!(CVector3f::Dot(plane.GetNormal(), front) >= plane.GetConstant()) ||
          !(it.GetSquareDistance() < radius * radius)) {
        continue;
      }
      const float height = CVector3f::Dot(plane.GetNormal(), position) - plane.GetConstant();
      const float surfaceDistance = CMath::SqrtF(it.GetSquareDistance());
      const float offCenter = __builtin_fabsf(height - surfaceDistance);
      // Next to it only when asked for.
      if (!(offCenter < skMinDistance) && xf4_ != 1) {
        continue;
      }
      if (!it.GetTriangle().valid()) {
        continue;
      }
      const STriangle triangle = {{it.GetTriangle()->GetPointA(), it.GetTriangle()->GetPointB(),
                                   it.GetTriangle()->GetPointC()}};
      const CVector3f closest = offCenter < skMinDistance
                                    ? plane.GetClosestPoint(position)
                                    : CMath::ClosestPointOnTriangle(position, triangle.mPoints[0],
                                                                    triangle.mPoints[1], triangle.mPoints[2]);
      if (!close_enough(position, closest, skSamePoint)) {
        const CFixedLengthRay ray(position, closest);
        bool visible = true;
        for (const SNearSurface& surface : surfaces) {
          visible &= NCollisionRayCast::Triangle(ray, surface.mTriangle.mPoints[0], surface.mTriangle.mPoints[1],
                                                 surface.mTriangle.mPoints[2]) != NCollisionRayCast::kRR_Hit;
          if (!visible) {
            break;
          }
        }
        if (!visible) {
          continue;
        }
      }
      surfaces.insert(rstl::lower_bound(surfaces.begin(), surfaces.end(), surfaceDistance, SNearerThan()),
                      SNearSurface(plane, triangle, closest, material, surfaceDistance, height));
    }

    // The game asks whether something hides the one before, then takes this one out.
    if (surfaces.size() > 1) {
      for (rstl::vector< SNearSurface >::iterator surface = surfaces.end() - 1; surface != surfaces.begin() && surfaces.size() > 1; --surface) {
        const SNearSurface& before = *(surface - 1);
        for (rstl::vector< SNearSurface >::iterator other = surfaces.begin(); other != surface; ++other) {
          if (close_enough(before.mDistance, other->mDistance) ||
              close_enough(position, before.mPoint, skSamePoint)) {
            continue;
          }
          const CFixedLengthRay ray(position, before.mPoint);
          if (NCollisionRayCast::Triangle(ray, other->mTriangle.mPoints[0], other->mTriangle.mPoints[1],
                                          other->mTriangle.mPoints[2]) == NCollisionRayCast::kRR_Hit) {
            surfaces.erase(surface);
            break;
          }
        }
      }
    }

    float smallest = 1.f;
    if (x110_ && point.valid()) {
      if (surfaces.empty()) {
        return result;
      }
      smallest = 3.4028235e+38f;
      for (SNearSurface& surface : surfaces) {
        const CVector3f away = CMath::ClosestPointOnTriangle(*point, surface.mTriangle.mPoints[0],
                                                             surface.mTriangle.mPoints[1],
                                                             surface.mTriangle.mPoints[2]) -
                               *point;
        const float squareDistance = CMath::FastMax(skMinDistance, away.MagSquared());
        smallest = CMath::FastMin(smallest, squareDistance);
        surface.mWeight = ReciprocalEstimateF(squareDistance);
      }
    }
    if (surfaces.empty()) {
      return result;
    }

    const SNearSurface nearest = surfaces.front();
    distance = nearest.mHeight;
    x7c_ = nearest.mPlane.GetNormal();
    mMaterial = nearest.mMaterial;
    xb0_ = nearest.mPoint;
    x88_ = nearest.mTriangle;
    const float scale = ReciprocalEstimateF(radius);
    for (const SNearSurface& surface : surfaces) {
      const float weight = smallest * surface.mWeight * (1.f - scale * surface.mDistance);
      normal += surface.mPlane.GetNormal() * weight;
      if (surface.mPlane.GetNormal().GetY() < xc0_.GetY()) {
        xc0_ = surface.mPlane.GetNormal();
      }
    }
    if (close_enough(CVector3f::ByElementMultiply(normal, CVector3f::skUpVector), normal, skSamePoint)) {
      x108_ = x104_;
    }
    componentId = it.GetScriptObjectId();
  }

  if (normal.IsNormalizable()) {
    normal.Normalize();
    const CVector3f onPlane = position - normal * distance;
    result = CPlane(CUnitVector3f(normal.GetX(), normal.GetY(), normal.GetZ()), CVector3f::Dot(normal, onPlane));
    x100_ = componentId;
    if (x111_) {
      if (!x28_.valid()) {
        x28_ = result;
        x70_ = onPlane;
      } else {
        const CVector3f slow = (normal * 0.05f + x28_->GetNormal() * 0.95f).AsNormalizedOrZero();
        x70_ = onPlane * 0.1f + x70_ * 0.9f;
        const CUnitVector3f slowNormal(slow);
        *x28_ = CPlane(slowNormal, CVector3f::Dot(x70_, slowNormal));
      }
    }
  }
  return result;
}

bool CTerrainAlignment::RotateActorToPlane(CStateManager& mgr, IPhysicsGOC& physics, const CUnitVector3f& normal,
                                           const CRelAngle& speed, float dt) {
  CPhysicsObject* const object = physics.PhysicsObject(mgr);
  if (object == nullptr) {
    return false;
  }
  static const float skMinCosine = CMath::FastCosR(3.0979593f); // not from upside down
  const float cosine = CVector3f::Dot(UpOf(*object), normal);
  if (cosine < skMinCosine || close_enough(cosine, 1.f)) {
    return false;
  }
  const CQuaternion turn = CQuaternion::ShortestRotationArcClamped(
      UpOf(*object), normal, CRelAngle::FromDegrees(speed.AsDegrees() * dt));
  PlaceActor(mgr, physics, *object,
             CQuaternion::Multiply(object->GetState().GetRotation(), LocalTurn(*object, turn)).BuildNormalized());
  return true;
}

CVector3f CTerrainAlignment::ProjectVectorOntoTerrain(const CVector3f& v) const {
  const rstl::optional_object< CPlane >& plane = GetPlane();
  return plane.valid() ? plane->ProjectVectorOntoPlane(v) : v;
}

void CTerrainAlignment::DropToTerrain(CVector3f& point) {
  const rstl::optional_object< CPlane >& plane = GetPlane();
  if (plane.valid()) {
    DropToTerrain(*plane, point);
  }
}

void CTerrainAlignment::DropToTerrain(const CPlane& plane, CVector3f& point) {
  const CUnitVector3f& normal = plane.GetNormal();
  const CVector3f onPlane = normal * plane.GetConstant();
  point.SetY(point.GetY() - CVector3f::Dot(normal, point - onPlane) / normal.GetY());
}

CQuaternion CTerrainAlignment::GetDeltaRotationToPlane(const CTransform4f& xf, float dt) const {
  const rstl::optional_object< CPlane >& plane = GetPlane();
  if (!plane.valid()) {
    return CQuaternion::sNoRotation;
  }
  const CQuaternion turn = CQuaternion::SafeShortestRotationArcClamped(xf.GetColumn(1), plane->GetNormal(),
                                                                       CRelAngle::FromDegrees(xe4_ * dt));
  return CQuaternion(turn.GetScalar(), xf.TransposeRotate(turn.GetVector()));
}

CQuaternion CTerrainAlignment::GetSnapRotationToPlane(const CTransform4f& xf) const {
  const rstl::optional_object< CPlane >& plane = GetPlane();
  if (!plane.valid()) {
    return CQuaternion::sNoRotation;
  }
  const CQuaternion turn = CQuaternion::SafeShortestRotationArcClamped(xf.GetColumn(1), plane->GetNormal(),
                                                                       CRelAngle::FromDegrees(180.f));
  return CQuaternion(turn.GetScalar(), xf.TransposeRotate(turn.GetVector()));
}

CVector3f CTerrainAlignment::CalculateClosestPointOnClosestSurface(const CVector3f& point) const {
  if (x88_.valid()) {
    return CMath::ClosestPointOnTriangle(point, x88_->mPoints[0], x88_->mPoints[1], x88_->mPoints[2]);
  }
  const rstl::optional_object< CPlane >& plane = GetPlane();
  if (plane.valid()) {
    return plane->GetClosestPoint(point);
  }
  if (x14_.valid()) {
    return x14_->GetClosestPoint(point);
  }
  return point;
}

void CTerrainAlignment::SnapActorToPlane(CStateManager& mgr, IPhysicsGOC& physics, const CUnitVector3f& normal) {
  if (CPhysicsObject* const object = physics.PhysicsObject(mgr)) {
    const CQuaternion turn = CQuaternion::ShortestRotationArc(UpOf(*object), normal);
    PlaceActor(mgr, physics, *object,
               CQuaternion::Multiply(object->GetState().GetRotation(), LocalTurn(*object, turn)));
  }
}
