#pragma once

#include "Kyoto/Physics/CPhysicsBroadPhase.hpp"
#include "Kyoto/Physics/CPhysicsSimulationObject.hpp"
#include "Kyoto/Physics/NPhysicsTypes.hpp"
#include "Kyoto/Threads/CMutex.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/rc_ptr.hpp"
#include "types.h"

class CAABoxCollisionTree;
class COBBoxCollisionTree;
class IPhysicsWorldVisitorConst;
template < typename T >
class TLockedToken;

// Everything the physics simulate. New in Remastered.
class CPhysicsWorld {
public:
  enum { kMaxObjects = 2048 };

  CPhysicsWorld(NPhysicsTypes::EPlaybackState state);
  ~CPhysicsWorld();

  void RemoveAllObjects();
  const CPhysicsObject* GetPhysicsObjectById(const TPhysicsObjectId& id) const;
  CPhysicsObject* PhysicsObjectById(const TPhysicsObjectId& id);
  void DeletePhysicsObject(const TPhysicsObjectId& id);
  void VisitWorldConst(IPhysicsWorldVisitorConst& visitor) const;
  TPhysicsObjectId CreateAABoxPhysicsObject(const CAABox& box, const CCollisionMaterial& material, float mass,
                                            const CTransform4f& xf, const TUniqueId& scriptObjectId,
                                            const TAreaId& area, const rstl::rc_ptr< ICollisionFilter >& filter,
                                            const rstl::rc_ptr< IPhysicsCollisionResultFilter >& resultFilter,
                                            NPhysicsTypes::EObjectType type);
  TPhysicsObjectId
  CreatePhysicsObject(rstl::ncrc_ptr< CCollidableObject > collisionObject,
                      const CCollisionMaterial& material, float mass,
                      const CVector3f& centerOfGravity, const CVector3f& momentOfInertia,
                      const CTransform4f& xf, const TUniqueId& scriptObjectId, const TAreaId& area,
                      const rstl::rc_ptr< ICollisionFilter >& filter,
                      const rstl::rc_ptr< IPhysicsCollisionResultFilter >& resultFilter,
                      NPhysicsTypes::EObjectType type);
  TPhysicsObjectId CreateDynamicCollisionPhysicsObject(
      TLockedToken< COBBoxCollisionTree >& tree, const CCollisionMaterial& material, float mass,
      const CTransform4f& xf, const TUniqueId& scriptObjectId, const TAreaId& area,
      const rstl::rc_ptr< ICollisionFilter >& filter,
      const rstl::rc_ptr< IPhysicsCollisionResultFilter >& resultFilter, NPhysicsTypes::EObjectType type);
  TPhysicsObjectId CreateDynamicCollisionPhysicsObject(
      const rstl::rc_ptr< COBBoxCollisionTree >& tree, const CCollisionMaterial& material, float mass,
      const CTransform4f& xf, const TUniqueId& scriptObjectId, const TAreaId& area,
      const rstl::rc_ptr< ICollisionFilter >& filter,
      const rstl::rc_ptr< IPhysicsCollisionResultFilter >& resultFilter, NPhysicsTypes::EObjectType type);
  TPhysicsObjectId CreateStaticPhysicsObject(TLockedToken< CAABoxCollisionTree >& tree,
                                             const CCollisionMaterial& material, const CTransform4f& xf,
                                             const TUniqueId& scriptObjectId, const TAreaId& area);
  TPhysicsObjectId CreateStaticPhysicsObject(TLockedToken< COBBoxCollisionTree >& tree,
                                             const CCollisionMaterial& material, const CTransform4f& xf,
                                             const TUniqueId& scriptObjectId, const TAreaId& area);
  TPhysicsObjectId CreateStaticPhysicsObject(rstl::rc_ptr< COBBoxCollisionTree >& tree,
                                             const CCollisionMaterial& material, const CTransform4f& xf,
                                             const TUniqueId& scriptObjectId, const TAreaId& area);
  TPhysicsObjectId CreateStaticPhysicsObject(const rstl::rc_ptr< CAABoxCollisionTree >& tree,
                                             const CCollisionMaterial& material, const CTransform4f& xf,
                                             const TUniqueId& scriptObjectId, const TAreaId& area);
  TPhysicsObjectId AllocateObjectId();
  void MoveNewObjectsToObjectList();
  void ClearDeletedObjects();
  void DeallocateObjectId(const TPhysicsObjectId& id);
  int GetNumberOfFreeObjectsRemaining() const;
  void InitialUpdate();
  void ForceStaticObjectUpdate(const TPhysicsObjectId& id);
  void SetAreaLoaded(const TAreaId& area);
  void SetAreaUnloaded(const TAreaId& area);
  void RunUpdate();
  void RunUpdateForShutdown();

  inline const rstl::rc_ptr< ICollisionFilter >& GetDefaultFilter() const { return mDefaultFilter; }
  inline const CPhysicsBroadPhase& GetBroadPhase() const { return mBroadPhase; }
  inline const CPhysicsBroadPhase& GetSimulationBroadPhase() const { return mSimulationBroadPhase; }
  inline float GetScaledTimeStep() const { return mScaledTimeStep; }
  inline float GetTimeStep(const CPhysicsState& state) const {
    return state.IsAffectedByTimeDilation() ? mScaledTimeStep : mTimeStep;
  }
  inline void SetTimeSteps(float scaled, float real) {
    mScaledTimeStep = scaled;
    mTimeStep = real;
  }

private:
  // A list through the objects themselves. This and SObjectIds are named by guess.
  template < CPhysicsSimulationObject::EList List >
  struct TObjectList {
    inline TObjectList() : mHead(nullptr), mTail(nullptr), mCount(0) {}
    inline ~TObjectList() {
      for (CPhysicsSimulationObject *object = mHead, *next; object != nullptr; object = next) {
        next = object->Links(List).mNext;
        Remove(object);
      }
    }
    // Takes them out of the list first, then deletes them.
    inline void DeleteAll() {
      for (CPhysicsSimulationObject *object = mHead, *next; object != nullptr; object = next) {
        next = object->Links(List).mNext;
        Remove(object);
        delete object;
      }
    }
    inline void Add(CPhysicsSimulationObject* object) {
      CPhysicsSimulationObject::SListLinks& links = object->Links(List);
      links.mPrev = mTail;
      if (mTail != nullptr) {
        mTail->Links(List).mNext = object;
      }
      links.mNext = nullptr;
      ++mCount;
      if (mHead == nullptr) {
        mHead = object;
      }
      if (mTail == links.mPrev) {
        mTail = object;
      }
    }
    inline void Remove(CPhysicsSimulationObject* object) {
      CPhysicsSimulationObject::SListLinks& links = object->Links(List);
      if (mHead == object) {
        mHead = links.mNext;
      }
      if (mTail == object) {
        mTail = links.mPrev;
      }
      --mCount;
      if (links.mPrev != nullptr) {
        links.mPrev->Links(List).mNext = links.mNext;
      }
      if (links.mNext != nullptr) {
        links.mNext->Links(List).mPrev = links.mPrev;
      }
      links.mPrev = nullptr;
      links.mNext = nullptr;
    }

    CPhysicsSimulationObject* mHead;
    CPhysicsSimulationObject* mTail;
    ulong mCount;
  };

  // The free ids are a list, first in, first out, so that an index is used again late.
  struct SObjectIds {
    inline SObjectIds() : mVersions(), mNextFree(), mFirstFree(0), mLastFree(kMaxObjects - 1) { Reset(); }
    // Not the ends of the list: the game's own.
    inline void Reset() {
      for (int i = 0; i < kMaxObjects; ++i) {
        mVersions[i] = 0;
      }
      for (int i = 0; i < kMaxObjects - 1; ++i) {
        mNextFree[i] = short(i + 1);
      }
      mNextFree[kMaxObjects - 1] = -1;
    }

    ushort mVersions[kMaxObjects];
    short mNextFree[kMaxObjects]; // -1 for ids in use and for the last free one
    short mFirstFree;
    short mLastFree;
  };

  typedef rstl::growable_reserved_vector< TAreaId, 10 > area_vector;

  CPhysicsSimulationObject* FindObject(const TPhysicsObjectId& id) const;
  static bool HasArea(const area_vector& areas, const TAreaId& area);
  // The name is a guess.
  TPhysicsObjectId CreateStaticObject(CCollidableObject* built, const CCollisionMaterial& material,
                                      const CTransform4f& xf, const TUniqueId& scriptObjectId, const TAreaId& area);

  float mScaledTimeStep; // at first both 1/60
  float mTimeStep;
  rstl::reserved_vector< CPhysicsSimulationObject*, kMaxObjects > mObjects; // by index
  TObjectList< CPhysicsSimulationObject::kL_Objects > mObjectList;
  TObjectList< CPhysicsSimulationObject::kL_NewObjects > mNewObjectList;
  rstl::growable_reserved_vector< TAreaId, 10 > mLoadedAreas;
  rstl::growable_reserved_vector< TAreaId, 10 > mUnloadedAreas; // since the last update
  CMutex mMutex;
  CPhysicsBroadPhase mSimulationBroadPhase; // as the simulation predicts them
  CPhysicsBroadPhase mBroadPhase;           // and as they are for everyone else
  SObjectIds mObjectIds;
  rstl::rc_ptr< ICollisionFilter > mDefaultFilter;

  friend struct SPhysicsWorldLayout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SPhysicsWorldLayout {
  CHECK_OFFSETOF(CPhysicsWorld, mObjectList, 0x4010);
  CHECK_OFFSETOF(CPhysicsWorld, mLoadedAreas, 0x4040);
  CHECK_OFFSETOF(CPhysicsWorld, mMutex, 0x40e0);
  CHECK_OFFSETOF(CPhysicsWorld, mBroadPhase, 0x1c170);
  CHECK_OFFSETOF(CPhysicsWorld, mObjectIds, 0x341e0);
  CHECK_OFFSETOF(CPhysicsWorld, mDefaultFilter, 0x361e8);
};
#pragma clang diagnostic pop
CHECK_SIZEOF(CPhysicsWorld, 0x361f8);
