#include "MetroidPrime/Typedefs/ActorPhysicsPrimitive/CActorCollisionCapsule.hpp"

#include "Collision/CCollidableCapsule.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"

CActorCollisionCapsule::CActorCollisionCapsule(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IActorPhysicsPrimitive(properties) {}

CActorCollisionCapsule::~CActorCollisionCapsule() {}

TYPEDEF_CLASS_SOURCE(ActorCollisionCapsule, 0x6e42f199)
TYPEDEF_CLASS_BUILDS(ActorCollisionCapsule, ActorPhysicsPrimitive)
TYPEDEF_CLASS_BUILDS(ActorCollisionCapsule, PhysicsPrimitive)

void CActorCollisionCapsule::Initialize(const CStateManager& mgr, const CGameObjectComponent& component) {}

rstl::rc_ptr< CCollidableObject >
CActorCollisionCapsule::BuildCollidableObject(const CStateManager& mgr, const CGameObjectComponent& component) const {
  const CVector3f& scale = component.EntityGOC()->Placement().mScale;
  const float radius = GetData().mRadius * CMath::FastMax(scale.GetX(), scale.GetZ());
  const float half = scale.GetY() * (GetData().mHeight * 0.5f);
  const CTransform4f xf = CTransform4f::Scale(scale);
  const CVector3f top = xf * GetData().mOffset + CVector3f(-0.f, half, 0.f);
  const CVector3f bottom = xf * GetData().mOffset + CVector3f(-0.f, -half, 0.f);
  const CCapsule capsule(top, bottom, radius);
  return rstl::rc_ptr< CCollidableObject >(NEW CCollidableCapsule(component.GetUniqueId(),
                                                                  CCollisionMaterial::EmptyCollisionMaterial(), capsule,
                                                                  CCollidableCapsule::kTT_Unknown0));
}

CCollisionMaterial CActorCollisionCapsule::GetDefaultCollisionMaterial() const {
  return CCollisionMaterial::DefaultCollisionMaterial();
}

CCollisionMaterial CActorCollisionCapsule::GetSurfaceMaterialUnion(const CCollisionMaterial& material) const {
  return material;
}

CCollisionMaterial CActorCollisionCapsule::GetSurfaceMaterialIntersection(const CCollisionMaterial& material) const {
  return material;
}
