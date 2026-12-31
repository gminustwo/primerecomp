#pragma once

#include "MetroidPrime/ScriptLoader/SLdrIDeltaTimeModifier.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class CStateManager;

// Makes time run faster or slower for an effect.
class IDeltaTimeModifier : public ITypedefInterface {
public:
  IDeltaTimeModifier(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IDeltaTimeModifier() override;

  TYPEDEF_INTERFACE(DeltaTimeModifier);

  virtual float GetAdjustedDeltaTime(const CStateManager& mgr, float dt) = 0;
};
CHECK_SIZEOF(IDeltaTimeModifier, 0x18);
