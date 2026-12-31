#pragma once

#include "MetroidPrime/ScriptLoader/SLdrDynamicSphere.hpp"
#include "MetroidPrime/Typedefs/DynamicPhysicsPrimitive/IDynamicPhysicsPrimitive.hpp"

class CDynamicSphere : public IDynamicPhysicsPrimitive {
public:
  CDynamicSphere(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CDynamicSphere() override;

  TYPEDEF_CLASS(DynamicSphere);

  void Initialize(const CStateManager& mgr, const CGameObjectComponent& component) override;
  rstl::rc_ptr< CCollidableObject > BuildCollidableObject(const CStateManager& mgr,
                                                          const CGameObjectComponent& component) const override;

  // The game inlines it; the name is a guess.
  inline float GetRadius() const { return GetData().mRadius; }

private:
  const SLdrDynamicSphere& GetData() const { return static_cast< const SLdrDynamicSphere& >(*mProperties); }
};
CHECK_SIZEOF(CDynamicSphere, 0x18);
