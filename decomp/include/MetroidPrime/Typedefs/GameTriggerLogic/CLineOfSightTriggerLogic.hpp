#pragma once

#include "Collision/ICollisionFilter.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLineOfSightTriggerLogic.hpp"
#include "MetroidPrime/Typedefs/GameTriggerLogic/IGameTriggerLogic.hpp"
#include "rstl/rc_ptr.hpp"

class CLineOfSightTriggerLogic : public IGameTriggerLogic {
public:
  CLineOfSightTriggerLogic(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CLineOfSightTriggerLogic() override;

  TYPEDEF_CLASS(LineOfSightTriggerLogic);

  void Initialize(CStateManager& mgr, CTouchableTriggerGOC& trigger) override;
  NTouchableTriggerUtils::EInhabitantType
  PassesTouchLogic(const CStateManager& mgr, const ITouchableGOC& other,
                   NTouchableTriggerUtils::EInhabitantContext context) const override;

  void SetupCollisionFilter();

private:
  const SLdrLineOfSightTriggerLogic& GetData() const {
    return static_cast< const SLdrLineOfSightTriggerLogic& >(*mProperties);
  }

  TUniqueId mTriggerId;
  rstl::rc_ptr< ICollisionFilter > mFilter;
};
CHECK_SIZEOF(CLineOfSightTriggerLogic, 0x30);
