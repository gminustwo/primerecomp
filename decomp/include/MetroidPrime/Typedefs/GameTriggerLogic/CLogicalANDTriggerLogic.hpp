#pragma once

#include "MetroidPrime/ScriptLoader/SLdrLogicalANDTriggerLogic.hpp"
#include "MetroidPrime/Typedefs/GameTriggerLogic/IGameTriggerLogic.hpp"
#include "rstl/auto_ptr.hpp"

class CLogicalANDTriggerLogic : public IGameTriggerLogic {
public:
  CLogicalANDTriggerLogic(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CLogicalANDTriggerLogic() override;

  TYPEDEF_CLASS(LogicalANDTriggerLogic);

  void Initialize(CStateManager& mgr, CTouchableTriggerGOC& trigger) override;
  NTouchableTriggerUtils::EInhabitantType
  PassesTouchLogic(const CStateManager& mgr, const ITouchableGOC& other,
                   NTouchableTriggerUtils::EInhabitantContext context) const override;
  bool CheckSpecialInhabitants(const CStateManager& mgr,
                               const rstl::vector< CTouchableTriggerGOC::SInhabitant >& inhabitants, uint& count,
                               uint& total) const override;
  void UpdateOptimizations(CStateManager& mgr) override;

private:
  const SLdrLogicalANDTriggerLogic& GetData() const {
    return static_cast< const SLdrLogicalANDTriggerLogic& >(*mProperties);
  }

  rstl::vector< rstl::auto_ptr< IGameTriggerLogic > > mLogics;
};
CHECK_SIZEOF(CLogicalANDTriggerLogic, 0x28);
