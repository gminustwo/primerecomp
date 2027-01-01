#include "MetroidPrime/Typedefs/ProjectileMotion/IProjectileMotion.hpp"

IProjectileMotion::IProjectileMotion(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

IProjectileMotion::~IProjectileMotion() {}

TYPEDEF_INTERFACE_SOURCE(ProjectileMotion)

bool IProjectileMotion::FiltersCollisions() const { return false; }

bool IProjectileMotion::CollisionResultCallback(const CStateManager& mgr, const IProjectileGOC& projectile,
                                                const CCollisionInfoList& list, const CCollisionInfo& info) {
  return true;
}
