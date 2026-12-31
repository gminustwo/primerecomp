#include "MetroidPrime/Typedefs/DynamicPhysicsPrimitive/CDynamicCapsule.hpp"

#include "Collision/CCollidableCapsule.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"

CDynamicCapsule::CDynamicCapsule(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IDynamicPhysicsPrimitive(properties) {}

CDynamicCapsule::~CDynamicCapsule() {}

TYPEDEF_CLASS_SOURCE(DynamicCapsule, 0x3e5d2d22)
TYPEDEF_CLASS_BUILDS(DynamicCapsule, DynamicPhysicsPrimitive)
TYPEDEF_CLASS_BUILDS(DynamicCapsule, PhysicsPrimitive)

void CDynamicCapsule::Initialize(const CStateManager& mgr, const CGameObjectComponent& component) {}

rstl::rc_ptr< CCollidableObject > CDynamicCapsule::BuildCollidableObject(const CStateManager& mgr,
                                                                         const CGameObjectComponent& component) const {
  const CVector3f& scale = component.EntityGOC()->Placement().mScale;
  const float radius = GetData().mRadius * CMath::FastMax(scale.GetX(), scale.GetZ());
  const float half = scale.GetY() * (GetData().mHeight * 0.5f);
  const CTransform4f xf = CTransform4f::Scale(scale);
  const CVector3f top = xf * GetData().mOffset + CVector3f(-0.f, half, 0.f);
  const CVector3f bottom = xf * GetData().mOffset + CVector3f(-0.f, -half, 0.f);
  const CCapsule capsule(top, bottom, radius);
  return rstl::rc_ptr< CCollidableObject >(
      NEW CCollidableCapsule(component.GetUniqueId(), CCollisionMaterial::EmptyCollisionMaterial(), capsule,
                             CCollidableCapsule::ETransformType(GetData().mRotatesWithObject)));
}
