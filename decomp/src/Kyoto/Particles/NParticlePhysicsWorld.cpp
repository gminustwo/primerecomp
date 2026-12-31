#include "Kyoto/Particles/NParticlePhysicsWorld.hpp"

static const IParticlePhysicsWorld* sWorlds[7]; // the count is a guess

void NParticlePhysicsWorld::RegisterParticlePhysicsWorld(const IParticlePhysicsWorld& world,
                                                         uint index) {
  sWorlds[index] = &world;
}

void NParticlePhysicsWorld::UnregisterParticlePhysicsWorld(uint index) {
  sWorlds[index] = nullptr;
}

const IParticlePhysicsWorld* NParticlePhysicsWorld::GetParticlePhysicsWorld(uint index) {
  return sWorlds[index];
}
