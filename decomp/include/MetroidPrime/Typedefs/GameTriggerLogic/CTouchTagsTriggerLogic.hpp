#pragma once

#include "MetroidPrime/CTriggerDetectionStatesGroup.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTouchTagsTriggerLogic.hpp"
#include "MetroidPrime/Typedefs/GameTriggerLogic/IGameTriggerLogic.hpp"

class CTouchTagsTriggerLogic : public IGameTriggerLogic {
public:
  CTouchTagsTriggerLogic(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTouchTagsTriggerLogic() override;

  TYPEDEF_CLASS(TouchTagsTriggerLogic);

  void Initialize(CStateManager& mgr, CTouchableTriggerGOC& trigger) override;
  NTouchableTriggerUtils::EInhabitantType
  PassesTouchLogic(const CStateManager& mgr, const ITouchableGOC& other,
                   NTouchableTriggerUtils::EInhabitantContext context) const override;
  bool CheckSpecialInhabitants(const CStateManager& mgr,
                               const rstl::vector< CTouchableTriggerGOC::SInhabitant >& inhabitants, uint& count,
                               uint& total) const override;
  void UpdateOptimizations(CStateManager& mgr) override;

private:
  const SLdrTouchTagsTriggerLogic& GetData() const {
    return static_cast< const SLdrTouchTagsTriggerLogic& >(*mProperties);
  }

  CTriggerDetectionStatesGroup mDetectionStates;
};
CHECK_SIZEOF(CTouchTagsTriggerLogic, 0x40);
