#pragma once

#include "Kyoto/CDataEnumBitField.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionFaction.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"

// Of the target.
class CCreatureConditionFaction : public ICreatureCondition {
public:
  CCreatureConditionFaction(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureConditionFaction() override;

  TYPEDEF_CLASS(CreatureConditionFaction);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
              const CUseConditionTarget* target) const override;

private:
  const SLdrCreatureConditionFaction& GetData() const {
    return static_cast< const SLdrCreatureConditionFaction& >(*mProperties);
  }

  CDataEnumBitField mFactions;
};
CHECK_SIZEOF(CCreatureConditionFaction, 0x80);
