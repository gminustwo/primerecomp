#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CNearList.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/TPrimitiveShapeList.hpp"
#include "types.h"

class CEntityGOC;

class CAABox;
class CAABoxShapeData;
class CCappedCylinder;
class CCappedCylinderShapeData;
class CCapsule;
class CCapsuleShapeData;
class COBBox;
class COBBoxShapeData;
class CRandom16;
class CSphere;
class CSphereShapeData;
class CStateManager;
class CStateManagerObject;
class IPrimitiveShapeData;
class ITouchableGOC;
enum EComponentInterfaceType : int;
struct SLdrIPrimitiveShapeData;

// Whether shapes touch, what is inside them, the closest point on them and random points in them.
namespace NTouchableUtils {
// The shapes in an object's properties. The name is a guess.
typedef rstl::vector< rstl::rc_ptr< SLdrIPrimitiveShapeData >, SLdrAllocator > TShapeProperties;

// Where an object's shapes are. The names are guesses.
struct SShapeTransformData {
  inline SShapeTransformData(const CTransform4f& xf)
  : mTransform(xf), mScale(CVector3f::skOneVector), mOffset(CVector3f::skZeroVector) {}
  inline SShapeTransformData(const CTransform4f& xf, const CVector3f& scale, const CVector3f& offset)
  : mTransform(xf), mScale(scale), mOffset(offset) {}

  CTransform4f mTransform;
  CVector3f mScale;
  CVector3f mOffset;
};
CHECK_SIZEOF(SShapeTransformData, 0x48);

// Touchable objects near something: up to 128.
class CGameNearList : public CNearList {
public:
  CGameNearList(const CStateManagerObject& objects);
};
CHECK_SIZEOF(CGameNearList, 0x204);

CAABox TransformedCAABoxFromCAABoxShapeData(const CAABoxShapeData& shape, const SShapeTransformData& xf);
CSphere TransformedSphereFromSphereShapeData(const CSphereShapeData& shape, const SShapeTransformData& xf);
COBBox TransformedCOBBoxFromOBBoxShapeData(const COBBoxShapeData& shape, const SShapeTransformData& xf);
CCapsule TransformedCCapsuleFromCapsuleShapeData(const CCapsuleShapeData& shape, const SShapeTransformData& xf);
CCappedCylinder TransformedCCappedCylinderFromCappedCylinderShapeData(const CCappedCylinderShapeData& shape,
                                                                      const SShapeTransformData& xf);

bool PointInside(const CVector3f& point, const IPrimitiveShapeData* shape, const SShapeTransformData& xf);
bool PointInsideShapeList(const CVector3f& point, const TPrimitiveShapeList& shapes, const SShapeTransformData& xf);
// Moves the points that are in one of the shapes from the first list to the second.
void ErasePointsInsideShapeList(rstl::growable_reserved_vector< CVector3f, 64 >& points,
                                rstl::growable_reserved_vector< CVector3f, 64 >& erased,
                                const TPrimitiveShapeList& shapes, const SShapeTransformData& xf);
// The point itself when it is inside.
CVector3f ClampPointToShape(const CVector3f& point, const IPrimitiveShapeData* shape, const SShapeTransformData& xf);

bool DoShapesOverlap(const CAABox& box, const IPrimitiveShapeData* shape, const SShapeTransformData& xf);
bool DoShapesOverlap(const CSphere& sphere, const IPrimitiveShapeData* shape, const SShapeTransformData& xf);
bool DoShapesOverlap(const COBBox& box, const IPrimitiveShapeData* shape, const SShapeTransformData& xf);
bool DoShapesOverlap(const CCapsule& capsule, const IPrimitiveShapeData* shape, const SShapeTransformData& xf);
bool DoShapesOverlap(const CCappedCylinder& cylinder, const IPrimitiveShapeData* shape, const SShapeTransformData& xf);
bool DoShapeListsOverlap(const TPrimitiveShapeList& a, const SShapeTransformData& xfA, const TPrimitiveShapeList& b,
                         const SShapeTransformData& xfB);
// Also gives the first two that do.
bool DoShapeListsOverlap(const TPrimitiveShapeList& a, const SShapeTransformData& xfA, const TPrimitiveShapeList& b,
                         const SShapeTransformData& xfB, rstl::ncrc_ptr< IPrimitiveShapeData >& shapeA,
                         rstl::ncrc_ptr< IPrimitiveShapeData >& shapeB);

bool DoBoundsOverlap(const CStateManager& mgr, const ITouchableGOC& a, const ITouchableGOC& b);
bool DoBoundsOverlap(const CStateManager& mgr, const ITouchableGOC& a, const CVector3f& growA, const ITouchableGOC& b,
                     const CVector3f& growB);
bool DoBoundsOverlap(const CAABox& box, const ITouchableGOC& other, const CVector3f& grow);
bool DoBoundsOverlapWithShapeList(const CAABox& box, const TPrimitiveShapeList& shapes, const SShapeTransformData& xf);
bool DoBoundsOverlap(const CSphere& sphere, const ITouchableGOC& other, const CVector3f& grow);
bool DoBoundsOverlapWithShapeList(const CSphere& sphere, const TPrimitiveShapeList& shapes,
                                  const SShapeTransformData& xf);
// Null when there is none.
rstl::ncrc_ptr< IPrimitiveShapeData > GetFirstOverlappingShape(const CAABox& bounds, const ITouchableGOC& other,
                                                               const CVector3f& grow);

// Whether one of them has an extent. A point hasn't.
bool HasPrimitiveShapes(const TPrimitiveShapeList& shapes);
bool HasPrimitiveShapes(const TShapeProperties& shapes);
// An object's shapes from the ones in its properties; a box around its origin if there are none.
void BuildPrimitiveShapeList(const TShapeProperties& from, const CEntityGOC& entity, const CVector3f& scale,
                             TPrimitiveShapeList& to);
CAABox CalculatePrimitiveShapesBoundingBox(const TPrimitiveShapeList& shapes, const SShapeTransformData& xf);
CVector3f GetShapeCenter(const IPrimitiveShapeData& shape, const SShapeTransformData& xf);
// Whether an object with such a component is near the box.
bool BoundsOverlapWithEntityWithComponent(const CStateManager& mgr, const CAABox& box, EComponentInterfaceType type);

bool GetClosestPositionOnShape(const CEntityGOC& entity, const IPrimitiveShapeData& shape, const CVector3f& point,
                               CVector3f* closest);
// Return the square of the distance to the closest position, which may be left out.
float GetClosestPositionInPrimitives(const CEntityGOC& entity, const CVector3f& point,
                                     const TPrimitiveShapeList& shapes, CVector3f* closest);
float GetClosestPositionInComponents(const CStateManagerObject& objects, const CVector3f& point,
                                     const rstl::vector< TUniqueId >& components, CVector3f* closest);
// Keeps the place within the object's own shapes and those of the volumes.
void ConstrainTransformToVolumes(const CStateManagerObject& objects, const CEntityGOC& entity,
                                 const rstl::vector< TUniqueId >& volumes, const TPrimitiveShapeList& shapes,
                                 CTransform4f& xf);
float GetDistanceBetween(const CAABox& box, const ITouchableGOC& other, const CVector3f& grow);

float CalculateShapeVolume(const rstl::ncrc_ptr< IPrimitiveShapeData >& shape, const SShapeTransformData& xf);
// The volume is the shape's.
CVector3f GetRandomPointInShapeWithNormalizedDistribution(CRandom16& random,
                                                          const rstl::ncrc_ptr< IPrimitiveShapeData >& shape,
                                                          const SShapeTransformData& xf, float volume);
void GetRandomPointsInShapeWithNormalizedDistribution(CRandom16& random,
                                                      const rstl::ncrc_ptr< IPrimitiveShapeData >& shape,
                                                      const SShapeTransformData& xf, float volume, uint count,
                                                      rstl::growable_reserved_vector< CVector3f, 64 >& points);
} // namespace NTouchableUtils
