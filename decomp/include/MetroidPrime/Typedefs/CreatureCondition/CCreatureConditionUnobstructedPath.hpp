#pragma once

#include "Kyoto/CDataEnumBitField.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionUnobstructedPath.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"

// Between the creature and its target, or in a direction: no creatures in the way, and the mesh goes on.
class CCreatureConditionUnobstructedPath : public ICreatureCondition {
public:
  CCreatureConditionUnobstructedPath(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureConditionUnobstructedPath() override;

  TYPEDEF_CLASS(CreatureConditionUnobstructedPath);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
              const CUseConditionTarget* target) const override;

private:
  const SLdrCreatureConditionUnobstructedPath& GetData() const {
    return static_cast< const SLdrCreatureConditionUnobstructedPath& >(*mProperties);
  }

  uint mRegionFlags;
  CDataEnumBitField mFactions;
};
CHECK_SIZEOF(CCreatureConditionUnobstructedPath, 0x88);
