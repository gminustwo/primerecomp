#include "MetroidPrime/NCreatureAction.hpp"

#include "MetroidPrime/ScriptLoader/SLdrCreatureActionCollection.hpp"
#include "MetroidPrime/Typedefs/CreatureAction/CCreatureActionReference.hpp"
#include "MetroidPrime/Typedefs/CreatureAction/CCreatureActionVariant.hpp"

namespace NCreatureAction {

SCreatureActionCollection::SCreatureActionCollection(const SLdrCreatureActionCollection& data)
: mData(&data)
, mSelector(ICreatureActionSelector::BuildFromScriptData(
      reinterpret_cast< const rstl::rc_ptr< SLdrICreatureActionSelector >& >(data.mSelector))) {
  BuildActionList(data.mActions, mActions);
}

void InitializeActionList(CStateManager& mgr, CEntityGOC& entity,
                          rstl::vector< rstl::ncrc_ptr< ICreatureAction > >& actions) {
  for (rstl::vector< rstl::ncrc_ptr< ICreatureAction > >::iterator it = actions.begin(); it != actions.end();) {
    if (*it && (*it)->InitializeAction(mgr, entity)) {
      ++it;
    } else {
      it = actions.erase(it);
    }
  }
}

const ICreatureAction* GetLeafCreatureAction(const ICreatureAction* action) {
  while (action) {
    if (uint(action->GetTypedefInterfaceType()) == 0xe720399c) { // CCreatureActionReference
      action = static_cast< const CCreatureActionReference* >(action)->GetAction().get();
    } else if (uint(action->GetTypedefInterfaceType()) == 0x3ff09494) { // CCreatureActionVariant
      action = static_cast< const CCreatureActionVariant* >(action)->GetCurrentActionVariant().get();
    } else {
      break;
    }
  }
  return action;
}

} // namespace NCreatureAction
