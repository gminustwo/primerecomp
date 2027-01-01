#include "MetroidPrime/Typedefs/TargetSelector/CTargetSelector_AND.hpp"

CTargetSelector_AND::CTargetSelector_AND(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITargetSelector(properties) {
  mSelectors.reserve(GetData().mSelectors.size());
  for (const rstl::rc_ptr< SLdrITargetSelector >& selector : GetData().mSelectors) {
    mSelectors.push_back(ITargetSelector::BuildFromScriptData(selector));
  }
}

CTargetSelector_AND::~CTargetSelector_AND() {}

TYPEDEF_CLASS_SOURCE(TargetSelector_AND, 0x44ab82ac)
TYPEDEF_CLASS_BUILDS(TargetSelector_AND, TargetSelector)

void CTargetSelector_AND::Configure(const CStateManager& mgr, const CCreatureTargetingGOC& targeting,
                                    const CEntityGOC& entity) {
  for (rstl::auto_ptr< ITargetSelector >& selector : mSelectors) {
    if (selector.get()) {
      selector->Configure(mgr, targeting, entity);
    }
  }
}

bool CTargetSelector_AND::IsTargetable(const CStateManager& mgr, const CCreatureTargetingGOC& targeting,
                                       const CEntityGOC& entity, const CEntityGOC& target) const {
  for (const rstl::auto_ptr< ITargetSelector >& selector : mSelectors) {
    if (!selector.get() || !selector->IsTargetable(mgr, targeting, entity, target)) {
      return false;
    }
  }
  return true;
}
