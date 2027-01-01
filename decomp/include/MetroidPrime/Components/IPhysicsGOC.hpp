#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CCollisionInfoList;
class CPhysicsObject;

class IPhysicsGOC : public CGameObjectComponent {
public:
  inline IPhysicsGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}
  inline ~IPhysicsGOC() override {}
  EComponentInterfaceType GetInterfaceType() const override;

  virtual const CPhysicsObject* GetPhysicsObject(const CStateManager& mgr) const = 0;
  virtual CPhysicsObject* PhysicsObject(CStateManager& mgr) = 0;
  // Tells the other side of a collision about it.
  virtual void SendReciprocalCollidedWith(CStateManager& mgr, const CCollisionInfoList& list) = 0;
};
