#pragma once

#include "MetroidPrime/CTriggerDetectionStatesGroup.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGenericTriggerLogic.hpp"
#include "MetroidPrime/Typedefs/GameTriggerLogic/IGameTriggerLogic.hpp"

class CGenericTriggerLogic : public IGameTriggerLogic {
public:
  CGenericTriggerLogic(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CGenericTriggerLogic() override;

  TYPEDEF_CLASS(GenericTriggerLogic);

  void Initialize(CStateManager& mgr, CTouchableTriggerGOC& trigger) override;
  NTouchableTriggerUtils::EInhabitantType
  PassesTouchLogic(const CStateManager& mgr, const ITouchableGOC& other,
                   NTouchableTriggerUtils::EInhabitantContext context) const override;
  bool CheckSpecialInhabitants(const CStateManager& mgr,
                               const rstl::vector< CTouchableTriggerGOC::SInhabitant >& inhabitants, uint& count,
                               uint& total) const override;
  void UpdateOptimizations(CStateManager& mgr) override;

  NTouchableTriggerUtils::EInhabitantType
  PassesObjectTypeLogic(const CStateManager& mgr, const ITouchableGOC& other,
                        NTouchableTriggerUtils::EInhabitantContext context) const;

private:
  const SLdrGenericTriggerLogic& GetData() const { return static_cast< const SLdrGenericTriggerLogic& >(*mProperties); }

  CTriggerDetectionStatesGroup mDetectionStates;
  bool mWantsAnything;
  bool mWantsPlayer;
};
CHECK_SIZEOF(CGenericTriggerLogic, 0x48);
