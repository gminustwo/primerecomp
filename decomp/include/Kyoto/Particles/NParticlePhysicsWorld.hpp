#pragma once

#include "types.h"

class CSphere;
class CVector3f;

// What the engine's particles can collide with; the game has it.
class IParticlePhysicsWorld {
public:
  // How a sphere that moves by a vector touches something first: the surface's direction there,
  // where the sphere is then and which part of the way is left.
  virtual bool GetSweptCollision(const CSphere& sphere, const CVector3f& motion, CVector3f& normal,
                                 CVector3f& position, float& left) const = 0;
};

namespace NParticlePhysicsWorld {
void RegisterParticlePhysicsWorld(const IParticlePhysicsWorld& world, uint index);
void UnregisterParticlePhysicsWorld(uint index);
const IParticlePhysicsWorld* GetParticlePhysicsWorld(uint index);
} // namespace NParticlePhysicsWorld
