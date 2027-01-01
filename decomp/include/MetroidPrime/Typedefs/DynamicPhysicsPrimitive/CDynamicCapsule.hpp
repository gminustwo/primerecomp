#pragma once

#include "MetroidPrime/ScriptLoader/SLdrDynamicCapsule.hpp"
#include "MetroidPrime/Typedefs/DynamicPhysicsPrimitive/IDynamicPhysicsPrimitive.hpp"

class CDynamicCapsule : public IDynamicPhysicsPrimitive {
public:
  CDynamicCapsule(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CDynamicCapsule() override;

  TYPEDEF_CLASS(DynamicCapsule);

  void Initialize(const CStateManager& mgr, const CGameObjectComponent& component) override;
  rstl::rc_ptr< CCollidableObject > BuildCollidableObject(const CStateManager& mgr,
                                                          const CGameObjectComponent& component) const override;

  // The game inlines it; the name is a guess.
  inline float GetRadius() const { return GetData().mRadius; }

private:
  const SLdrDynamicCapsule& GetData() const { return static_cast< const SLdrDynamicCapsule& >(*mProperties); }
};
CHECK_SIZEOF(CDynamicCapsule, 0x18);
