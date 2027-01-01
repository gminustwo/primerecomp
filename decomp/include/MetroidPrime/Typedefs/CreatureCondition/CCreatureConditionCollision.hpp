#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionCollision.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"
#include "rstl/rc_ptr.hpp"

class CCollidableObject;
class ICollisionFilter;

// Whether the shape, where the creature is or moved towards its target, touches nothing but the target.
class CCreatureConditionCollision : public ICreatureCondition {
public:
  CCreatureConditionCollision(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureConditionCollision() override;

  TYPEDEF_CLASS(CreatureConditionCollision);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
              const CUseConditionTarget* target) const override;

private:
  const SLdrCreatureConditionCollision& GetData() const {
    return static_cast< const SLdrCreatureConditionCollision& >(*mProperties);
  }

  rstl::rc_ptr< CCollidableObject > mShape;
  rstl::rc_ptr< ICollisionFilter > mFilter;
};
CHECK_SIZEOF(CCreatureConditionCollision, 0x38);
