#include "Kyoto/Physics/CPhysicsWorld.hpp"

#include "Collision/CAABoxCollisionTree.hpp"
#include "Collision/CCollidableAABox.hpp"
#include "Collision/CCollidableAABoxTree.hpp"
#include "Collision/CCollidableOBBoxTree.hpp"
#include "Collision/CIncludeCollisionFilter.hpp"
#include "Collision/COBBoxCollisionTree.hpp"
#include "Collision/CPassAllCollisionFilter.hpp"
#include "Kyoto/Physics/CPhysicsEulerIntegrator.hpp"
#include "Kyoto/Physics/CPhysicsKinematicIntegrator.hpp"
#include "Kyoto/Physics/CPhysicsKinematicMoverCollider.hpp"
#include "Kyoto/Physics/CPhysicsNoMovementCollider.hpp"
#include "Kyoto/Physics/CPhysicsNoMovementIntegrator.hpp"
#include "Kyoto/Physics/CPhysicsPassAllFilter.hpp"
#include "Kyoto/Physics/CPhysicsSimulationIsland.hpp"
#include "Kyoto/Physics/CPhysicsSteppedMoverCollider.hpp"
#include "Kyoto/Physics/IPhysicsWorldVisitorConst.hpp"
#include "Kyoto/Physics/NPhysicsUtils.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/bitset.hpp"

inline CPhysicsSimulationObject* CPhysicsWorld::FindObject(const TPhysicsObjectId& id) const {
  if (id != kInvalidPhysicsObjectId) {
    CPhysicsSimulationObject* object = mObjects[id.Value()];
    if (object != nullptr && object->GetId() == id) {
      return object;
    }
  }
  return nullptr;
}

inline bool CPhysicsWorld::HasArea(const rstl::growable_reserved_vector< TAreaId, 10 >& areas,
                                   const TAreaId& area) {
  for (int i = 0; i < areas.size(); ++i) {
    if (areas[i] == area) {
      return true;
    }
  }
  return false;
}

CPhysicsWorld::CPhysicsWorld(NPhysicsTypes::EPlaybackState)
: mScaledTimeStep(1.f / 60.f)
, mTimeStep(1.f / 60.f)
, mObjects(kMaxObjects, nullptr)
, mMutex(CMutex::kR_Yes)
, mDefaultFilter(rstl::make_ncrc_ptr< CIncludeCollisionFilter >(CCollisionFilterList(0))) {}

CPhysicsWorld::~CPhysicsWorld() { RemoveAllObjects(); }

void CPhysicsWorld::RemoveAllObjects() {
  mSimulationBroadPhase.RemoveAllObjects();
  mBroadPhase.RemoveAllObjects();
  for (CPhysicsSimulationObject*& object : mObjects) {
    object = nullptr;
  }
  mObjectList.DeleteAll();
  mNewObjectList.DeleteAll();
  mObjectIds.Reset();
}

inline TPhysicsObjectId CPhysicsWorld::CreateStaticObject(CCollidableObject* built, const CCollisionMaterial& material,
                                                          const CTransform4f& xf, const TUniqueId& scriptObjectId,
                                                          const TAreaId& area) {
  const rstl::ncrc_ptr< CCollidableObject > object(built);
  const rstl::rc_ptr< ICollisionFilter > filter(NEW CPassAllCollisionFilter());
  const rstl::rc_ptr< IPhysicsCollisionResultFilter > resultFilter(NEW CPhysicsPassAllFilter());
  return CreatePhysicsObject(object, material, 1.f, CVector3f::skZeroVector, CVector3f::skZeroVector, xf,
                             scriptObjectId, area, filter, resultFilter, NPhysicsTypes::kOT_Static);
}

const CPhysicsObject* CPhysicsWorld::GetPhysicsObjectById(const TPhysicsObjectId& id) const {
  return FindObject(id);
}

CPhysicsObject* CPhysicsWorld::PhysicsObjectById(const TPhysicsObjectId& id) {
  return FindObject(id);
}

void CPhysicsWorld::DeletePhysicsObject(const TPhysicsObjectId& id) {
  if (CPhysicsObject* object = FindObject(id)) {
    object->State().SetDeleted();
  }
}

void CPhysicsWorld::VisitWorldConst(IPhysicsWorldVisitorConst& visitor) const {
  for (const CPhysicsSimulationObject* object = mObjectList.mHead; object != nullptr;
       object = object->GetLinks(CPhysicsSimulationObject::kL_Objects).mNext) {
    visitor.Visit(*object);
  }
}

TPhysicsObjectId CPhysicsWorld::CreateAABoxPhysicsObject(
    const CAABox& box, const CCollisionMaterial& material, float mass, const CTransform4f& xf,
    const TUniqueId& scriptObjectId, const TAreaId& area, const rstl::rc_ptr< ICollisionFilter >& filter,
    const rstl::rc_ptr< IPhysicsCollisionResultFilter >& resultFilter, NPhysicsTypes::EObjectType type) {
  const rstl::ncrc_ptr< CCollidableObject > object(NEW CCollidableAABox(scriptObjectId, material, box));
  return CreatePhysicsObject(object, material, mass, box.GetCenterPoint(),
                             NPhysicsUtils::aabox_moment_of_inertia(box, box.GetCenterPoint(), mass), xf,
                             scriptObjectId, area, filter, resultFilter, type);
}

TPhysicsObjectId CPhysicsWorld::CreatePhysicsObject(
    rstl::ncrc_ptr< CCollidableObject > collisionObject, const CCollisionMaterial& material, float mass,
    const CVector3f& centerOfGravity, const CVector3f& momentOfInertia, const CTransform4f& xf,
    const TUniqueId& scriptObjectId, const TAreaId& area, const rstl::rc_ptr< ICollisionFilter >& filter,
    const rstl::rc_ptr< IPhysicsCollisionResultFilter >& resultFilter, NPhysicsTypes::EObjectType type) {
  rstl::rc_ptr< IPhysicsMovementIntegrator > integrator;
  rstl::rc_ptr< IPhysicsMoverCollider > moverCollider;
  switch (type) {
  case NPhysicsTypes::kOT_Dynamic:
  case NPhysicsTypes::kOT_Unknown3:
    moverCollider = rstl::rc_ptr< IPhysicsMoverCollider >(
        NEW CPhysicsSteppedMoverCollider(CPhysicsSteppedMoverCollider::kGR_Unknown0, 30000.f));
    integrator = rstl::rc_ptr< IPhysicsMovementIntegrator >(NEW CPhysicsEulerIntegrator());
    break;
  case NPhysicsTypes::kOT_Kinematic:
    moverCollider = rstl::rc_ptr< IPhysicsMoverCollider >(NEW CPhysicsKinematicMoverCollider(0));
    integrator = rstl::rc_ptr< IPhysicsMovementIntegrator >(NEW CPhysicsKinematicIntegrator());
    break;
  case NPhysicsTypes::kOT_Static:
    moverCollider = rstl::rc_ptr< IPhysicsMoverCollider >(NEW CPhysicsNoMovementCollider());
    integrator = rstl::rc_ptr< IPhysicsMovementIntegrator >(NEW CPhysicsNoMovementIntegrator());
    break;
  }
  CPhysicsSimulationObject* object = NEW CPhysicsSimulationObject(
      collisionObject, material, type, integrator, moverCollider, filter, resultFilter, mass, centerOfGravity,
      momentOfInertia, xf, scriptObjectId, area, CPhysicsState::kOAS_Active);
  mMutex.Lock();
  const TPhysicsObjectId id = AllocateObjectId();
  collisionObject->SetPhysicsObjectId(id);
  object->__SetPhysicsObjectId(id);
  mObjects[id.Value()] = object;
  mNewObjectList.Add(object);
  mMutex.Unlock();
  return object->GetId();
}

TPhysicsObjectId CPhysicsWorld::CreateDynamicCollisionPhysicsObject(
    TLockedToken< COBBoxCollisionTree >& tree, const CCollisionMaterial& material, float mass, const CTransform4f& xf,
    const TUniqueId& scriptObjectId, const TAreaId& area, const rstl::rc_ptr< ICollisionFilter >& filter,
    const rstl::rc_ptr< IPhysicsCollisionResultFilter >& resultFilter, NPhysicsTypes::EObjectType type) {
  const CAABox box = tree->GetBounds();
  rstl::single_ptr< CCollidableOBBoxTree > built =
      CCollidableOBBoxTree::BuildCollidableOBBoxTree(scriptObjectId, tree);
  const rstl::ncrc_ptr< CCollidableObject > object(built.release());
  return CreatePhysicsObject(object, material, mass, box.GetCenterPoint(),
                             NPhysicsUtils::aabox_moment_of_inertia(box, box.GetCenterPoint(), mass), xf,
                             scriptObjectId, area, filter, resultFilter, type);
}

TPhysicsObjectId CPhysicsWorld::CreateDynamicCollisionPhysicsObject(
    const rstl::rc_ptr< COBBoxCollisionTree >& tree, const CCollisionMaterial& material, float mass,
    const CTransform4f& xf, const TUniqueId& scriptObjectId, const TAreaId& area,
    const rstl::rc_ptr< ICollisionFilter >& filter,
    const rstl::rc_ptr< IPhysicsCollisionResultFilter >& resultFilter, NPhysicsTypes::EObjectType type) {
  const CAABox box = tree->GetBounds();
  rstl::single_ptr< CCollidableOBBoxTree > built =
      CCollidableOBBoxTree::BuildCollidableOBBoxTree(scriptObjectId, tree);
  const rstl::ncrc_ptr< CCollidableObject > object(built.release());
  return CreatePhysicsObject(object, material, mass, box.GetCenterPoint(),
                             NPhysicsUtils::aabox_moment_of_inertia(box, box.GetCenterPoint(), mass), xf,
                             scriptObjectId, area, filter, resultFilter, type);
}

TPhysicsObjectId CPhysicsWorld::CreateStaticPhysicsObject(TLockedToken< CAABoxCollisionTree >& tree,
                                                          const CCollisionMaterial& material, const CTransform4f& xf,
                                                          const TUniqueId& scriptObjectId, const TAreaId& area) {
  rstl::single_ptr< CCollidableAABoxTree > built =
      CCollidableAABoxTree::BuildCollidableAABoxTree(scriptObjectId, tree);
  return CreateStaticObject(built.release(), material, xf, scriptObjectId, area);
}

TPhysicsObjectId CPhysicsWorld::CreateStaticPhysicsObject(const rstl::rc_ptr< CAABoxCollisionTree >& tree,
                                                          const CCollisionMaterial& material, const CTransform4f& xf,
                                                          const TUniqueId& scriptObjectId, const TAreaId& area) {
  rstl::single_ptr< CCollidableAABoxTree > built =
      CCollidableAABoxTree::BuildCollidableAABoxTree(scriptObjectId, tree);
  return CreateStaticObject(built.release(), material, xf, scriptObjectId, area);
}

TPhysicsObjectId CPhysicsWorld::CreateStaticPhysicsObject(TLockedToken< COBBoxCollisionTree >& tree,
                                                          const CCollisionMaterial& material, const CTransform4f& xf,
                                                          const TUniqueId& scriptObjectId, const TAreaId& area) {
  rstl::single_ptr< CCollidableOBBoxTree > built =
      CCollidableOBBoxTree::BuildCollidableOBBoxTree(scriptObjectId, tree);
  return CreateStaticObject(built.release(), material, xf, scriptObjectId, area);
}

TPhysicsObjectId CPhysicsWorld::CreateStaticPhysicsObject(rstl::rc_ptr< COBBoxCollisionTree >& tree,
                                                          const CCollisionMaterial& material, const CTransform4f& xf,
                                                          const TUniqueId& scriptObjectId, const TAreaId& area) {
  rstl::single_ptr< CCollidableOBBoxTree > built =
      CCollidableOBBoxTree::BuildCollidableOBBoxTree(scriptObjectId, tree);
  return CreateStaticObject(built.release(), material, xf, scriptObjectId, area);
}

TPhysicsObjectId CPhysicsWorld::AllocateObjectId() {
  ushort index = ushort(mObjectIds.mFirstFree);
  mObjectIds.mFirstFree = mObjectIds.mNextFree[index];
  mObjectIds.mNextFree[index] = -1;
  if (index == ushort(mObjectIds.mLastFree)) {
    mObjectIds.mLastFree = -1;
  }
  ++mObjectIds.mVersions[index];
  return TPhysicsObjectId(index, mObjectIds.mVersions[index]);
}

void CPhysicsWorld::MoveNewObjectsToObjectList() {
  mMutex.Lock();
  for (CPhysicsSimulationObject *object = mNewObjectList.mHead, *next; object != nullptr;
       object = next) {
    next = object->Links(CPhysicsSimulationObject::kL_NewObjects).mNext;
    TAreaId area = object->GetAreaId();
    if (area != kInvalidAreaUniqueId && !HasArea(mLoadedAreas, area) &&
        !HasArea(mUnloadedAreas, area)) {
      continue; // until its area is there
    }
    mObjectList.Add(object);
    mNewObjectList.Remove(object);
    if (object->GetType() != NPhysicsTypes::kOT_Static ||
        object->GetState().GetActivationState() != CPhysicsState::kOAS_Active) {
      continue;
    }
    CAABox box = object->GetState().GetCollisionObject()->GetTransformedAABox(
        object->GetState().GetTransform());
    mSimulationBroadPhase.UpdateObject(TPhysicsObjectId(object->GetId()), box,
                                       object->GetState().GetCollisionMaterial(),
                                       object->GetType());
    mBroadPhase.UpdateObject(TPhysicsObjectId(object->GetId()), box,
                             object->GetState().GetCollisionObject()->GetMaterial(),
                             object->GetType());
  }
  mUnloadedAreas.clear();
  mMutex.Unlock();
}

void CPhysicsWorld::ClearDeletedObjects() {
  mMutex.Lock();
  for (CPhysicsSimulationObject *object = mObjectList.mHead, *next; object != nullptr;
       object = next) {
    next = object->Links(CPhysicsSimulationObject::kL_Objects).mNext;
    if (object->GetSimulationState().GetActivationState() != CPhysicsState::kOAS_Deleted) {
      continue;
    }
    mObjectList.Remove(object);
    TPhysicsObjectId id = object->GetId();
    mSimulationBroadPhase.RemoveObject(id);
    mBroadPhase.RemoveObject(id);
    mObjects[id.Value()] = nullptr;
    DeallocateObjectId(id);
    delete object;
  }
  mMutex.Unlock();
}

void CPhysicsWorld::DeallocateObjectId(const TPhysicsObjectId& id) {
  TPhysicsObjectId freed = id;
  ushort index = freed.Value();
  if (mObjectIds.mVersions[index] != freed.Version() || mObjectIds.mNextFree[index] != -1 ||
      ushort(mObjectIds.mLastFree) == index) {
    return; // free already
  }
  if (mObjectIds.mFirstFree == -1) {
    mObjectIds.mFirstFree = short(index);
  }
  if (mObjectIds.mLastFree != -1) {
    mObjectIds.mNextFree[ushort(mObjectIds.mLastFree)] = short(index);
  }
  mObjectIds.mLastFree = short(index);
}

// One less than there are: the last free one is marked like one in use.
int CPhysicsWorld::GetNumberOfFreeObjectsRemaining() const {
  int count = 0;
  for (int i = 0; i < kMaxObjects; ++i) {
    if (mObjectIds.mNextFree[i] != -1) {
      ++count;
    }
  }
  return count;
}

void CPhysicsWorld::InitialUpdate() {
  for (CPhysicsSimulationObject* object = mNewObjectList.mHead; object != nullptr;
       object = object->Links(CPhysicsSimulationObject::kL_NewObjects).mNext) {
    if (object->GetState().GetActivationState() == CPhysicsState::kOAS_Active) {
      CAABox box = object->PredictMotionBoundsForSimulation(*this);
      mBroadPhase.UpdateObject(TPhysicsObjectId(object->GetId()), box,
                               object->GetState().GetCollisionMaterial(), object->GetType());
    }
  }
}

void CPhysicsWorld::ForceStaticObjectUpdate(const TPhysicsObjectId& id) {
  CPhysicsSimulationObject* object = FindObject(id);
  if (object == nullptr || object->GetType() != NPhysicsTypes::kOT_Static) {
    return;
  }
  mSimulationBroadPhase.RemoveObject(id);
  mBroadPhase.RemoveObject(id);
  object->PreSimulation();
  const CPhysicsState& state = object->GetSimulationState();
  CAABox box = state.GetCollisionObject()->GetTransformedAABox(state.GetTransform());
  mSimulationBroadPhase.UpdateObject(id, box, state.GetCollisionMaterial(), object->GetType());
  mBroadPhase.UpdateObject(id, box, state.GetCollisionMaterial(), object->GetType());
}

void CPhysicsWorld::SetAreaLoaded(const TAreaId& area) {
  if (HasArea(mLoadedAreas, area)) {
    return;
  }
  mLoadedAreas.reserve_by_double_for_push_back_if_overflowed();
  mLoadedAreas.push_back(area);
}

void CPhysicsWorld::SetAreaUnloaded(const TAreaId& area) {
  const area_vector::iterator loaded = rstl::find(mLoadedAreas.begin(), mLoadedAreas.end(), area);
  if (loaded != mLoadedAreas.end()) {
    mLoadedAreas.erase(loaded, loaded + 1);
  }
  if (HasArea(mUnloadedAreas, area)) {
    return;
  }
  mUnloadedAreas.reserve_by_double_for_push_back_if_overflowed();
  mUnloadedAreas.push_back(area);
}

void CPhysicsWorld::RunUpdate() {
  MoveNewObjectsToObjectList();
  for (CPhysicsSimulationObject* object = mObjectList.mHead; object != nullptr;
       object = object->Links(CPhysicsSimulationObject::kL_Objects).mNext) {
    const bool changed = object->GetState().HasActivationStateChanged();
    object->PreSimulation();
    object->SimulationState().SetActivationStateChanged(changed);
  }
  ClearDeletedObjects();

  for (CPhysicsSimulationObject* object = mObjectList.mHead; object != nullptr;
       object = object->Links(CPhysicsSimulationObject::kL_Objects).mNext) {
    CPhysicsState& state = object->SimulationState();
    if (!state.HasActivationStateChanged()) {
      continue;
    }
    state.SetActivationStateChanged(false);
    if (state.GetActivationState() == CPhysicsState::kOAS_Active) {
      if (object->GetType() == NPhysicsTypes::kOT_Static) {
        const CAABox box = state.GetCollisionObject()->GetTransformedAABox(state.GetTransform());
        mSimulationBroadPhase.UpdateObject(TPhysicsObjectId(object->GetId()), box, state.GetCollisionMaterial(),
                                           object->GetType());
        mBroadPhase.UpdateObject(TPhysicsObjectId(object->GetId()), box, state.GetCollisionMaterial(),
                                 object->GetType());
      }
    } else {
      mSimulationBroadPhase.RemoveObject(TPhysicsObjectId(object->GetId()));
      mBroadPhase.RemoveObject(TPhysicsObjectId(object->GetId()));
    }
  }

  // Where everything may be at the end of the step.
  for (CPhysicsSimulationObject* object = mObjectList.mHead; object != nullptr;
       object = object->Links(CPhysicsSimulationObject::kL_Objects).mNext) {
    if (object->GetSimulationState().GetActivationState() != CPhysicsState::kOAS_Active) {
      continue;
    }
    object->SetInIsland(false);
    if (object->GetType() != NPhysicsTypes::kOT_Static) {
      const CAABox box = object->PredictMotionBoundsForSimulation(*this);
      object->SetPredictedBounds(box);
      mSimulationBroadPhase.UpdateObject(TPhysicsObjectId(object->GetId()), box,
                                         object->GetSimulationState().GetCollisionMaterial(), object->GetType());
    }
  }
  for (CPhysicsSimulationObject* object = mObjectList.mHead; object != nullptr;
       object = object->Links(CPhysicsSimulationObject::kL_Objects).mNext) {
    if (object->GetType() != NPhysicsTypes::kOT_Static &&
        object->GetSimulationState().GetActivationState() == CPhysicsState::kOAS_Active) {
      const CAABox box = object->GetPredictedBounds();
      object->NearList().clear();
      mSimulationBroadPhase.FindOverlap(box, TPhysicsObjectId(object->GetId()), object->NearList());
    }
  }

  // Each island is an object, those near it, those near them and so on.
  CPhysicsSimulationIsland island;
  rstl::bitset< kMaxObjects > seen;
  for (CPhysicsSimulationObject* first = mObjectList.mHead; first != nullptr;
       first = first->Links(CPhysicsSimulationObject::kL_Objects).mNext) {
    if (first->GetSimulationState().GetActivationState() != CPhysicsState::kOAS_Active ||
        first->GetType() == NPhysicsTypes::kOT_Static || first->IsInIsland()) {
      continue;
    }
    rstl::reserved_vector< CPhysicsSimulationObject*, 256 > stack;
    stack.push_back(first);
    island.Clear();
    do {
      CPhysicsSimulationObject* object = stack.back();
      stack.pop_back();
      if (object->GetType() == NPhysicsTypes::kOT_Static || object->IsInIsland()) {
        continue;
      }
      object->SetInIsland(true);
      island.AddObject(object);
      for (const TPhysicsObjectId& id : object->NearList()) {
        CPhysicsSimulationObject* near = FindObject(id);
        if (near != nullptr && !near->IsInIsland() && !seen.test(id.Value()) && stack.size() < stack.capacity()) {
          stack.push_back(near);
          seen.set(id.Value());
        }
      }
    } while (!stack.empty());
    island.RunSimulation(*this);
  }

  for (CPhysicsSimulationObject* object = mObjectList.mHead; object != nullptr;
       object = object->Links(CPhysicsSimulationObject::kL_Objects).mNext) {
    if (object->GetType() == NPhysicsTypes::kOT_Static) {
      continue;
    }
    object->PostSimulation();
    const CPhysicsState& state = object->GetState();
    if (state.GetActivationState() == CPhysicsState::kOAS_Active) {
      const CAABox box = state.GetCollisionObject()->GetTransformedAABox(state.GetTransform());
      mBroadPhase.UpdateObject(TPhysicsObjectId(object->GetId()), box, state.GetCollisionObject()->GetMaterial(),
                               object->GetType());
    }
  }
}

void CPhysicsWorld::RunUpdateForShutdown() {
  MoveNewObjectsToObjectList();
  for (CPhysicsSimulationObject* object = mObjectList.mHead; object != nullptr;
       object = object->Links(CPhysicsSimulationObject::kL_Objects).mNext) {
    bool changed = object->GetState().HasActivationStateChanged();
    object->PreSimulation();
    object->SimulationState().SetActivationStateChanged(changed);
  }
  ClearDeletedObjects();
}
