#pragma once

#include "Collision/CAABoxCollisionTree.hpp"
#include "Collision/CCollidableObject.hpp"
#include "Kyoto/CToken.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IPhysicsGOC.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CStaticCollisionGOC : public IPhysicsGOC {
public:
  COMPONENT_CASTS(CStaticCollisionGOC);

  CStaticCollisionGOC(SGOComponentInfo& info);
  ~CStaticCollisionGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  const CPhysicsObject* GetPhysicsObject(const CStateManager& mgr) const override;
  CPhysicsObject* PhysicsObject(CStateManager& mgr) override;
  // Tells the other side of a collision about it.
  void SendReciprocalCollidedWith(CStateManager& mgr, const CCollisionInfoList& list) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

private:
  TPhysicsObjectId mPhysicsObjectId;
  rstl::optional_object< TLockedToken< CAABoxCollisionTree > > mTree;
};
CHECK_SIZEOF(CStaticCollisionGOC, 0x80);
