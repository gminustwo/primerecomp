#pragma once

#include "MetroidPrime/ScriptLoader/SLdrDynamicCylinderBox.hpp"
#include "MetroidPrime/Typedefs/DynamicPhysicsPrimitive/IDynamicPhysicsPrimitive.hpp"

class CDynamicCylinderBox : public IDynamicPhysicsPrimitive {
public:
  CDynamicCylinderBox(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CDynamicCylinderBox() override;

  TYPEDEF_CLASS(DynamicCylinderBox);

  void Initialize(const CStateManager& mgr, const CGameObjectComponent& component) override;
  rstl::rc_ptr< CCollidableObject > BuildCollidableObject(const CStateManager& mgr,
                                                          const CGameObjectComponent& component) const override;

private:
  const SLdrDynamicCylinderBox& GetData() const { return static_cast< const SLdrDynamicCylinderBox& >(*mProperties); }
};
CHECK_SIZEOF(CDynamicCylinderBox, 0x18);
