#pragma once

#include "MetroidPrime/ScriptLoader/SLdrICombatStateCondition.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class CStateManager;
struct SLdrCombatStateConditionCommonData;

// Something that must be true for a fight to be in the state that belongs to it.
class ICombatStateCondition : public ITypedefInterface {
public:
  ICombatStateCondition(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~ICombatStateCondition() override;

  TYPEDEF_INTERFACE(CombatStateCondition);

  virtual bool Passes(const CStateManager& mgr) const = 0;
  virtual const SLdrCombatStateConditionCommonData& GetCommonData() const = 0;
};
CHECK_SIZEOF(ICombatStateCondition, 0x18);
