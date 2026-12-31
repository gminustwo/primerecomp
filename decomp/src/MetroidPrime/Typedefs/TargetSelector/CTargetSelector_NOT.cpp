#include "MetroidPrime/Typedefs/TargetSelector/CTargetSelector_NOT.hpp"

CTargetSelector_NOT::CTargetSelector_NOT(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITargetSelector(properties)
, mSelector(ITargetSelector::BuildFromScriptData(
      reinterpret_cast< const rstl::rc_ptr< SLdrITargetSelector >& >(GetData().mSelector))) {}

CTargetSelector_NOT::~CTargetSelector_NOT() {}

TYPEDEF_CLASS_SOURCE(TargetSelector_NOT, 0x40392935)
TYPEDEF_CLASS_BUILDS(TargetSelector_NOT, TargetSelector)

void CTargetSelector_NOT::Configure(const CStateManager& mgr, const CCreatureTargetingGOC& targeting,
                                    const CEntityGOC& entity) {
  if (mSelector.get()) {
    mSelector->Configure(mgr, targeting, entity);
  }
}

bool CTargetSelector_NOT::IsTargetable(const CStateManager& mgr, const CCreatureTargetingGOC& targeting,
                                       const CEntityGOC& entity, const CEntityGOC& target) const {
  return !(mSelector.get() && mSelector->IsTargetable(mgr, targeting, entity, target));
}
