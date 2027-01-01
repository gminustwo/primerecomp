#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIForceField.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class CEntityGOC;
class CStateManager;
class CTriggerForceGOC;
class ITouchableGOC;

// What a trigger pushes the objects inside with.
class IForceField : public ITypedefInterface {
public:
  IForceField(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IForceField() override;

  TYPEDEF_INTERFACE(ForceField);

  virtual CVector3f GetObjectForce(CStateManager& mgr, const ITouchableGOC& self, const ITouchableGOC* other,
                                   const CTriggerForceGOC& trigger, float force) const = 0;
  virtual CVector3f GetObjectForce(CStateManager& mgr, const CEntityGOC& self, const ITouchableGOC* other,
                                   const CTriggerForceGOC& trigger, float force) const = 0;
};
CHECK_SIZEOF(IForceField, 0x18);
