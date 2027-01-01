#pragma once

#include "Collision/CAABoxCollisionTree.hpp"
#include "Collision/CCollisionMaterial.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"

// The game has this in each of the four classes, inlined. The names are guesses.
inline TPhysicsObjectId CreateSplineCollision(CStateManager& mgr, const CGameObjectComponent& component,
                                              CAABoxCollisionTree* mesh) {
  TPhysicsObjectId id = kInvalidPhysicsObjectId;
  const rstl::rc_ptr< CAABoxCollisionTree > tree(mesh);
  if (tree) {
    CPhysicsWorld* world = mgr.PhysicsWorld();
    id = world->CreateStaticPhysicsObject(tree, tree->GetMaterialVector().front(), CTransform4f::skIdentity,
                                          component.GetUniqueId(), component.EntityGOC()->GetAreaId());
    if (CPhysicsObject* object = world->PhysicsObjectById(id)) {
      object->State().SetActive(component.IsReallyActive());
    }
  }
  return id;
}

inline CCollisionMaterial WithOrientation(CCollisionMaterial material, int orientation) {
  material.SetOrientation(NCollisionMaterial::ECollisionOrientation(orientation));
  return material;
}
