#pragma once

#include "Collision/CCollisionMaterial.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Physics/CPhysicsNearList.hpp"
#include "Kyoto/Physics/NPhysicsTypes.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CFixedLengthRay;
class ICollisionFilter;

// The boxes of objects that don't move, in a tree: the entries with an object are its leaves, the others hold the box
// around their children. The names of the fields are guesses.
class CPhysicsObjectBoundsTree {
public:
  CPhysicsObjectBoundsTree();
  ~CPhysicsObjectBoundsTree();

  void AddObject(const TPhysicsObjectId& id, const CAABox& box, const CCollisionMaterial& material);
  void RemoveObject(const TPhysicsObjectId& id);
  void RemoveAllObjects();
  // These add to the list what may touch the box, meet the ray or be in the moving box's way, except self and what
  // the filter doesn't pass.
  void FindOverlap(const CAABox& box, const TPhysicsObjectId& self, NPhysicsTypes::CPhysicsNearList& nearList) const;
  void FindOverlap(const CAABox& box, const TPhysicsObjectId& self, const ICollisionFilter& filter,
                   NPhysicsTypes::CPhysicsNearList& nearList) const;
  void FindOverlap(const CFixedLengthRay& ray, const TPhysicsObjectId& self,
                   NPhysicsTypes::CPhysicsNearList& nearList) const;
  void FindOverlap(const CFixedLengthRay& ray, const TPhysicsObjectId& self, const ICollisionFilter& filter,
                   NPhysicsTypes::CPhysicsNearList& nearList) const;
  void FindSweptOverlap(const CAABox& box, const CVector3f& motion, const TPhysicsObjectId& self,
                        NPhysicsTypes::CPhysicsNearList& nearList) const;
  void FindSweptOverlap(const CAABox& box, const CVector3f& motion, const TPhysicsObjectId& self,
                        const ICollisionFilter& filter, NPhysicsTypes::CPhysicsNearList& nearList) const;

private:
  struct SObjectEntry {
    inline SObjectEntry(const TPhysicsObjectId& id, const CAABox& box, const CCollisionMaterial& material)
    : mId(id), mBox(box), mLeft(nullptr), mRight(nullptr), mMaterial(material), mParent(nullptr) {}

    TPhysicsObjectId mId; // kInvalidPhysicsObjectId for one with children
    CAABox mBox;
    SObjectEntry* mLeft;
    SObjectEntry* mRight;
    CCollisionMaterial mMaterial;
    SObjectEntry* mParent;
  };
  CHECK_SIZEOF(SObjectEntry, 0x50);
  struct SIdLess { // name is a guess
    inline bool operator()(const TPhysicsObjectId& a, const TPhysicsObjectId& b) const {
      return a.GetRaw() < b.GetRaw();
    }
  };
  typedef rstl::reserved_vector< SObjectEntry*, 100 > entry_stack;
  typedef rstl::reserved_vector< const SObjectEntry*, 100 > const_entry_stack;
  typedef rstl::vector< TPhysicsObjectId > id_vector;

  void UpdateBounds(SObjectEntry* entry);

  SObjectEntry mRoot;
  int mNumObjects;
  int mNumBranches;
  id_vector mIds; // sorted
};
CHECK_SIZEOF(CPhysicsObjectBoundsTree, 0x68);

// Finds what may touch what by boxes alone: a sorted list for what moves, a tree for the rest.
class CPhysicsBroadPhase {
public:
  CPhysicsBroadPhase();

  void UpdateObject(const TPhysicsObjectId& id, const CAABox& box,
                    const CCollisionMaterial& material, NPhysicsTypes::EObjectType type);
  void RemoveObject(const TPhysicsObjectId& id);
  void RemoveAllObjects();
  // These make a new list.
  void FindOverlap(const CAABox& box, const TPhysicsObjectId& self,
                   NPhysicsTypes::CPhysicsNearList& nearList) const;
  void FindOverlap(const CAABox& box, const TPhysicsObjectId& self, const ICollisionFilter& filter,
                   NPhysicsTypes::CPhysicsNearList& nearList) const;
  void FindOverlap(const CFixedLengthRay& ray, const TPhysicsObjectId& self,
                   NPhysicsTypes::CPhysicsNearList& nearList) const;
  void FindOverlap(const CFixedLengthRay& ray, const TPhysicsObjectId& self, const ICollisionFilter& filter,
                   NPhysicsTypes::CPhysicsNearList& nearList) const;
  void FindSweptOverlap(const CAABox& box, const CVector3f& motion, const TPhysicsObjectId& self,
                        NPhysicsTypes::CPhysicsNearList& nearList) const;
  void FindSweptOverlap(const CAABox& box, const CVector3f& motion, const TPhysicsObjectId& self,
                        const ICollisionFilter& filter, NPhysicsTypes::CPhysicsNearList& nearList) const;

private:
  struct SEntry { // name is a guess
    inline SEntry(const TPhysicsObjectId& id, const CAABox& box, const CCollisionMaterial& material)
    : mId(id), mBox(box), mMaterial(material) {}

    TPhysicsObjectId mId;
    CAABox mBox;
    CCollisionMaterial mMaterial;
  };
  struct SEntryLess { // name is a guess
    inline bool operator()(const SEntry& entry, const TPhysicsObjectId& id) const {
      return entry.mId.Value() < id.Value();
    }
    inline bool operator()(const TPhysicsObjectId& id, const SEntry& entry) const {
      return id.Value() < entry.mId.Value();
    }
  };
  typedef rstl::reserved_vector< SEntry, 2048 > entries;

  entries mObjects; // by index, the low half of the id
  CPhysicsObjectBoundsTree mTree;
};
CHECK_SIZEOF(CPhysicsBroadPhase, 0x18070);
