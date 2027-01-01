#include "MetroidPrime/Typedefs/TargetSelector/CTargetSelectorStateFlags.hpp"

CTargetSelectorStateFlags::CTargetSelectorStateFlags(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITargetSelector(properties) {}

CTargetSelectorStateFlags::~CTargetSelectorStateFlags() {}

TYPEDEF_CLASS_SOURCE(TargetSelectorStateFlags, 0x0d5337c6)
TYPEDEF_CLASS_BUILDS(TargetSelectorStateFlags, TargetSelector)

void CTargetSelectorStateFlags::Configure(const CStateManager& mgr, const CCreatureTargetingGOC& targeting,
                                          const CEntityGOC& entity) {}

bool CTargetSelectorStateFlags::IsTargetable(const CStateManager& mgr, const CCreatureTargetingGOC& targeting,
                                             const CEntityGOC& entity, const CEntityGOC& target) const {
  return false;
}
