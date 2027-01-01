#pragma once

#include "MetroidPrime/ScriptLoader/SLdrIAIPostScoringCriterion.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class CEntityGOC;
class CStateManager;
class IAIPostGOC;

// How well a place suits one of the AIs. The criteria's scores are added.
class IAIPostScoringCriterion : public ITypedefInterface {
public:
  IAIPostScoringCriterion(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IAIPostScoringCriterion() override;

  TYPEDEF_INTERFACE(AIPostScoringCriterion);

  // Before the scores, for whom they are.
  virtual void Configure(CStateManager& mgr, const CEntityGOC& entity) = 0;
  virtual float CalculateScore(CStateManager& mgr, const IAIPostGOC& post) = 0;
};
CHECK_SIZEOF(IAIPostScoringCriterion, 0x18);
