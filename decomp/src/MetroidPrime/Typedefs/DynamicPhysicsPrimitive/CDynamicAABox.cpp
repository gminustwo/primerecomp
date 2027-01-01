#include "MetroidPrime/Typedefs/DynamicPhysicsPrimitive/CDynamicAABox.hpp"

#include "Collision/CCollidableAABox.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"

CDynamicAABox::CDynamicAABox(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IDynamicPhysicsPrimitive(properties) {}

CDynamicAABox::~CDynamicAABox() {}

TYPEDEF_CLASS_SOURCE(DynamicAABox, 0xc9991902)
TYPEDEF_CLASS_BUILDS(DynamicAABox, DynamicPhysicsPrimitive)
TYPEDEF_CLASS_BUILDS(DynamicAABox, PhysicsPrimitive)

void CDynamicAABox::Initialize(const CStateManager& mgr, const CGameObjectComponent& component) {}

rstl::rc_ptr< CCollidableObject > CDynamicAABox::BuildCollidableObject(const CStateManager& mgr,
                                                                       const CGameObjectComponent& component) const {
  const CVector3f& scale = component.EntityGOC()->Placement().mScale;
  const CVector3f center = CVector3f::ByElementMultiply(scale, GetData().mOffset);
  const CVector3f half = CVector3f(GetData().mWidth * 0.5f * scale.GetX(), GetData().mHeight * 0.5f * scale.GetY(),
                                   GetData().mDepth * 0.5f * scale.GetZ());
  return rstl::rc_ptr< CCollidableObject >(NEW CCollidableAABox(
      component.GetUniqueId(), CCollisionMaterial::EmptyCollisionMaterial(), CAABox(center - half, center + half)));
}
