#include "MetroidPrime/Typedefs/TargetSelector/CTargetSelectorOnScreen.hpp"

#include "MetroidPrime/NEntityUtils.hpp"

CTargetSelectorOnScreen::CTargetSelectorOnScreen(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITargetSelector(properties) {}

CTargetSelectorOnScreen::~CTargetSelectorOnScreen() {}

TYPEDEF_CLASS_SOURCE(TargetSelectorOnScreen, 0xf492d01b)
TYPEDEF_CLASS_BUILDS(TargetSelectorOnScreen, TargetSelector)

void CTargetSelectorOnScreen::Configure(const CStateManager& mgr, const CCreatureTargetingGOC& targeting,
                                        const CEntityGOC& entity) {}

bool CTargetSelectorOnScreen::IsTargetable(const CStateManager& mgr, const CCreatureTargetingGOC& targeting,
                                           const CEntityGOC& entity, const CEntityGOC& target) const {
  const CEntityGOC& which = GetData().mCheckSelf ? entity : target;
  return GetData().mCheckVisibility ? NEntityUtils::IsOnScreenAndVisible(mgr, which)
                                    : NEntityUtils::IsOnScreen(mgr, which);
}
