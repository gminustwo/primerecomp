#include "MetroidPrime/Typedefs/TargetSelector/CTargetSelector_OR.hpp"

CTargetSelector_OR::CTargetSelector_OR(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITargetSelector(properties) {
  mSelectors.reserve(GetData().mSelectors.size());
  for (const rstl::rc_ptr< SLdrITargetSelector >& selector : GetData().mSelectors) {
    mSelectors.push_back(ITargetSelector::BuildFromScriptData(selector));
  }
}

CTargetSelector_OR::~CTargetSelector_OR() {}

TYPEDEF_CLASS_SOURCE(TargetSelector_OR, 0xcfdb713d)
TYPEDEF_CLASS_BUILDS(TargetSelector_OR, TargetSelector)

void CTargetSelector_OR::Configure(const CStateManager& mgr, const CCreatureTargetingGOC& targeting,
                                   const CEntityGOC& entity) {
  for (rstl::auto_ptr< ITargetSelector >& selector : mSelectors) {
    if (selector.get()) {
      selector->Configure(mgr, targeting, entity);
    }
  }
}

bool CTargetSelector_OR::IsTargetable(const CStateManager& mgr, const CCreatureTargetingGOC& targeting,
                                      const CEntityGOC& entity, const CEntityGOC& target) const {
  for (const rstl::auto_ptr< ITargetSelector >& selector : mSelectors) {
    if (selector.get() && selector->IsTargetable(mgr, targeting, entity, target)) {
      return true;
    }
  }
  return false;
}
