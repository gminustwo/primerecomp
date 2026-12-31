#include "MetroidPrime/Typedefs/DynamicPhysicsPrimitive/CDynamicSphere.hpp"

#include "Collision/CCollidableSphere.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"

CDynamicSphere::CDynamicSphere(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IDynamicPhysicsPrimitive(properties) {}

CDynamicSphere::~CDynamicSphere() {}

TYPEDEF_CLASS_SOURCE(DynamicSphere, 0x29be1666)
TYPEDEF_CLASS_BUILDS(DynamicSphere, DynamicPhysicsPrimitive)
TYPEDEF_CLASS_BUILDS(DynamicSphere, PhysicsPrimitive)

void CDynamicSphere::Initialize(const CStateManager& mgr, const CGameObjectComponent& component) {}

rstl::rc_ptr< CCollidableObject > CDynamicSphere::BuildCollidableObject(const CStateManager& mgr,
                                                                        const CGameObjectComponent& component) const {
  const CVector3f& scale = component.EntityGOC()->Placement().mScale;
  const float most = CMath::FastMax(scale.GetX(), CMath::FastMax(scale.GetY(), scale.GetZ()));
  const CSphere sphere(CVector3f::ByElementMultiply(scale, GetData().mOffset), GetData().mRadius * most);
  return rstl::rc_ptr< CCollidableObject >(NEW CCollidableSphere(
      component.GetUniqueId(), CCollisionMaterial::EmptyCollisionMaterial(), sphere, CCollidableSphere::kTB_Unknown0));
}
