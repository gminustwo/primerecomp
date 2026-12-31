#pragma once

#include "MetroidPrime/ScriptLoader/SLdrDeltaTimeModifier_PlayerSpeed.hpp"
#include "MetroidPrime/Typedefs/DeltaTimeModifier/IDeltaTimeModifier.hpp"

class CDeltaTimeModifier_PlayerSpeed : public IDeltaTimeModifier {
public:
  CDeltaTimeModifier_PlayerSpeed(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CDeltaTimeModifier_PlayerSpeed() override;

  TYPEDEF_CLASS(DeltaTimeModifier_PlayerSpeed);

  float GetAdjustedDeltaTime(const CStateManager& mgr, float dt) override;

private:
  const SLdrDeltaTimeModifier_PlayerSpeed& GetData() const {
    return static_cast< const SLdrDeltaTimeModifier_PlayerSpeed& >(*mProperties);
  }
};
CHECK_SIZEOF(CDeltaTimeModifier_PlayerSpeed, 0x18);
