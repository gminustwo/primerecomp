#include "Kyoto/Physics/CPhysicsBroadPhase.hpp"

#include "Collision/CCollidableAABox.hpp"
#include "Collision/ICollisionFilter.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Physics/NPhysicsUtils.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "rstl/algorithm.hpp"

// Whether the filter lets the object through, which counts as a box here.
static inline bool passes_filter(const TPhysicsObjectId& id, const CAABox& box, const CCollisionMaterial& material,
                                 const ICollisionFilter& filter) {
  CCollidableAABox collidable(kInvalidUniqueId, material, box);
  collidable.SetPhysicsObjectId(id);
  return filter.Passes(collidable, material);
}

static inline void add_near(const TPhysicsObjectId& id, NPhysicsTypes::CPhysicsNearList& nearList) {
  if (nearList.size() < nearList.capacity()) {
    nearList.push_back(id);
  }
}

static inline CAABox get_swept_box(const CAABox& box, const CVector3f& motion) {
  CAABox swept = box;
  const CAABox moved = box.GetTranslatedAABox(motion);
  swept.AccumulateBounds(moved.GetMinPoint());
  swept.AccumulateBounds(moved.GetMaxPoint());
  return swept;
}

static inline CAABox get_ray_box(const CFixedLengthRay& ray) {
  CAABox box(ray.GetStart(), ray.GetStart());
  box.AccumulateBounds(ray.GetEnd());
  return box;
}

CPhysicsBroadPhase::CPhysicsBroadPhase() {}

void CPhysicsBroadPhase::UpdateObject(const TPhysicsObjectId& id, const CAABox& box,
                                      const CCollisionMaterial& material, NPhysicsTypes::EObjectType type) {
  if (type == NPhysicsTypes::kOT_Static) {
    mTree.AddObject(id, box, material);
    return;
  }
  const entries::iterator at = rstl::lower_bound(mObjects.begin(), mObjects.end(), id, SEntryLess());
  if (at != mObjects.end() && at->mId == id) {
    at->mBox = box;
    at->mMaterial = material;
  } else {
    mObjects.insert(at, SEntry(id, box, material));
  }
}

void CPhysicsBroadPhase::RemoveObject(const TPhysicsObjectId& id) {
  const entries::iterator at = rstl::binary_find(mObjects.begin(), mObjects.end(), id, SEntryLess());
  if (at != mObjects.end()) {
    mObjects.erase(at, at + 1);
    return;
  }
  mTree.RemoveObject(id);
}

void CPhysicsBroadPhase::FindOverlap(const CAABox& box, const TPhysicsObjectId& self,
                                     NPhysicsTypes::CPhysicsNearList& nearList) const {
  nearList.clear();
  mTree.FindOverlap(box, self, nearList);
  for (entries::const_iterator it = mObjects.begin(); it != mObjects.end(); ++it) {
    if (it->mId != self && it->mBox.DoBoundsOverlap(box)) {
      add_near(it->mId, nearList);
    }
  }
}

void CPhysicsBroadPhase::FindOverlap(const CAABox& box, const TPhysicsObjectId& self, const ICollisionFilter& filter,
                                     NPhysicsTypes::CPhysicsNearList& nearList) const {
  nearList.clear();
  mTree.FindOverlap(box, self, filter, nearList);
  for (entries::const_iterator it = mObjects.begin(); it != mObjects.end(); ++it) {
    if (it->mId != self && it->mBox.DoBoundsOverlap(box) && passes_filter(it->mId, it->mBox, it->mMaterial, filter)) {
      add_near(it->mId, nearList);
    }
  }
}

void CPhysicsBroadPhase::FindOverlap(const CFixedLengthRay& ray, const TPhysicsObjectId& self,
                                     NPhysicsTypes::CPhysicsNearList& nearList) const {
  nearList.clear();
  mTree.FindOverlap(ray, self, nearList);
  const CAABox box = get_ray_box(ray);
  const CVector3f inverted = NPhysicsUtils::build_inverted_ray(ray.GetDirection());
  for (entries::const_iterator it = mObjects.begin(); it != mObjects.end(); ++it) {
    if (it->mId != self && it->mBox.DoBoundsOverlap(box) &&
        NPhysicsUtils::invray_check_aabox_boolean(ray.GetStart(), inverted, ray.GetLength(), it->mBox)) {
      add_near(it->mId, nearList);
    }
  }
}

void CPhysicsBroadPhase::FindOverlap(const CFixedLengthRay& ray, const TPhysicsObjectId& self,
                                     const ICollisionFilter& filter, NPhysicsTypes::CPhysicsNearList& nearList) const {
  nearList.clear();
  mTree.FindOverlap(ray, self, filter, nearList);
  const CAABox box = get_ray_box(ray);
  const CVector3f inverted = NPhysicsUtils::build_inverted_ray(ray.GetDirection());
  for (entries::const_iterator it = mObjects.begin(); it != mObjects.end(); ++it) {
    if (it->mId != self && it->mBox.DoBoundsOverlap(box) &&
        NPhysicsUtils::invray_check_aabox_boolean(ray.GetStart(), inverted, ray.GetLength(), it->mBox) &&
        passes_filter(it->mId, it->mBox, it->mMaterial, filter)) {
      add_near(it->mId, nearList);
    }
  }
}

void CPhysicsBroadPhase::FindSweptOverlap(const CAABox& box, const CVector3f& motion, const TPhysicsObjectId& self,
                                          NPhysicsTypes::CPhysicsNearList& nearList) const {
  nearList.clear();
  mTree.FindSweptOverlap(box, motion, self, nearList);
  const CAABox swept = get_swept_box(box, motion);
  for (entries::const_iterator it = mObjects.begin(); it != mObjects.end(); ++it) {
    if (it->mId != self && it->mBox.DoBoundsOverlap(swept)) {
      add_near(it->mId, nearList);
    }
  }
}

void CPhysicsBroadPhase::FindSweptOverlap(const CAABox& box, const CVector3f& motion, const TPhysicsObjectId& self,
                                          const ICollisionFilter& filter,
                                          NPhysicsTypes::CPhysicsNearList& nearList) const {
  nearList.clear();
  mTree.FindSweptOverlap(box, motion, self, filter, nearList);
  const CAABox swept = get_swept_box(box, motion);
  for (entries::const_iterator it = mObjects.begin(); it != mObjects.end(); ++it) {
    if (it->mId != self && it->mBox.DoBoundsOverlap(swept) &&
        passes_filter(it->mId, it->mBox, it->mMaterial, filter)) {
      add_near(it->mId, nearList);
    }
  }
}

void CPhysicsBroadPhase::RemoveAllObjects() {
  mObjects.clear();
  mTree.RemoveAllObjects();
}
