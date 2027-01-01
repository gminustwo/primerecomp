#include "MetroidPrime/Typedefs/ActorPhysicsPrimitive/CActorCollisionAABox.hpp"

#include "Collision/CCollidableAABox.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"

CActorCollisionAABox::CActorCollisionAABox(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IActorPhysicsPrimitive(properties) {}

CActorCollisionAABox::~CActorCollisionAABox() {}

TYPEDEF_CLASS_SOURCE(ActorCollisionAABox, 0xc4b002dd)
TYPEDEF_CLASS_BUILDS(ActorCollisionAABox, ActorPhysicsPrimitive)
TYPEDEF_CLASS_BUILDS(ActorCollisionAABox, PhysicsPrimitive)

void CActorCollisionAABox::Initialize(const CStateManager& mgr, const CGameObjectComponent& component) {}

rstl::rc_ptr< CCollidableObject >
CActorCollisionAABox::BuildCollidableObject(const CStateManager& mgr, const CGameObjectComponent& component) const {
  const CVector3f& scale = component.EntityGOC()->Placement().mScale;
  const CVector3f center = CVector3f::ByElementMultiply(scale, GetData().mOffset);
  const CVector3f half = CVector3f::ByElementMultiply(GetData().mSize * 0.5f, scale);
  return rstl::rc_ptr< CCollidableObject >(NEW CCollidableAABox(
      component.GetUniqueId(), CCollisionMaterial::EmptyCollisionMaterial(), CAABox(center - half, center + half)));
}

CCollisionMaterial CActorCollisionAABox::GetDefaultCollisionMaterial() const {
  return CCollisionMaterial::DefaultCollisionMaterial();
}

CCollisionMaterial CActorCollisionAABox::GetSurfaceMaterialUnion(const CCollisionMaterial& material) const {
  return material;
}

CCollisionMaterial CActorCollisionAABox::GetSurfaceMaterialIntersection(const CCollisionMaterial& material) const {
  return material;
}
