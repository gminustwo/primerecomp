#pragma once

#include "Kyoto/Particles/NParticlePhysicsWorld.hpp"
#include "types.h"

class CPhysicsWorld;

// Lets particles collide with one of the physics worlds.
class CParticlePhysicsWorld final : public IParticlePhysicsWorld {
public:
  bool GetSweptCollision(const CSphere& sphere, const CVector3f& move, CVector3f& normal, CVector3f& position,
                         float& remaining) const override;

  static inline CParticlePhysicsWorld& Instance(uint index) {
    static CParticlePhysicsWorld skParticlePhysicsWorlds[7];
    skParticlePhysicsWorlds[index].mIndex = index;
    return skParticlePhysicsWorlds[index];
  }
  static inline void SetPhysicsWorld(uint index, const CPhysicsWorld* world) { spPhysicsWorlds[index] = world; } // guess

private:
  uint mIndex;

  static const CPhysicsWorld* spPhysicsWorlds[7];
};
CHECK_SIZEOF(CParticlePhysicsWorld, 0x10);
