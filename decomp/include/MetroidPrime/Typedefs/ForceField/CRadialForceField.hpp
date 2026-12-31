#pragma once

#include "MetroidPrime/ScriptLoader/SLdrRadialForceField.hpp"
#include "MetroidPrime/Typedefs/ForceField/IForceField.hpp"

class CRadialForceField : public IForceField {
public:
  CRadialForceField(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CRadialForceField() override;

  TYPEDEF_CLASS(RadialForceField);

  CVector3f GetObjectForce(CStateManager& mgr, const ITouchableGOC& self, const ITouchableGOC* other,
                           const CTriggerForceGOC& trigger, float force) const override;
  CVector3f GetObjectForce(CStateManager& mgr, const CEntityGOC& self, const ITouchableGOC* other,
                           const CTriggerForceGOC& trigger, float force) const override;

private:
  const SLdrRadialForceField& GetData() const { return static_cast< const SLdrRadialForceField& >(*mProperties); }
};
CHECK_SIZEOF(CRadialForceField, 0x18);
