#include "MetroidPrime/Typedefs/ActorPhysicsPrimitive/CActorCollisionDCLN.hpp"

#include "Collision/CCollidableOBBoxTree.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/TOptionalToken.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"

CActorCollisionDCLN::CActorCollisionDCLN(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IActorPhysicsPrimitive(properties) {}

CActorCollisionDCLN::~CActorCollisionDCLN() {}

TYPEDEF_CLASS_SOURCE(ActorCollisionDCLN, 0xf81daa61)
TYPEDEF_CLASS_BUILDS(ActorCollisionDCLN, ActorPhysicsPrimitive)
TYPEDEF_CLASS_BUILDS(ActorCollisionDCLN, PhysicsPrimitive)

void CActorCollisionDCLN::Initialize(const CStateManager& mgr, const CGameObjectComponent& component) {
  if (GetData().mCollisionModel != gkInvalidAssetId) {
    mCollisionModel = TOptionalToken< COBBoxCollisionTree >::GetObjLocked(*gpResourceStore, GetData().mCollisionModel,
                                                                          component.EntityGOC()->GetAreaAssetId());
  }
}

rstl::rc_ptr< CCollidableObject >
CActorCollisionDCLN::BuildCollidableObject(const CStateManager& mgr, const CGameObjectComponent& component) const {
  if (!mCollisionModel.valid()) {
    return rstl::rc_ptr< CCollidableObject >();
  }
  const CVector3f& scale = component.EntityGOC()->Placement().mScale;
  if (close_enough(scale, CVector3f::skOneVector, 0.0001f)) {
    return rstl::rc_ptr< CCollidableObject >(
        CCollidableOBBoxTree::BuildCollidableOBBoxTree(component.GetUniqueId(), *mCollisionModel).release());
  }
  const TUniqueId id = component.GetUniqueId();
  const rstl::rc_ptr< COBBoxCollisionTree > scaled =
      (*mCollisionModel)->BuildTransformedTree(CTransform4f::Scale(scale), COBBoxCollisionTree::kO_Unknown1);
  return rstl::rc_ptr< CCollidableObject >(CCollidableOBBoxTree::BuildCollidableOBBoxTree(id, scaled).release());
}

CCollisionMaterial CActorCollisionDCLN::GetDefaultCollisionMaterial() const {
  return CCollisionMaterial::EmptyCollisionMaterial();
}

CCollisionMaterial CActorCollisionDCLN::GetSurfaceMaterialUnion(const CCollisionMaterial& material) const {
  CCollisionMaterial all = material;
  if (mCollisionModel.valid()) {
    for (const CCollisionMaterial& surface : (*mCollisionModel)->GetMaterialVector()) {
      all.UnionWith(surface);
    }
  }
  return all;
}

CCollisionMaterial CActorCollisionDCLN::GetSurfaceMaterialIntersection(const CCollisionMaterial& material) const {
  CCollisionMaterial common = material;
  if (mCollisionModel.valid()) {
    const rstl::vector< CCollisionMaterial >& surfaces = (*mCollisionModel)->GetMaterialVector();
    if (!surfaces.empty()) {
      common = CCollisionMaterial::FullCollisionMaterial();
      for (const CCollisionMaterial& surface : surfaces) {
        common.IntersectWith(surface);
      }
    }
  }
  return common;
}
