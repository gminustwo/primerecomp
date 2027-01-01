#pragma once

#include "MetroidPrime/ScriptLoader/SLdrIAttackManagerScoringCriterion.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class CStateManager;

namespace NCreatureAction {
struct SActionTokenRequest;
} // namespace NCreatureAction

// How much a creature should be the next to attack.
class IAttackManagerScoringCriterion : public ITypedefInterface {
public:
  IAttackManagerScoringCriterion(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IAttackManagerScoringCriterion() override;

  TYPEDEF_INTERFACE(AttackManagerScoringCriterion);

  virtual float CalculateScore(CStateManager& mgr, const NCreatureAction::SActionTokenRequest& request) = 0;
};
CHECK_SIZEOF(IAttackManagerScoringCriterion, 0x18);
