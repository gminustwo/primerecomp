#pragma once

#include "MetroidPrime/ScriptLoader/SLdrDeltaTimeModifier_MP1PlayerSpeed.hpp"
#include "MetroidPrime/Typedefs/DeltaTimeModifier/IDeltaTimeModifier.hpp"

class CDeltaTimeModifier_MP1PlayerSpeed : public IDeltaTimeModifier {
public:
  CDeltaTimeModifier_MP1PlayerSpeed(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CDeltaTimeModifier_MP1PlayerSpeed() override;

  TYPEDEF_CLASS(DeltaTimeModifier_MP1PlayerSpeed);

  float GetAdjustedDeltaTime(const CStateManager& mgr, float dt) override;

private:
  const SLdrDeltaTimeModifier_MP1PlayerSpeed& GetData() const {
    return static_cast< const SLdrDeltaTimeModifier_MP1PlayerSpeed& >(*mProperties);
  }
};
CHECK_SIZEOF(CDeltaTimeModifier_MP1PlayerSpeed, 0x18);
