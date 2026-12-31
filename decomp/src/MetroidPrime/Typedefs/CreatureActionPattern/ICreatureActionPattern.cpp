#include "MetroidPrime/Typedefs/CreatureActionPattern/ICreatureActionPattern.hpp"

#include "MetroidPrime/Typedefs/CreatureAction/CCreatureActionReference.hpp"

ICreatureActionPattern::ICreatureActionPattern(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureAction(properties) {}

ICreatureActionPattern::~ICreatureActionPattern() {}

TYPEDEF_INTERFACE_SOURCE(CreatureActionPattern)

// Through references as well.
const ICreatureActionPattern* ICreatureActionPattern::CastToConstPtr(const ICreatureAction* action) {
  while (action) {
    if (uint(action->GetTypedefInterfaceType()) == 0xffe7889a) { // CCreatureActionPatternRoundRobin
      break;
    }
    if (uint(action->GetTypedefInterfaceType()) == 0xa74dc8d0) { // CCreatureActionPatternSequence
      break;
    }
    if (uint(action->GetTypedefInterfaceType()) != 0xe720399c) { // CCreatureActionReference
      return nullptr;
    }
    action = static_cast< const CCreatureActionReference* >(action)->GetAction().get();
  }
  return static_cast< const ICreatureActionPattern* >(action);
}
