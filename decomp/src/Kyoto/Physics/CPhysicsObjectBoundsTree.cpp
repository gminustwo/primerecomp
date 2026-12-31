#include "Kyoto/Physics/CPhysicsBroadPhase.hpp"

#include "Collision/CCollidableAABox.hpp"
#include "Collision/CCollisionFrustum6.hpp"
#include "Collision/ICollisionFilter.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Physics/NPhysicsUtils.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/iterator.hpp"
#include "rstl/reserve_by_doubling.hpp"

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

CPhysicsObjectBoundsTree::CPhysicsObjectBoundsTree()
: mRoot(kInvalidPhysicsObjectId, CAABox::skInvertedBox, CCollisionMaterial::EmptyCollisionMaterial())
, mNumObjects(0)
, mNumBranches(0) {}

CPhysicsObjectBoundsTree::~CPhysicsObjectBoundsTree() { RemoveAllObjects(); }

// The list of ids keeps its items: the game's own.
void CPhysicsObjectBoundsTree::RemoveAllObjects() {
  entry_stack stack;
  stack.push_back(&mRoot);
  do {
    SObjectEntry* entry = stack.back();
    stack.pop_back();
    SObjectEntry* left = entry->mLeft;
    SObjectEntry* right = entry->mRight;
    if (left != nullptr) {
      if (left->mId == kInvalidPhysicsObjectId) {
        stack.push_back(left);
      } else {
        delete left;
      }
    }
    if (right != nullptr) {
      if (right->mId == kInvalidPhysicsObjectId) {
        stack.push_back(right);
      } else {
        delete right;
      }
    }
    if (entry->mParent != nullptr) {
      delete entry;
    }
  } while (!stack.empty());
  mRoot.mLeft = nullptr;
  mRoot.mRight = nullptr;
  mRoot.mBox = CAABox::skInvertedBox;
  mNumObjects = 0;
  mNumBranches = 0;
}

void CPhysicsObjectBoundsTree::AddObject(const TPhysicsObjectId& id, const CAABox& box,
                                         const CCollisionMaterial& material) {
  rstl::reserve_by_doubling(mIds, ulong(long(mIds.size() + 1)), 1);
  const id_vector::iterator at = rstl::lower_bound(mIds.begin(), mIds.end(), id, SIdLess());
  if (at != mIds.end() && *at == id) {
    return;
  }
  mIds.insert_into(at, 1, rstl::const_counting_iterator< TPhysicsObjectId >(&id, 0));

  SObjectEntry* added = NEW SObjectEntry(id, box, material);
  const CVector3f center = box.GetCenterPoint();
  ++mNumObjects;
  SObjectEntry* entry = &mRoot;
  while (entry != nullptr) {
    if (entry->mLeft == nullptr && entry->mId == kInvalidPhysicsObjectId) {
      added->mParent = entry;
      entry->mLeft = added;
      break;
    }
    if (entry->mRight == nullptr && entry->mId == kInvalidPhysicsObjectId) {
      added->mParent = entry;
      entry->mRight = added;
      break;
    }
    if (entry->mId != kInvalidPhysicsObjectId) {
      // An object was here: both go under a new entry.
      ++mNumBranches;
      CAABox both = box;
      both.AccumulateBounds(entry->mBox.GetMinPoint());
      both.AccumulateBounds(entry->mBox.GetMaxPoint());
      SObjectEntry* parent = entry->mParent;
      SObjectEntry* branch =
          NEW SObjectEntry(kInvalidPhysicsObjectId, both, CCollisionMaterial::EmptyCollisionMaterial());
      if (parent->mRight == entry) {
        parent->mRight = branch;
      } else {
        parent->mLeft = branch;
      }
      branch->mParent = parent;
      branch->mLeft = added;
      branch->mRight = entry;
      entry->mParent = branch;
      added->mParent = branch;
      break;
    }
    const float left = (entry->mLeft->mBox.GetCenterPoint() - center).MagSquared();
    const float right = (entry->mRight->mBox.GetCenterPoint() - center).MagSquared();
    entry = left < right ? entry->mLeft : entry->mRight;
  }
  UpdateBounds(added);
}

void CPhysicsObjectBoundsTree::UpdateBounds(SObjectEntry* entry) {
  CAABox box = entry->mBox;
  for (SObjectEntry* parent = entry->mParent; parent != nullptr; parent = parent->mParent) {
    if (parent->mLeft != nullptr) {
      box.AccumulateBounds(parent->mLeft->mBox.GetMinPoint());
      box.AccumulateBounds(parent->mLeft->mBox.GetMaxPoint());
    }
    if (parent->mRight != nullptr) {
      box.AccumulateBounds(parent->mRight->mBox.GetMinPoint());
      box.AccumulateBounds(parent->mRight->mBox.GetMaxPoint());
    }
    parent->mBox = box;
  }
}

void CPhysicsObjectBoundsTree::RemoveObject(const TPhysicsObjectId& id) {
  const id_vector::iterator at = rstl::binary_find(mIds.begin(), mIds.end(), id, SIdLess());
  if (at != mIds.end()) {
    mIds.erase(at);
  }

  entry_stack stack;
  stack.push_back(&mRoot);
  SObjectEntry* entry;
  for (;;) {
    entry = stack.back();
    stack.pop_back();
    if (entry->mId == id) {
      break;
    }
    if (entry->mLeft != nullptr) {
      stack.push_back(entry->mLeft);
    }
    if (entry->mRight != nullptr) {
      stack.push_back(entry->mRight);
    }
    if (stack.empty()) {
      return;
    }
  }

  SObjectEntry* parent = entry->mParent;
  SObjectEntry* above = parent->mParent;
  if (above == nullptr) {
    if (parent->mLeft == entry) {
      parent->mLeft = nullptr;
    } else {
      parent->mRight = nullptr;
    }
  } else {
    // The other child takes the parent's place.
    SObjectEntry* other = parent->mLeft == entry ? parent->mRight : parent->mLeft;
    if (above->mLeft == parent) {
      above->mLeft = other;
    } else {
      above->mRight = other;
    }
    other->mParent = above;
    --mNumBranches;
    delete parent;
    UpdateBounds(above);
  }
  --mNumObjects;
  delete entry;
}

void CPhysicsObjectBoundsTree::FindOverlap(const CAABox& box, const TPhysicsObjectId& self,
                                           NPhysicsTypes::CPhysicsNearList& nearList) const {
  const_entry_stack stack;
  stack.push_back(&mRoot);
  do {
    if (nearList.size() == nearList.capacity()) {
      return;
    }
    const SObjectEntry* entry = stack.back();
    stack.pop_back();
    if (entry->mId == kInvalidPhysicsObjectId) {
      if (entry->mLeft != nullptr && box.DoBoundsOverlap(entry->mLeft->mBox)) {
        stack.push_back(entry->mLeft);
      }
      if (entry->mRight != nullptr && box.DoBoundsOverlap(entry->mRight->mBox)) {
        stack.push_back(entry->mRight);
      }
    } else if (entry->mBox.DoBoundsOverlap(box) && entry->mId != self) {
      add_near(entry->mId, nearList);
    }
  } while (!stack.empty());
}

void CPhysicsObjectBoundsTree::FindOverlap(const CAABox& box, const TPhysicsObjectId& self,
                                           const ICollisionFilter& filter,
                                           NPhysicsTypes::CPhysicsNearList& nearList) const {
  const_entry_stack stack;
  stack.push_back(&mRoot);
  do {
    if (nearList.size() == nearList.capacity()) {
      return;
    }
    const SObjectEntry* entry = stack.back();
    stack.pop_back();
    if (entry->mId == kInvalidPhysicsObjectId) {
      if (entry->mLeft != nullptr && box.DoBoundsOverlap(entry->mLeft->mBox)) {
        stack.push_back(entry->mLeft);
      }
      if (entry->mRight != nullptr && box.DoBoundsOverlap(entry->mRight->mBox)) {
        stack.push_back(entry->mRight);
      }
    } else if (entry->mBox.DoBoundsOverlap(box) && entry->mId != self &&
               passes_filter(entry->mId, entry->mBox, entry->mMaterial, filter)) {
      add_near(entry->mId, nearList);
    }
  } while (!stack.empty());
}

void CPhysicsObjectBoundsTree::FindOverlap(const CFixedLengthRay& ray, const TPhysicsObjectId& self,
                                           NPhysicsTypes::CPhysicsNearList& nearList) const {
  const CAABox box = get_ray_box(ray);
  const CVector3f inverted = NPhysicsUtils::build_inverted_ray(ray.GetDirection());
  const float length = ray.GetLength();
  const_entry_stack stack;
  stack.push_back(&mRoot);
  do {
    if (nearList.size() == nearList.capacity()) {
      return;
    }
    const SObjectEntry* entry = stack.back();
    stack.pop_back();
    if (entry->mId == kInvalidPhysicsObjectId) {
      if (entry->mLeft != nullptr && box.DoBoundsOverlap(entry->mLeft->mBox) &&
          NPhysicsUtils::invray_check_aabox_boolean(ray.GetStart(), inverted, length, entry->mLeft->mBox)) {
        stack.push_back(entry->mLeft);
      }
      if (entry->mRight != nullptr && box.DoBoundsOverlap(entry->mRight->mBox) &&
          NPhysicsUtils::invray_check_aabox_boolean(ray.GetStart(), inverted, length, entry->mRight->mBox)) {
        stack.push_back(entry->mRight);
      }
    } else if (entry->mId != self && entry->mBox.DoBoundsOverlap(box) &&
               NPhysicsUtils::invray_check_aabox_boolean(ray.GetStart(), inverted, length, entry->mBox)) {
      add_near(entry->mId, nearList);
    }
  } while (!stack.empty());
}

void CPhysicsObjectBoundsTree::FindOverlap(const CFixedLengthRay& ray, const TPhysicsObjectId& self,
                                           const ICollisionFilter& filter,
                                           NPhysicsTypes::CPhysicsNearList& nearList) const {
  const CAABox box = get_ray_box(ray);
  const CVector3f inverted = NPhysicsUtils::build_inverted_ray(ray.GetDirection());
  const float length = ray.GetLength();
  const_entry_stack stack;
  stack.push_back(&mRoot);
  do {
    if (nearList.size() == nearList.capacity()) {
      return;
    }
    const SObjectEntry* entry = stack.back();
    stack.pop_back();
    if (entry->mId == kInvalidPhysicsObjectId) {
      if (entry->mLeft != nullptr && box.DoBoundsOverlap(entry->mLeft->mBox) &&
          NPhysicsUtils::invray_check_aabox_boolean(ray.GetStart(), inverted, length, entry->mLeft->mBox)) {
        stack.push_back(entry->mLeft);
      }
      if (entry->mRight != nullptr && box.DoBoundsOverlap(entry->mRight->mBox) &&
          NPhysicsUtils::invray_check_aabox_boolean(ray.GetStart(), inverted, length, entry->mRight->mBox)) {
        stack.push_back(entry->mRight);
      }
    } else if (entry->mId != self && entry->mBox.DoBoundsOverlap(box) &&
               NPhysicsUtils::invray_check_aabox_boolean(ray.GetStart(), inverted, length, entry->mBox) &&
               passes_filter(entry->mId, entry->mBox, entry->mMaterial, filter)) {
      add_near(entry->mId, nearList);
    }
  } while (!stack.empty());
}

void CPhysicsObjectBoundsTree::FindSweptOverlap(const CAABox& box, const CVector3f& motion,
                                                const TPhysicsObjectId& self,
                                                NPhysicsTypes::CPhysicsNearList& nearList) const {
  const_entry_stack stack;
  stack.push_back(&mRoot);
  const CCollisionFrustum6 frustum = CCollisionFrustum6::FromSweptAABox(box, motion);
  const CAABox swept = get_swept_box(box, motion);
  do {
    if (nearList.size() == nearList.capacity()) {
      return;
    }
    const SObjectEntry* entry = stack.back();
    stack.pop_back();
    if (entry->mId == kInvalidPhysicsObjectId) {
      if (entry->mLeft != nullptr && swept.DoBoundsOverlap(entry->mLeft->mBox) &&
          frustum.BoxTouches(entry->mLeft->mBox)) {
        stack.push_back(entry->mLeft);
      }
      if (entry->mRight != nullptr && swept.DoBoundsOverlap(entry->mRight->mBox) &&
          frustum.BoxTouches(entry->mRight->mBox)) {
        stack.push_back(entry->mRight);
      }
    } else if (entry->mBox.DoBoundsOverlap(swept) && entry->mId != self && frustum.BoxTouches(entry->mBox)) {
      add_near(entry->mId, nearList);
    }
  } while (!stack.empty());
}

void CPhysicsObjectBoundsTree::FindSweptOverlap(const CAABox& box, const CVector3f& motion,
                                                const TPhysicsObjectId& self, const ICollisionFilter& filter,
                                                NPhysicsTypes::CPhysicsNearList& nearList) const {
  const_entry_stack stack;
  stack.push_back(&mRoot);
  const CCollisionFrustum6 frustum = CCollisionFrustum6::FromSweptAABox(box, motion);
  const CAABox swept = get_swept_box(box, motion);
  do {
    if (nearList.size() == nearList.capacity()) {
      return;
    }
    const SObjectEntry* entry = stack.back();
    stack.pop_back();
    if (entry->mId == kInvalidPhysicsObjectId) {
      if (entry->mLeft != nullptr && swept.DoBoundsOverlap(entry->mLeft->mBox) &&
          frustum.BoxTouches(entry->mLeft->mBox)) {
        stack.push_back(entry->mLeft);
      }
      if (entry->mRight != nullptr && swept.DoBoundsOverlap(entry->mRight->mBox) &&
          frustum.BoxTouches(entry->mRight->mBox)) {
        stack.push_back(entry->mRight);
      }
    } else if (entry->mBox.DoBoundsOverlap(swept) && entry->mId != self && frustum.BoxTouches(entry->mBox) &&
               passes_filter(entry->mId, entry->mBox, entry->mMaterial, filter)) {
      add_near(entry->mId, nearList);
    }
  } while (!stack.empty());
}
