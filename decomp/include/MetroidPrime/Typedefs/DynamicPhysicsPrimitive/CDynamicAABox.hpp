#pragma once

#include "MetroidPrime/ScriptLoader/SLdrDynamicAABox.hpp"
#include "MetroidPrime/Typedefs/DynamicPhysicsPrimitive/IDynamicPhysicsPrimitive.hpp"

class CDynamicAABox : public IDynamicPhysicsPrimitive {
public:
  CDynamicAABox(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CDynamicAABox() override;

  TYPEDEF_CLASS(DynamicAABox);

  void Initialize(const CStateManager& mgr, const CGameObjectComponent& component) override;
  rstl::rc_ptr< CCollidableObject > BuildCollidableObject(const CStateManager& mgr,
                                                          const CGameObjectComponent& component) const override;

private:
  const SLdrDynamicAABox& GetData() const { return static_cast< const SLdrDynamicAABox& >(*mProperties); }
};
CHECK_SIZEOF(CDynamicAABox, 0x18);
