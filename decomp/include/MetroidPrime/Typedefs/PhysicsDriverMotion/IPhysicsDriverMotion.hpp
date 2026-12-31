#pragma once

#include "MetroidPrime/ScriptLoader/SLdrIPhysicsDriverMotion.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class CPhysicsDriverGOC;
class CPhysicsObject;
class CScriptMsg;
class CStateManager;

// How a physics driver moves an object.
class IPhysicsDriverMotion : public ITypedefInterface {
public:
  IPhysicsDriverMotion(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IPhysicsDriverMotion() override;

  TYPEDEF_INTERFACE(PhysicsDriverMotion);

  virtual void ApplyMotion(CStateManager& mgr, CPhysicsObject& object, const CPhysicsDriverGOC& driver,
                           const CScriptMsg& msg) const = 0;
};
CHECK_SIZEOF(IPhysicsDriverMotion, 0x18);
