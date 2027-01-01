#pragma once

#include "Kyoto/CDataEnumBitField.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionActorType.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"

class CCreatureConditionActorType : public ICreatureCondition {
public:
  CCreatureConditionActorType(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureConditionActorType() override;

  TYPEDEF_CLASS(CreatureConditionActorType);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
              const CUseConditionTarget* target) const override;

private:
  const SLdrCreatureConditionActorType& GetData() const {
    return static_cast< const SLdrCreatureConditionActorType& >(*mProperties);
  }

  CDataEnumBitField mTargetTypes;
};
CHECK_SIZEOF(CCreatureConditionActorType, 0x80);
