#include "MetroidPrime/NTouchableUtils.hpp"

#include "Collision/COBBox.hpp"
#include "Collision/NCollisionBoolean.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CCapsule.hpp"
#include "Kyoto/Math/CCappedCylinder.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEulerAngles.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CTouchManager.hpp"
#include "MetroidPrime/Components/ITouchableGOC.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/CAABoxShapeData.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/CCappedCylinderShapeData.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/CCapsuleShapeData.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/COBBoxShapeData.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/CSphereShapeData.hpp"

namespace NTouchableUtils {

typedef rstl::growable_reserved_vector< CVector3f, 64 > TPoints;

static const float kFarthest = 3.4028235e+38f;

// The kinds of shapes that have an extent.
static constexpr ETypedefInterfaceType kAABox = ETypedefInterfaceType(0x80da4f71);
static constexpr ETypedefInterfaceType kOBBox = ETypedefInterfaceType(0xcef3fcf1);
static constexpr ETypedefInterfaceType kCappedCylinder = ETypedefInterfaceType(0x06c7e0ae);
static constexpr ETypedefInterfaceType kCapsule = ETypedefInterfaceType(0x32fa4c2d);
static constexpr ETypedefInterfaceType kSphere = ETypedefInterfaceType(0x6ede23e6);

static inline const CAABoxShapeData& AsAABox(const IPrimitiveShapeData& shape) {
  return static_cast< const CAABoxShapeData& >(shape);
}
static inline const COBBoxShapeData& AsOBBox(const IPrimitiveShapeData& shape) {
  return static_cast< const COBBoxShapeData& >(shape);
}
static inline const CCappedCylinderShapeData& AsCappedCylinder(const IPrimitiveShapeData& shape) {
  return static_cast< const CCappedCylinderShapeData& >(shape);
}
static inline const CCapsuleShapeData& AsCapsule(const IPrimitiveShapeData& shape) {
  return static_cast< const CCapsuleShapeData& >(shape);
}
static inline const CSphereShapeData& AsSphere(const IPrimitiveShapeData& shape) {
  return static_cast< const CSphereShapeData& >(shape);
}

static inline bool HasExtent(ETypedefInterfaceType type) {
  switch (type) {
  case kAABox:
  case kOBBox:
  case kCappedCylinder:
  case kCapsule:
  case kSphere:
    return true;
  default:
    return false;
  }
}

static inline SShapeTransformData TransformOf(const ITouchableGOC& touchable, const CVector3f& grow) {
  const CTransform4f& xf = touchable.GetTouchableObjectTransform();
  return SShapeTransformData(xf, touchable.GetTouchableObjectScale(), grow);
}

static inline const ITouchableGOC* AsTouchable(const CGameObjectComponent* component) {
  return component != nullptr && component->GetInterfaceType() == EComponentInterfaceType(0x3f069be4)
             ? static_cast< const ITouchableGOC* >(component)
             : nullptr;
}

CGameNearList::CGameNearList(const CStateManagerObject& objects) {}

CAABox TransformedCAABoxFromCAABoxShapeData(const CAABoxShapeData& shape, const SShapeTransformData& xf) {
  const CVector3f half = CVector3f::ByElementMultiply(shape.GetSize() * 0.5f, xf.mScale) + xf.mOffset;
  const CVector3f center = CVector3f::ByElementMultiply(shape.GetCenter(), xf.mScale);
  if (shape.HasLocalOffset()) {
    return CAABox(center - half, center + half).GetTransformedAABox(xf.mTransform);
  }
  return CAABox(-half, half).GetTransformedAABox(xf.mTransform).GetTranslatedAABox(center);
}

CSphere TransformedSphereFromSphereShapeData(const CSphereShapeData& shape, const SShapeTransformData& xf) {
  const CSphere& sphere = shape.GetSphere();
  const float radius = sphere.GetRadius() * xf.mScale.GetX() + xf.mOffset.GetX();
  CVector3f center = CVector3f::ByElementMultiply(sphere.GetCenter(), xf.mScale);
  if (shape.HasLocalOffset()) {
    center = xf.mTransform.Rotate(center);
  }
  return CSphere(xf.mTransform.GetColumn(3) + center, radius);
}

COBBox TransformedCOBBoxFromOBBoxShapeData(const COBBoxShapeData& shape, const SShapeTransformData& xf) {
  const CVector3f half = CVector3f::ByElementMultiply(shape.GetSize() * 0.5f, xf.mScale) + xf.mOffset;
  CVector3f center = CVector3f::ByElementMultiply(shape.GetCenter(), xf.mScale);
  if (shape.HasLocalOffset()) {
    center = xf.mTransform.Rotate(center);
  }
  center = xf.mTransform.GetColumn(3) + center;
  const CVector3f& degrees = shape.GetAngles();
  const CMatrix3f rotation = CEulerAngles::ToMatrix3f(
      CEulerAngles::FromPitchRollYaw(CRelAngle::FromDegrees(degrees.GetX()), CRelAngle::FromDegrees(degrees.GetZ()),
                                     CRelAngle::FromDegrees(degrees.GetY()), CEulerAngles::kRO_PitchYawRoll));
  return COBBox(CTransform4f(xf.mTransform.BuildMatrix3f() * rotation, center).AsOrthonormalized(), half);
}

CCapsule TransformedCCapsuleFromCapsuleShapeData(const CCapsuleShapeData& data, const SShapeTransformData& xf) {
  const CCapsuleShape& shape = data.GetShape();
  CCapsule capsule = shape.GetCapsule();
  capsule.SetRadius(capsule.GetRadius() * xf.mScale.GetX() + xf.mOffset.GetX());
  CVector3f center = CVector3f::ByElementMultiply(shape.GetTransform().GetColumn(3), xf.mScale);
  if (shape.HasLocalOffset()) {
    center = xf.mTransform.Rotate(center);
  }
  center = xf.mTransform.GetColumn(3) + center;
  CTransform4f place =
      xf.mTransform.GetRotation() * shape.GetTransform().GetRotation() * CTransform4f::Scale(xf.mScale);
  place.SetTranslation(center);
  return capsule.GetTransformedCapsule(place);
}

CCappedCylinder TransformedCCappedCylinderFromCappedCylinderShapeData(const CCappedCylinderShapeData& data,
                                                                      const SShapeTransformData& xf) {
  const CCappedCylinderShape& shape = data.GetShape();
  CCappedCylinder cylinder = shape.GetCylinder();
  cylinder.SetLength(cylinder.GetLength() * xf.mScale.GetY() + xf.mOffset.GetY() * 2.f);
  cylinder.SetRadius(cylinder.GetRadius() * xf.mScale.GetX() + xf.mOffset.GetX());
  CVector3f center = CVector3f::ByElementMultiply(shape.GetTransform().GetColumn(3), xf.mScale);
  if (shape.HasLocalOffset()) {
    center = xf.mTransform.Rotate(center);
  }
  center = xf.mTransform.GetColumn(3) + center;
  CTransform4f place = xf.mTransform.GetRotation() * shape.GetTransform().GetRotation();
  place.SetTranslation(center);
  return cylinder.GetTransformedCylinder(place);
}

static inline bool IsPointInside(const CSphere& sphere, const CVector3f& point) {
  return (sphere.GetCenter() - point).MagSquared() <= sphere.GetRadius() * sphere.GetRadius();
}
static inline bool IsPointInside(const COBBox& box, const CVector3f& point) { return box.ClampToBox(point) == point; }
static inline bool IsPointInside(const CAABox& box, const CVector3f& point) { return box.PointInside(point); }
static inline bool IsPointInside(const CCapsule& capsule, const CVector3f& point) {
  return capsule.PointInside(point);
}
static inline bool IsPointInside(const CCappedCylinder& cylinder, const CVector3f& point) {
  return cylinder.PointInside(point);
}

bool PointInside(const CVector3f& point, const IPrimitiveShapeData* shape, const SShapeTransformData& xf) {
  switch (shape->GetTypedefInterfaceType()) {
  case kAABox:
    return IsPointInside(TransformedCAABoxFromCAABoxShapeData(AsAABox(*shape), xf), point);
  case kOBBox:
    return IsPointInside(TransformedCOBBoxFromOBBoxShapeData(AsOBBox(*shape), xf), point);
  case kCappedCylinder:
    return IsPointInside(TransformedCCappedCylinderFromCappedCylinderShapeData(AsCappedCylinder(*shape), xf), point);
  case kCapsule:
    return IsPointInside(TransformedCCapsuleFromCapsuleShapeData(AsCapsule(*shape), xf), point);
  case kSphere:
    return IsPointInside(TransformedSphereFromSphereShapeData(AsSphere(*shape), xf), point);
  default:
    return false;
  }
}

bool PointInsideShapeList(const CVector3f& point, const TPrimitiveShapeList& shapes, const SShapeTransformData& xf) {
  for (const auto& shape : shapes) {
    if (PointInside(point, shape.get(), xf)) {
      return true;
    }
  }
  return false;
}

template < typename Shape >
static inline void MovePointsInside(const Shape& shape, TPoints& points, TPoints& erased) {
  for (TPoints::iterator it = points.begin(); it != points.end();) {
    if (IsPointInside(shape, *it)) {
      erased.push_back(*it);
      if (it != points.end()) { // the last one takes its place
        *it = points.back();
        points.pop_back();
      }
    } else {
      ++it;
    }
  }
}

void ErasePointsInsideShapeList(TPoints& points, TPoints& erased, const TPrimitiveShapeList& shapes,
                                const SShapeTransformData& xf) {
  for (const auto& held : shapes) {
    const IPrimitiveShapeData* const shape = held.get();
    switch (shape->GetTypedefInterfaceType()) {
    case kAABox:
      MovePointsInside(TransformedCAABoxFromCAABoxShapeData(AsAABox(*shape), xf), points, erased);
      break;
    case kOBBox:
      MovePointsInside(TransformedCOBBoxFromOBBoxShapeData(AsOBBox(*shape), xf), points, erased);
      break;
    case kCappedCylinder:
      MovePointsInside(TransformedCCappedCylinderFromCappedCylinderShapeData(AsCappedCylinder(*shape), xf), points,
                       erased);
      break;
    case kCapsule:
      MovePointsInside(TransformedCCapsuleFromCapsuleShapeData(AsCapsule(*shape), xf), points, erased);
      break;
    case kSphere:
      MovePointsInside(TransformedSphereFromSphereShapeData(AsSphere(*shape), xf), points, erased);
      break;
    default:
      break;
    }
  }
}

CVector3f ClampPointToShape(const CVector3f& point, const IPrimitiveShapeData* shape, const SShapeTransformData& xf) {
  switch (shape->GetTypedefInterfaceType()) {
  case kAABox:
    return TransformedCAABoxFromCAABoxShapeData(AsAABox(*shape), xf).ClampToBox(point);
  case kOBBox:
    return TransformedCOBBoxFromOBBoxShapeData(AsOBBox(*shape), xf).ClampToBox(point);
  case kCappedCylinder: {
    const CCappedCylinder cylinder =
        TransformedCCappedCylinderFromCappedCylinderShapeData(AsCappedCylinder(*shape), xf);
    if (!cylinder.PointInside(point)) {
      return cylinder.ClampToSurface(point);
    }
    break;
  }
  case kCapsule: {
    const CCapsule capsule = TransformedCCapsuleFromCapsuleShapeData(AsCapsule(*shape), xf);
    if (!capsule.PointInside(point)) {
      return capsule.ClampToSurface(point);
    }
    break;
  }
  case kSphere:
    // On the surface even when the point is inside.
    return TransformedSphereFromSphereShapeData(AsSphere(*shape), xf).GetClosestPoint(point);
  default:
    break;
  }
  return point;
}

bool DoShapesOverlap(const CAABox& box, const IPrimitiveShapeData* shape, const SShapeTransformData& xf) {
  switch (shape->GetTypedefInterfaceType()) {
  case kAABox:
    return box.DoBoundsOverlap(TransformedCAABoxFromCAABoxShapeData(AsAABox(*shape), xf));
  case kOBBox:
    return TransformedCOBBoxFromOBBoxShapeData(AsOBBox(*shape), xf).IntersectsAABox(box);
  case kCappedCylinder:
    return NCollisionBoolean::Cylinder_AABox(
        TransformedCCappedCylinderFromCappedCylinderShapeData(AsCappedCylinder(*shape), xf), box);
  case kCapsule:
    return NCollisionBoolean::Capsule_AABox(TransformedCCapsuleFromCapsuleShapeData(AsCapsule(*shape), xf), box);
  case kSphere:
    return NCollisionBoolean::Sphere_AABox(TransformedSphereFromSphereShapeData(AsSphere(*shape), xf), box);
  default:
    return false;
  }
}

bool DoShapesOverlap(const CSphere& sphere, const IPrimitiveShapeData* shape, const SShapeTransformData& xf) {
  switch (shape->GetTypedefInterfaceType()) {
  case kAABox:
    return NCollisionBoolean::Sphere_AABox(sphere, TransformedCAABoxFromCAABoxShapeData(AsAABox(*shape), xf));
  case kOBBox:
    return NCollisionBoolean::Sphere_OBBox(sphere, TransformedCOBBoxFromOBBoxShapeData(AsOBBox(*shape), xf));
  case kCappedCylinder:
    return NCollisionBoolean::Cylinder_Sphere(
        TransformedCCappedCylinderFromCappedCylinderShapeData(AsCappedCylinder(*shape), xf), sphere);
  case kCapsule:
    return NCollisionBoolean::Capsule_Sphere(TransformedCCapsuleFromCapsuleShapeData(AsCapsule(*shape), xf), sphere);
  case kSphere:
    return NCollisionBoolean::Sphere_Sphere(sphere, TransformedSphereFromSphereShapeData(AsSphere(*shape), xf));
  default:
    return false;
  }
}

bool DoShapesOverlap(const COBBox& box, const IPrimitiveShapeData* shape, const SShapeTransformData& xf) {
  switch (shape->GetTypedefInterfaceType()) {
  case kAABox:
    return box.IntersectsAABox(TransformedCAABoxFromCAABoxShapeData(AsAABox(*shape), xf));
  case kOBBox:
    return box.OBBIntersectsBox(TransformedCOBBoxFromOBBoxShapeData(AsOBBox(*shape), xf));
  case kCappedCylinder:
    return NCollisionBoolean::Cylinder_OBBox(
        TransformedCCappedCylinderFromCappedCylinderShapeData(AsCappedCylinder(*shape), xf), box);
  case kCapsule:
    return NCollisionBoolean::Capsule_OBBox(TransformedCCapsuleFromCapsuleShapeData(AsCapsule(*shape), xf), box);
  case kSphere:
    return NCollisionBoolean::Sphere_OBBox(TransformedSphereFromSphereShapeData(AsSphere(*shape), xf), box);
  default:
    return false;
  }
}

bool DoShapesOverlap(const CCapsule& capsule, const IPrimitiveShapeData* shape, const SShapeTransformData& xf) {
  switch (shape->GetTypedefInterfaceType()) {
  case kAABox:
    return NCollisionBoolean::Capsule_AABox(capsule, TransformedCAABoxFromCAABoxShapeData(AsAABox(*shape), xf));
  case kOBBox:
    return NCollisionBoolean::Capsule_OBBox(capsule, TransformedCOBBoxFromOBBoxShapeData(AsOBBox(*shape), xf));
  case kCappedCylinder:
    return NCollisionBoolean::Cylinder_Capsule(
        TransformedCCappedCylinderFromCappedCylinderShapeData(AsCappedCylinder(*shape), xf), capsule);
  case kCapsule:
    return NCollisionBoolean::Capsule_Capsule(capsule, TransformedCCapsuleFromCapsuleShapeData(AsCapsule(*shape), xf));
  case kSphere:
    return NCollisionBoolean::Capsule_Sphere(capsule, TransformedSphereFromSphereShapeData(AsSphere(*shape), xf));
  default:
    return false;
  }
}

bool DoShapesOverlap(const CCappedCylinder& cylinder, const IPrimitiveShapeData* shape,
                     const SShapeTransformData& xf) {
  switch (shape->GetTypedefInterfaceType()) {
  case kAABox:
    return NCollisionBoolean::Cylinder_AABox(cylinder, TransformedCAABoxFromCAABoxShapeData(AsAABox(*shape), xf));
  case kOBBox:
    return NCollisionBoolean::Cylinder_OBBox(cylinder, TransformedCOBBoxFromOBBoxShapeData(AsOBBox(*shape), xf));
  case kCappedCylinder:
    return NCollisionBoolean::Cylinder_Cylinder(
        cylinder, TransformedCCappedCylinderFromCappedCylinderShapeData(AsCappedCylinder(*shape), xf));
  case kCapsule:
    return NCollisionBoolean::Cylinder_Capsule(cylinder,
                                               TransformedCCapsuleFromCapsuleShapeData(AsCapsule(*shape), xf));
  case kSphere:
    return NCollisionBoolean::Cylinder_Sphere(cylinder, TransformedSphereFromSphereShapeData(AsSphere(*shape), xf));
  default:
    return false;
  }
}

bool DoShapeListsOverlap(const TPrimitiveShapeList& a, const SShapeTransformData& xfA, const TPrimitiveShapeList& b,
                         const SShapeTransformData& xfB) {
  rstl::ncrc_ptr< IPrimitiveShapeData > shapeA;
  rstl::ncrc_ptr< IPrimitiveShapeData > shapeB;
  return DoShapeListsOverlap(a, xfA, b, xfB, shapeA, shapeB);
}

static inline bool DoShapesOverlap(const IPrimitiveShapeData& a, const SShapeTransformData& xfA,
                                   const IPrimitiveShapeData* b, const SShapeTransformData& xfB) {
  switch (a.GetTypedefInterfaceType()) {
  case kAABox:
    return DoShapesOverlap(TransformedCAABoxFromCAABoxShapeData(AsAABox(a), xfA), b, xfB);
  case kOBBox:
    return DoShapesOverlap(TransformedCOBBoxFromOBBoxShapeData(AsOBBox(a), xfA), b, xfB);
  case kCappedCylinder:
    return DoShapesOverlap(TransformedCCappedCylinderFromCappedCylinderShapeData(AsCappedCylinder(a), xfA), b, xfB);
  case kCapsule:
    return DoShapesOverlap(TransformedCCapsuleFromCapsuleShapeData(AsCapsule(a), xfA), b, xfB);
  case kSphere:
    return DoShapesOverlap(TransformedSphereFromSphereShapeData(AsSphere(a), xfA), b, xfB);
  default:
    return false;
  }
}

bool DoShapeListsOverlap(const TPrimitiveShapeList& a, const SShapeTransformData& xfA, const TPrimitiveShapeList& b,
                         const SShapeTransformData& xfB, rstl::ncrc_ptr< IPrimitiveShapeData >& shapeA,
                         rstl::ncrc_ptr< IPrimitiveShapeData >& shapeB) {
  for (const auto& first : a) {
    if (first.get() == nullptr) {
      continue;
    }
    for (const auto& second : b) {
      if (second.get() != nullptr && DoShapesOverlap(*first, xfA, second.get(), xfB)) {
        shapeA = first;
        shapeB = second;
        return true;
      }
    }
  }
  return false;
}

bool DoBoundsOverlap(const CStateManager& mgr, const ITouchableGOC& a, const ITouchableGOC& b) {
  return DoBoundsOverlap(mgr, a, CVector3f::skZeroVector, b, CVector3f::skZeroVector);
}

// Bounds that override an object's shapes take their place.
bool DoBoundsOverlap(const CStateManager& mgr, const ITouchableGOC& a, const CVector3f& growA, const ITouchableGOC& b,
                     const CVector3f& growB) {
  const CTransform4f& xfA = a.GetTouchableObjectTransform();
  const CVector3f& scaleA = a.GetTouchableObjectScale();
  const CTransform4f& xfB = b.GetTouchableObjectTransform();
  const CVector3f& scaleB = b.GetTouchableObjectScale();
  const rstl::optional_object< CAABox > boundsA = a.GetOverrideTouchBounds(mgr);
  const rstl::optional_object< CAABox > boundsB = b.GetOverrideTouchBounds(mgr);
  if (boundsA.valid() && boundsB.valid()) {
    const CAABox paddedA = boundsA->MakePaddedAABox(growA);
    const CAABox paddedB = boundsB->MakePaddedAABox(growB);
    return paddedA.DoBoundsOverlap(paddedB);
  }
  if (!boundsA.valid() && !boundsB.valid()) {
    const TPrimitiveShapeList& shapesA = a.GetPrimitiveShapeList();
    const TPrimitiveShapeList& shapesB = b.GetPrimitiveShapeList();
    return DoShapeListsOverlap(shapesA, SShapeTransformData(xfA, scaleA, growA), shapesB,
                               SShapeTransformData(xfB, scaleB, growB));
  }
  const CAABox box = boundsA.valid() ? boundsA->MakePaddedAABox(growA) : boundsB->MakePaddedAABox(growB);
  const TPrimitiveShapeList& shapes = boundsA.valid() ? b.GetPrimitiveShapeList() : a.GetPrimitiveShapeList();
  const SShapeTransformData xf =
      boundsA.valid() ? SShapeTransformData(xfB, scaleB, growB) : SShapeTransformData(xfA, scaleA, growA);
  for (TPrimitiveShapeList::const_iterator it = shapes.begin(); it != shapes.end(); ++it) {
    if (it->get() != nullptr && DoShapesOverlap(box, it->get(), xf)) {
      return true;
    }
  }
  return false;
}

bool DoBoundsOverlap(const CAABox& box, const ITouchableGOC& other, const CVector3f& grow) {
  const SShapeTransformData xf = TransformOf(other, grow);
  return DoBoundsOverlapWithShapeList(box, other.GetPrimitiveShapeList(), xf);
}

bool DoBoundsOverlapWithShapeList(const CAABox& box, const TPrimitiveShapeList& shapes, const SShapeTransformData& xf) {
  for (TPrimitiveShapeList::const_iterator it = shapes.begin(); it != shapes.end(); ++it) {
    if (it->get() != nullptr && DoShapesOverlap(box, it->get(), xf)) {
      return true;
    }
  }
  return false;
}

bool DoBoundsOverlap(const CSphere& sphere, const ITouchableGOC& other, const CVector3f& grow) {
  const SShapeTransformData xf = TransformOf(other, grow);
  return DoBoundsOverlapWithShapeList(sphere, other.GetPrimitiveShapeList(), xf);
}

bool DoBoundsOverlapWithShapeList(const CSphere& sphere, const TPrimitiveShapeList& shapes,
                                  const SShapeTransformData& xf) {
  for (const auto& shape : shapes) {
    if (shape.get() != nullptr && DoShapesOverlap(sphere, shape.get(), xf)) {
      return true;
    }
  }
  return false;
}

rstl::ncrc_ptr< IPrimitiveShapeData > GetFirstOverlappingShape(const CAABox& bounds, const ITouchableGOC& other,
                                                               const CVector3f& grow) {
  const SShapeTransformData xf = TransformOf(other, grow);
  for (TPrimitiveShapeList::const_iterator it = other.GetPrimitiveShapeList().begin();
       it != other.GetPrimitiveShapeList().end(); ++it) {
    if (it->get() != nullptr && DoShapesOverlap(bounds, it->get(), xf)) {
      return *it;
    }
  }
  return rstl::ncrc_ptr< IPrimitiveShapeData >();
}

bool HasPrimitiveShapes(const TPrimitiveShapeList& shapes) {
  for (TPrimitiveShapeList::const_iterator it = shapes.begin(); it != shapes.end(); ++it) {
    if (it->get() != nullptr && HasExtent((*it)->GetTypedefInterfaceType())) {
      return true;
    }
  }
  return false;
}

bool HasPrimitiveShapes(const TShapeProperties& shapes) {
  for (TShapeProperties::const_iterator it = shapes.begin(); it != shapes.end(); ++it) {
    if (it->get() != nullptr && HasExtent((*it)->GetTypedefInterfaceType())) {
      return true;
    }
  }
  return false;
}

void BuildPrimitiveShapeList(const TShapeProperties& from, const CEntityGOC& entity, const CVector3f& scale,
                             TPrimitiveShapeList& to) {
  if (HasPrimitiveShapes(from)) {
    to.clear();
    to.reserve(ulong(long(from.size())));
    for (const auto& data : from) {
      const rstl::auto_ptr< IPrimitiveShapeData > made = IPrimitiveShapeData::BuildFromScriptData(data);
      if (made.get() != nullptr) {
        to.push_back(rstl::ncrc_ptr< IPrimitiveShapeData >(made.owns() ? made.release() : nullptr));
      }
    }
  } else {
    const CAABox box(CVector3f(-0.5f, -0.5f, -0.5f), CVector3f(0.5f, 0.5f, 0.5f));
    to.clear();
    to.reserve(1);
    to.push_back(rstl::make_ncrc_ptr< CAABoxShapeData >(box));
  }
}

CAABox CalculatePrimitiveShapesBoundingBox(const TPrimitiveShapeList& shapes, const SShapeTransformData& xf) {
  const CVector3f position = xf.mTransform.GetColumn(3);
  CAABox bounds = HasPrimitiveShapes(shapes) ? CAABox::skInvertedBox : CAABox(position, position);
  for (TPrimitiveShapeList::const_iterator it = shapes.begin(); it != shapes.end(); ++it) {
    const IPrimitiveShapeData* const shape = it->get();
    if (shape == nullptr) {
      continue;
    }
    CAABox box;
    switch (shape->GetTypedefInterfaceType()) {
    case kAABox:
      box = TransformedCAABoxFromCAABoxShapeData(AsAABox(*shape), xf);
      break;
    case kOBBox:
      box = TransformedCOBBoxFromOBBoxShapeData(AsOBBox(*shape), xf).CalculateAABox();
      break;
    case kCappedCylinder:
      box = TransformedCCappedCylinderFromCappedCylinderShapeData(AsCappedCylinder(*shape), xf).CalculateAABox();
      break;
    case kCapsule:
      box = TransformedCCapsuleFromCapsuleShapeData(AsCapsule(*shape), xf).CalculateAABox();
      break;
    case kSphere:
      box = TransformedSphereFromSphereShapeData(AsSphere(*shape), xf).CalculateAABox();
      break;
    default:
      continue;
    }
    bounds.AccumulateBounds(box.GetMinPoint());
    bounds.AccumulateBounds(box.GetMaxPoint());
  }
  return bounds;
}

CVector3f GetShapeCenter(const IPrimitiveShapeData& shape, const SShapeTransformData& xf) {
  switch (shape.GetTypedefInterfaceType()) {
  case kAABox:
    return TransformedCAABoxFromCAABoxShapeData(AsAABox(shape), xf).GetCenterPoint();
  case kOBBox:
    return TransformedCOBBoxFromOBBoxShapeData(AsOBBox(shape), xf).GetTransform().GetColumn(3);
  case kCappedCylinder:
    return TransformedCCappedCylinderFromCappedCylinderShapeData(AsCappedCylinder(shape), xf).GetCenter();
  case kCapsule:
    return TransformedCCapsuleFromCapsuleShapeData(AsCapsule(shape), xf).GetCenter();
  case kSphere:
    return TransformedSphereFromSphereShapeData(AsSphere(shape), xf).GetCenter();
  default:
    return xf.mTransform.GetColumn(3);
  }
}

bool BoundsOverlapWithEntityWithComponent(const CStateManager& mgr, const CAABox& box, EComponentInterfaceType type) {
  CGameNearList near(mgr.GetObjectManager());
  mgr.TouchManager()->SortedLists().BuildNearList(near, box, nullptr);
  for (const TUniqueId& id : near.GetIds()) {
    const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(id);
    if (component != nullptr && component->EntityGOC() != nullptr &&
        component->EntityGOC()->GetFirstComponentByInterfaceType(mgr.GetObjectManager(), type) != kInvalidUniqueId) {
      return true;
    }
  }
  return false;
}

bool GetClosestPositionOnShape(const CEntityGOC& entity, const IPrimitiveShapeData& shape, const CVector3f& point,
                               CVector3f* closest) {
  const ETypedefInterfaceType type = shape.GetTypedefInterfaceType();
  const CEntityGOC::SPlacement& placement = entity.Placement();
  const SShapeTransformData xf(placement.mTransform, placement.mScale, CVector3f(0.f, 0.f, 0.f));
  switch (type) {
  case kAABox:
    *closest = TransformedCAABoxFromCAABoxShapeData(AsAABox(shape), xf).ClampToBox(point);
    return true;
  case kOBBox:
    *closest = TransformedCOBBoxFromOBBoxShapeData(AsOBBox(shape), xf).ClampToBox(point);
    return true;
  case kCappedCylinder:
    *closest =
        TransformedCCappedCylinderFromCappedCylinderShapeData(AsCappedCylinder(shape), xf).ClampToSurface(point);
    return true;
  case kCapsule:
    *closest = TransformedCCapsuleFromCapsuleShapeData(AsCapsule(shape), xf).ClampToSurface(point);
    return true;
  case kSphere:
    *closest = TransformedSphereFromSphereShapeData(AsSphere(shape), xf).ClampToSurface(point);
    return true;
  default:
    return false;
  }
}

float GetClosestPositionInPrimitives(const CEntityGOC& entity, const CVector3f& point,
                                     const TPrimitiveShapeList& shapes, CVector3f* closest) {
  CVector3f best(0.f, 0.f, 0.f);
  float bestDistance = kFarthest;
  for (const auto& shape : shapes) {
    if (shape.get() == nullptr) {
      continue;
    }
    CVector3f onShape(0.f, 0.f, 0.f);
    if (GetClosestPositionOnShape(entity, *shape, point, &onShape)) {
      const float distance = (point - onShape).MagSquared();
      if (distance < bestDistance) {
        best = onShape;
        bestDistance = distance;
      }
    }
  }
  if (closest != nullptr) {
    *closest = best;
  }
  return bestDistance;
}

float GetClosestPositionInComponents(const CStateManagerObject& objects, const CVector3f& point,
                                     const rstl::vector< TUniqueId >& components, CVector3f* closest) {
  CVector3f best(0.f, 0.f, 0.f);
  float bestDistance = kFarthest;
  for (const TUniqueId& id : components) {
    const CGameObjectComponent* const component = objects.GetComponentById(id);
    if (component == nullptr || component->EntityGOC() == nullptr) {
      continue;
    }
    const CEntityGOC& entity = *component->EntityGOC();
    const TUniqueId touchableId =
        entity.GetFirstComponentByInterfaceType(objects, EComponentInterfaceType(0x3f069be4));
    if (const ITouchableGOC* const touchable = AsTouchable(objects.GetComponentById(touchableId))) {
      CVector3f onShapes;
      const float distance =
          GetClosestPositionInPrimitives(entity, point, touchable->GetPrimitiveShapeList(), &onShapes);
      if (distance < bestDistance) {
        best = onShapes;
        bestDistance = distance;
      }
    }
  }
  if (closest != nullptr) {
    *closest = best;
  }
  return bestDistance;
}

void ConstrainTransformToVolumes(const CStateManagerObject& objects, const CEntityGOC& entity,
                                 const rstl::vector< TUniqueId >& volumes, const TPrimitiveShapeList& shapes,
                                 CTransform4f& xf) {
  if (volumes.empty() && shapes.empty()) {
    return;
  }
  const CVector3f position = xf.GetColumn(3);
  CVector3f inVolumes = position;
  const float volumeDistance = GetClosestPositionInComponents(objects, position, volumes, &inVolumes);
  CVector3f inShapes = position;
  const float shapeDistance = GetClosestPositionInPrimitives(entity, position, shapes, &inShapes);
  xf.SetTranslation(volumeDistance < shapeDistance ? inVolumes : inShapes);
}

float GetDistanceBetween(const CAABox& box, const ITouchableGOC& other, const CVector3f& grow) {
  const SShapeTransformData xf = TransformOf(other, grow);
  float closest = kFarthest;
  for (const auto& shape : other.GetPrimitiveShapeList()) {
    CAABox bounds = CAABox::skInvertedBox;
    switch (shape->GetTypedefInterfaceType()) {
    case kAABox:
      bounds = TransformedCAABoxFromCAABoxShapeData(AsAABox(*shape), xf);
      break;
    case kOBBox:
      bounds = TransformedCOBBoxFromOBBoxShapeData(AsOBBox(*shape), xf).CalculateAABox();
      break;
    case kCappedCylinder:
      bounds = TransformedCCappedCylinderFromCappedCylinderShapeData(AsCappedCylinder(*shape), xf).CalculateAABox();
      break;
    case kCapsule:
      bounds = TransformedCCapsuleFromCapsuleShapeData(AsCapsule(*shape), xf).CalculateAABox();
      break;
    case kSphere:
      bounds = TransformedSphereFromSphereShapeData(AsSphere(*shape), xf).CalculateAABox();
      break;
    default:
      break;
    }
    const float distance = CAABox::DistanceBetween(box, bounds);
    if (distance < closest) {
      closest = distance;
    }
  }
  return closest;
}

static inline float SphereVolume(float radius) { return 4.f / 3.f * radius * radius * radius * CMath::skPi; }

float CalculateShapeVolume(const rstl::ncrc_ptr< IPrimitiveShapeData >& shape, const SShapeTransformData& xf) {
  if (shape.get() == nullptr) {
    return 0.f;
  }
  switch (shape->GetTypedefInterfaceType()) {
  case kAABox:
    return TransformedCAABoxFromCAABoxShapeData(AsAABox(*shape), xf).GetVolume();
  case kOBBox: {
    const COBBox box = TransformedCOBBoxFromOBBoxShapeData(AsOBBox(*shape), xf);
    const CVector3f size = box.GetSize() * 2.f;
    return size.GetX() * size.GetY() * size.GetZ();
  }
  case kCappedCylinder: {
    const CCappedCylinder cylinder =
        TransformedCCappedCylinderFromCappedCylinderShapeData(AsCappedCylinder(*shape), xf);
    return cylinder.GetLength() * cylinder.GetRadius() * cylinder.GetRadius() * CMath::skPi;
  }
  case kCapsule: {
    const CCapsule capsule = TransformedCCapsuleFromCapsuleShapeData(AsCapsule(*shape), xf);
    const float radius = capsule.GetRadius();
    return SphereVolume(radius) +
           (capsule.GetPointA() - capsule.GetPointB()).Magnitude() * radius * radius * CMath::skPi;
  }
  case kSphere:
    return SphereVolume(TransformedSphereFromSphereShapeData(AsSphere(*shape), xf).GetRadius());
  default:
    return 0.f;
  }
}

static inline CVector3f RandomPointInBox(CRandom16& random, const CAABox& box) {
  CVector3f point;
  random.GetVector3f(&point);
  const CVector3f size = box.GetMaxPoint() - box.GetMinPoint();
  point.SetX(point.GetX() * size.GetX() + (box.GetCenterPoint().GetX() - size.GetX() * 0.5f));
  point.SetY(point.GetY() * size.GetY() + (box.GetCenterPoint().GetY() - size.GetY() * 0.5f));
  point.SetZ(point.GetZ() * size.GetZ() + (box.GetCenterPoint().GetZ() - size.GetZ() * 0.5f));
  return point;
}

// A corner of a box and the three edges that begin there.
struct SBoxEdges {
  inline SBoxEdges(const COBBox& box)
  : mCorner(Corner(box, 1.f, -1.f, -1.f))
  , mLeft(Corner(box, -1.f, -1.f, -1.f) - Corner(box, 1.f, -1.f, -1.f))
  , mUp(Corner(box, 1.f, 1.f, -1.f) - Corner(box, 1.f, -1.f, -1.f))
  , mForward(Corner(box, 1.f, -1.f, 1.f) - Corner(box, 1.f, -1.f, -1.f)) {}
  static inline CVector3f Corner(const COBBox& box, float x, float y, float z) {
    const CVector3f& half = box.GetSize();
    return box.GetTransform() * CVector3f(x < 0.f ? -half.GetX() : half.GetX(), y < 0.f ? -half.GetY() : half.GetY(),
                                          z < 0.f ? -half.GetZ() : half.GetZ());
  }
  inline CVector3f RandomPoint(CRandom16& random) const {
    CVector3f along;
    random.GetVector3f(&along);
    return mLeft * along.GetX() + mCorner + mForward * along.GetY() + mUp * along.GetZ();
  }

  CVector3f mCorner;
  CVector3f mLeft;
  CVector3f mUp;
  CVector3f mForward;
};

// Two directions across an axis.
struct SAcross {
  inline explicit SAcross(const CVector3f& axis) {
    const CVector3f other = __builtin_fabsf(CVector3f::Dot(axis, CVector3f(0.f, 1.f, 0.f))) >= 0.99f
                                ? CVector3f(1.f, 0.f, 0.f)
                                : CVector3f(0.f, 1.f, 0.f);
    mFirst = CVector3f::Cross(axis, other);
    mFirst.Normalize();
    mSecond = CVector3f::Cross(mFirst, axis);
    mSecond.Normalize();
  }

  CVector3f mFirst;
  CVector3f mSecond;
};

struct SRoundPlace {
  inline SRoundPlace(CRandom16& random, const SAcross& across, float radius, float length) {
    const float distance = radius * CMath::SqrtF(random.RangeF(0.f, 1.f));
    const float angle = random.RangeF(0.f, 6.2831855f);
    mAlong = random.RangeF(0.f, length);
    const float sine = CMath::FastSinR(angle);
    const float cosine = CMath::FastCosR(angle);
    mAcross = (across.mFirst * cosine + across.mSecond * sine) * distance;
  }

  CVector3f mAcross;
  float mAlong;
};

static inline CVector3f RandomPointInCylinder(CRandom16& random, const CCappedCylinder& cylinder, const CVector3f& axis,
                                              const SAcross& across) {
  const SRoundPlace place(random, across, cylinder.GetRadius(), cylinder.GetLength());
  return place.mAcross + (cylinder.GetCenter() - cylinder.GetAxis() * cylinder.GetHalfLength()) + axis * place.mAlong;
}

static inline CVector3f RandomPointAroundZero(CRandom16& random, float radius) {
  CVector3f offset;
  do {
    CVector3f point;
    random.GetVector3f(&point);
    offset = point * radius * 2.f - CVector3f(radius, radius, radius);
  } while (!(offset.MagSquared() <= radius * radius));
  return offset;
}

// In one of the two round ends.
static inline CVector3f RandomPointInEnds(CRandom16& random, const CCapsule& capsule, const CVector3f& axis,
                                          float radius) {
  const CVector3f offset = RandomPointAroundZero(random, radius);
  const bool atB = axis.MagSquared() > 0.f && CVector3f::Dot(axis, offset) > 0.f;
  return (atB ? capsule.GetPointB() : capsule.GetPointA()) + offset;
}

CVector3f GetRandomPointInShapeWithNormalizedDistribution(CRandom16& random,
                                                          const rstl::ncrc_ptr< IPrimitiveShapeData >& shape,
                                                          const SShapeTransformData& xf, float volume) {
  if (shape.get() == nullptr) {
    return CVector3f(0.f, 0.f, 0.f);
  }
  switch (shape->GetTypedefInterfaceType()) {
  case kAABox:
    return RandomPointInBox(random, TransformedCAABoxFromCAABoxShapeData(AsAABox(*shape), xf));
  case kOBBox:
    return SBoxEdges(TransformedCOBBoxFromOBBoxShapeData(AsOBBox(*shape), xf)).RandomPoint(random);
  case kCappedCylinder: {
    const CCappedCylinder cylinder =
        TransformedCCappedCylinderFromCappedCylinderShapeData(AsCappedCylinder(*shape), xf);
    const CVector3f axis = cylinder.GetAxis();
    return RandomPointInCylinder(random, cylinder, axis, SAcross(axis));
  }
  case kCapsule: {
    const CCapsule capsule = TransformedCCapsuleFromCapsuleShapeData(AsCapsule(*shape), xf);
    const float ends = SphereVolume(capsule.GetRadius());
    if (random.RangeF(0.f, 1.f) <= ends / volume) {
      return RandomPointInEnds(random, capsule, capsule.GetPointB() - capsule.GetPointA(), capsule.GetRadius());
    }
    CVector3f axis = capsule.GetPointB() - capsule.GetPointA();
    const float length = axis.NormalizeWithMagnitude();
    const SAcross across(axis);
    const SRoundPlace place(random, across, capsule.GetRadius(), length);
    return place.mAcross + capsule.GetPointA() + axis * place.mAlong;
  }
  case kSphere: {
    const CSphere sphere = TransformedSphereFromSphereShapeData(AsSphere(*shape), xf);
    return sphere.GetCenter() + RandomPointAroundZero(random, sphere.GetRadius());
  }
  default:
    return CVector3f(0.f, 0.f, 0.f);
  }
}

void GetRandomPointsInShapeWithNormalizedDistribution(CRandom16& random,
                                                      const rstl::ncrc_ptr< IPrimitiveShapeData >& shape,
                                                      const SShapeTransformData& xf, float volume, uint count,
                                                      TPoints& points) {
  if (shape.get() == nullptr) {
    return;
  }
  const uint first = points.size();
  points.resize_uninitialized(first + count);
  switch (shape->GetTypedefInterfaceType()) {
  case kAABox: {
    const CAABox box = TransformedCAABoxFromCAABoxShapeData(AsAABox(*shape), xf);
    for (uint i = 0; i < count; ++i) {
      points[first + i] = RandomPointInBox(random, box);
    }
    break;
  }
  case kOBBox: {
    const SBoxEdges edges(TransformedCOBBoxFromOBBoxShapeData(AsOBBox(*shape), xf));
    for (uint i = 0; i < count; ++i) {
      points[first + i] = edges.RandomPoint(random);
    }
    break;
  }
  case kCappedCylinder: {
    const CCappedCylinder cylinder =
        TransformedCCappedCylinderFromCappedCylinderShapeData(AsCappedCylinder(*shape), xf);
    const CVector3f axis = cylinder.GetAxis();
    const SAcross across(axis);
    for (uint i = 0; i < count; ++i) {
      points[first + i] = RandomPointInCylinder(random, cylinder, axis, across);
    }
    break;
  }
  case kCapsule: {
    const CCapsule capsule = TransformedCCapsuleFromCapsuleShapeData(AsCapsule(*shape), xf);
    const float radius = capsule.GetRadius();
    const float ends = SphereVolume(radius) / volume;
    CVector3f axis = capsule.GetPointB() - capsule.GetPointA();
    const float length = axis.NormalizeOrZeroWithMagnitude();
    const SAcross across(axis);
    for (uint i = 0; i < count; ++i) {
      CVector3f point;
      if (random.RangeF(0.f, 1.f) <= ends) {
        point = RandomPointInEnds(random, capsule, axis, radius);
      } else {
        const SRoundPlace place(random, across, capsule.GetRadius(), length);
        point = place.mAcross + capsule.GetPointA() + axis * place.mAlong;
      }
      points[first + i] = point;
    }
    break;
  }
  case kSphere: {
    const CSphere sphere = TransformedSphereFromSphereShapeData(AsSphere(*shape), xf);
    for (uint i = 0; i < count; ++i) {
      points[first + i] = sphere.GetCenter() + RandomPointAroundZero(random, sphere.GetRadius());
    }
    break;
  }
  default:
    break;
  }
}

} // namespace NTouchableUtils
