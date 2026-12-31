#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITargetPriorityCriterion.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class CCreatureTargetingGOC;
class CEntityGOC;
class CStateManager;

namespace NActorTargeting {
struct SPossibleTarget;
} // namespace NActorTargeting

// Raises or lowers the priority of something that a creature may take as its target.
class ITargetPriorityCriterion : public ITypedefInterface {
public:
  ITargetPriorityCriterion(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~ITargetPriorityCriterion() override;

  TYPEDEF_INTERFACE(TargetPriorityCriterion);

  virtual void AdjustTargetPriority(const CStateManager& mgr, const CCreatureTargetingGOC& targeting,
                                    const CEntityGOC& entity, NActorTargeting::SPossibleTarget& target) const = 0;

protected:
  float mWeight; // set by each class
};
CHECK_SIZEOF(ITargetPriorityCriterion, 0x20);
