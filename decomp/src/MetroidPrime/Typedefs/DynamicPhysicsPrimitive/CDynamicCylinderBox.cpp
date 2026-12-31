#include "MetroidPrime/Typedefs/DynamicPhysicsPrimitive/CDynamicCylinderBox.hpp"

#include "Collision/CCollidableAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"

CDynamicCylinderBox::CDynamicCylinderBox(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IDynamicPhysicsPrimitive(properties) {}

CDynamicCylinderBox::~CDynamicCylinderBox() {}

TYPEDEF_CLASS_SOURCE(DynamicCylinderBox, 0xf125900a)
TYPEDEF_CLASS_BUILDS(DynamicCylinderBox, DynamicPhysicsPrimitive)
TYPEDEF_CLASS_BUILDS(DynamicCylinderBox, PhysicsPrimitive)

void CDynamicCylinderBox::Initialize(const CStateManager& mgr, const CGameObjectComponent& component) {}

rstl::rc_ptr< CCollidableObject >
CDynamicCylinderBox::BuildCollidableObject(const CStateManager& mgr, const CGameObjectComponent& component) const {
  const CVector3f& scale = component.EntityGOC()->Placement().mScale;
  const CVector3f base = CVector3f::ByElementMultiply(scale, GetData().mOffset);
  const float widest = CMath::FastMax(scale.GetX(), scale.GetZ()); // for the height as well
  const float radius = GetData().mRadius * widest;
  const CVector3f low(base.GetX() - radius, base.GetY() + 0.f, base.GetZ() - radius);
  const CVector3f high(radius + base.GetX(), GetData().mHeight * widest + base.GetY(), radius + base.GetZ());
  return rstl::rc_ptr< CCollidableObject >(
      NEW CCollidableAABox(component.GetUniqueId(), CCollisionMaterial::EmptyCollisionMaterial(), CAABox(low, high)));
}
