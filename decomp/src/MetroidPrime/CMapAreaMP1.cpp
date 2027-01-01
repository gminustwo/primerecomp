#include "MetroidPrime/CMapAreaMP1.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/NCollisionRayCast.hpp"
#include "MetroidPrime/CUniverseInfoMP1.hpp"

#include <float.h>

CMapAreaMP1::CMapAreaMP1()
: mAreaAssetId(CObjectId::Invalid())
, mAreaIndex(-1)
, mVisibilityMode(kVM_Never)
, mTransform(CTransform4f::skIdentity)
, x60_(0.f, 0.f, 0.f) {}

CMapAreaMP1::CMapAreaMP1(const CGuiMap::SAreaMapData& data)
: mAreaAssetId(data.mAreaAssetId)
, mName(data.mName)
, mAreaIndex(data.mAreaIndex)
, mVisibilityMode(data.mVisibilityMode)
, mTransform(data.mTransform)
, x60_(data.x60_)
, mCollision(data.mCollision) {
  const CUniverseInfoMP1::TMappableObjects& objects = *gpUniverseInfo->GetMappableObjects(mAreaAssetId);
  mObjects.reserve(objects.size());
  for (CUniverseInfoMP1::TMappableObjects::const_iterator it = objects.begin(); it != objects.end(); ++it) {
    mObjects.push_back(CMappableObjectMP1(*it, mAreaAssetId, mTransform));
  }
}

CMapAreaMP1::~CMapAreaMP1() {}

bool CMapAreaMP1::GetIsVisibleToAutoMapper(bool worldVisible, bool areaVisited) const {
  switch (mVisibilityMode) {
  case kVM_MapStationOrVisit:
    return worldVisible || areaVisited;
  case kVM_Visit:
    return areaVisited;
  case kVM_Never:
    return false;
  default:
    return true;
  }
}

const CAABox& CMapAreaMP1::GetBoundingBox() const {
  return mCollision ? mCollision->GetNode(0).GetBox() : CAABox::skZeroBox;
}

bool CMapAreaMP1::TestCollision(const CFixedLengthRay& ray, bool objects, CVector3f& point, CUnitVector3f& normal,
                                float& distance) const {
  CVector3f hitPoint(0.f, 0.f, 0.f);
  CUnitVector3f hitNormal(CVector3f::skUpVector);
  float hitDistance = 0.f;
  float nearest = FLT_MAX;
  bool hit = false;
  if (NCollisionRayCast::AABoxCollisionTree(ray, *mCollision, NCollisionRayCast::kBT_Unknown0, hitPoint, hitNormal, hitDistance) ==
      NCollisionRayCast::kRR_Hit) {
    point = hitPoint;
    normal = hitNormal;
    distance = hitDistance;
    nearest = hitDistance;
    hit = true;
  }
  if (objects) {
    for (rstl::vector< CMappableObjectMP1 >::const_iterator it = mObjects.begin(); it != mObjects.end(); ++it) {
      if (it->TestCollision(ray, hitPoint, hitNormal, hitDistance) && hitDistance < nearest) {
        point = hitPoint;
        normal = hitNormal;
        distance = hitDistance;
        nearest = hitDistance;
        hit = true;
      }
    }
  }
  return hit;
}
