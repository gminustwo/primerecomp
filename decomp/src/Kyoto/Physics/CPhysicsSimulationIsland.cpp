#include "Kyoto/Physics/CPhysicsSimulationIsland.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Physics/CPhysicsSimulationObject.hpp"

static const float skMaxDistance = 1000.f;

CPhysicsSimulationIsland::CPhysicsSimulationIsland() {}

void CPhysicsSimulationIsland::Clear() { mObjects.clear(); }

void CPhysicsSimulationIsland::AddObject(CPhysicsSimulationObject* object) { mObjects.push_back(object); }

// Far from the world's middle a float isn't exact enough: a small island there gets an origin of its own.
void CPhysicsSimulationIsland::RunSimulation(CPhysicsWorld& world) {
  CAABox box = CAABox::skInvertedBox;
  for (CPhysicsSimulationObject* object : mObjects) {
    if (object->GetType() != NPhysicsTypes::kOT_Static) {
      object->SimulationState().SetOrigin(CVector3f::skZeroVector);
      box.AccumulateBounds(object->GetSimulationState().GetTranslation());
    }
  }

  const CVector3f center = box.GetCenterPoint();
  const CVector3f extent = box.GetMaxPoint() - box.GetMinPoint();
  const bool farAway = __builtin_fabsf(center.GetX()) > skMaxDistance ||
                       __builtin_fabsf(center.GetY()) > skMaxDistance ||
                       __builtin_fabsf(center.GetZ()) > skMaxDistance;
  bool hasOrigin = false;
  if (farAway &&
      !(extent.GetX() > skMaxDistance || extent.GetY() > skMaxDistance || extent.GetZ() > skMaxDistance)) {
    for (CPhysicsSimulationObject* object : mObjects) {
      if (object->GetType() != NPhysicsTypes::kOT_Static) {
        object->SimulationState().SetOrigin(center);
      }
    }
    hasOrigin = true;
  }

  for (CPhysicsSimulationObject* object : mObjects) {
    if (object->GetType() == NPhysicsTypes::kOT_Kinematic) {
      object->RunSimulationStep(world);
    }
  }
  for (CPhysicsSimulationObject* object : mObjects) {
    if (object->GetType() == NPhysicsTypes::kOT_Dynamic || object->GetType() == NPhysicsTypes::kOT_Unknown3) {
      object->RunSimulationStep(world);
    }
  }

  if (hasOrigin) {
    for (CPhysicsSimulationObject* object : mObjects) {
      object->SimulationState().ClearOrigin();
    }
  }
}
