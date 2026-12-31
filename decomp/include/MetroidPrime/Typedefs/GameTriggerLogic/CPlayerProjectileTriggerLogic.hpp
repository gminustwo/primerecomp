#pragma once

#include "MetroidPrime/ScriptLoader/SLdrPlayerProjectileTriggerLogic.hpp"
#include "MetroidPrime/Typedefs/GameTriggerLogic/IGameTriggerLogic.hpp"

class CPlayerProjectileTriggerLogic : public IGameTriggerLogic {
public:
  CPlayerProjectileTriggerLogic(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CPlayerProjectileTriggerLogic() override;

  TYPEDEF_CLASS(PlayerProjectileTriggerLogic);

  void Initialize(CStateManager& mgr, CTouchableTriggerGOC& trigger) override;
  NTouchableTriggerUtils::EInhabitantType
  PassesTouchLogic(const CStateManager& mgr, const ITouchableGOC& other,
                   NTouchableTriggerUtils::EInhabitantContext context) const override;
};
CHECK_SIZEOF(CPlayerProjectileTriggerLogic, 0x18);
