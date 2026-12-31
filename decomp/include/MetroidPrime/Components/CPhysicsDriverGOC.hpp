#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Typedefs/PhysicsDriverMotion/IPhysicsDriverMotion.hpp"
#include "rstl/auto_ptr.hpp"
#include "types.h"

class CEntityGOC;
class CPhysicsObject;

// // Gives an object a push, a jump...
class CPhysicsDriverGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CPhysicsDriverGOC);

  CPhysicsDriverGOC(SGOComponentInfo& info);
  ~CPhysicsDriverGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_ApplyPhysicsMotion(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  CPhysicsObject* PhysicsObject(CStateManager& mgr, const CScriptMsg& msg) const;

  CEntityGOC* GetMotionTarget(CStateManager& mgr) const;

private:
  rstl::auto_ptr< IPhysicsDriverMotion > mMotion;
};
CHECK_SIZEOF(CPhysicsDriverGOC, 0x80);
