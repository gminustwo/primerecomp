#pragma once

#include "rstl/reserved_vector.hpp"
#include "types.h"

class CPhysicsSimulationObject;
class CPhysicsWorld;

// Objects near each other, moved together.
class CPhysicsSimulationIsland {
public:
  CPhysicsSimulationIsland();
  void Clear();
  void AddObject(CPhysicsSimulationObject* object);
  void RunSimulation(CPhysicsWorld& world);

private:
  rstl::reserved_vector< CPhysicsSimulationObject*, 2048 > mObjects;
};
