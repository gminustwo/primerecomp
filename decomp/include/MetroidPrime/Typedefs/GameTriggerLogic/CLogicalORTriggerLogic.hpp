#pragma once

#include "MetroidPrime/ScriptLoader/SLdrLogicalORTriggerLogic.hpp"
#include "MetroidPrime/Typedefs/GameTriggerLogic/IGameTriggerLogic.hpp"
#include "rstl/auto_ptr.hpp"

class CLogicalORTriggerLogic : public IGameTriggerLogic {
public:
  CLogicalORTriggerLogic(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CLogicalORTriggerLogic() override;

  TYPEDEF_CLASS(LogicalORTriggerLogic);

  void Initialize(CStateManager& mgr, CTouchableTriggerGOC& trigger) override;
  NTouchableTriggerUtils::EInhabitantType
  PassesTouchLogic(const CStateManager& mgr, const ITouchableGOC& other,
                   NTouchableTriggerUtils::EInhabitantContext context) const override;
  bool CheckSpecialInhabitants(const CStateManager& mgr,
                               const rstl::vector< CTouchableTriggerGOC::SInhabitant >& inhabitants, uint& count,
                               uint& total) const override;
  void UpdateOptimizations(CStateManager& mgr) override;

private:
  const SLdrLogicalORTriggerLogic& GetData() const {
    return static_cast< const SLdrLogicalORTriggerLogic& >(*mProperties);
  }

  rstl::vector< rstl::auto_ptr< IGameTriggerLogic > > mLogics;
};
CHECK_SIZEOF(CLogicalORTriggerLogic, 0x28);
