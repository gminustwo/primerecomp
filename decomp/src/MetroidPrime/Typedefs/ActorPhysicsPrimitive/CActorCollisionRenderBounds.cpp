#include "MetroidPrime/Typedefs/ActorPhysicsPrimitive/CActorCollisionRenderBounds.hpp"

#include "Collision/CCollidableAABox.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CRenderGOC.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethod.hpp"

CActorCollisionRenderBounds::CActorCollisionRenderBounds(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IActorPhysicsPrimitive(properties) {}

CActorCollisionRenderBounds::~CActorCollisionRenderBounds() {}

TYPEDEF_CLASS_SOURCE(ActorCollisionRenderBounds, 0xe24e4b70)
TYPEDEF_CLASS_BUILDS(ActorCollisionRenderBounds, ActorPhysicsPrimitive)
TYPEDEF_CLASS_BUILDS(ActorCollisionRenderBounds, PhysicsPrimitive)

void CActorCollisionRenderBounds::Initialize(const CStateManager& mgr, const CGameObjectComponent& component) {}

rstl::rc_ptr< CCollidableObject >
CActorCollisionRenderBounds::BuildCollidableObject(const CStateManager& mgr,
                                                   const CGameObjectComponent& component) const {
  const CRenderGOC* render = CRenderGOC::CastToConstPtr(
      mgr.GetObjectManager().GetComponentById(component.EntityGOC()->GetFirstComponentByInterfaceType(
          mgr.GetObjectManager(), EComponentInterfaceType(0xdf31ec16))));
  if (!render || !render->GetRenderMethod()) {
    return rstl::rc_ptr< CCollidableObject >();
  }
  const CAABox bounds = render->GetRenderMethod()->GetBindPoseRenderModelBounds();
  return rstl::rc_ptr< CCollidableObject >(
      NEW CCollidableAABox(component.GetUniqueId(), CCollisionMaterial::EmptyCollisionMaterial(), bounds));
}

CCollisionMaterial CActorCollisionRenderBounds::GetDefaultCollisionMaterial() const {
  return CCollisionMaterial::DefaultCollisionMaterial();
}

CCollisionMaterial CActorCollisionRenderBounds::GetSurfaceMaterialUnion(const CCollisionMaterial& material) const {
  return material;
}

CCollisionMaterial
CActorCollisionRenderBounds::GetSurfaceMaterialIntersection(const CCollisionMaterial& material) const {
  return material;
}
