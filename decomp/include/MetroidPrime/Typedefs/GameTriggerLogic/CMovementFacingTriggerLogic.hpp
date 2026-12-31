#pragma once

#include "MetroidPrime/ScriptLoader/SLdrMovementFacingTriggerLogic.hpp"
#include "MetroidPrime/Typedefs/GameTriggerLogic/IGameTriggerLogic.hpp"

class CMovementFacingTriggerLogic : public IGameTriggerLogic {
public:
  CMovementFacingTriggerLogic(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CMovementFacingTriggerLogic() override;

  TYPEDEF_CLASS(MovementFacingTriggerLogic);

  void Initialize(CStateManager& mgr, CTouchableTriggerGOC& trigger) override;
  NTouchableTriggerUtils::EInhabitantType
  PassesTouchLogic(const CStateManager& mgr, const ITouchableGOC& other,
                   NTouchableTriggerUtils::EInhabitantContext context) const override;

private:
  const SLdrMovementFacingTriggerLogic& GetData() const {
    return static_cast< const SLdrMovementFacingTriggerLogic& >(*mProperties);
  }

  TUniqueId mTriggerId;
  float mCosAngle;
};
CHECK_SIZEOF(CMovementFacingTriggerLogic, 0x20);
