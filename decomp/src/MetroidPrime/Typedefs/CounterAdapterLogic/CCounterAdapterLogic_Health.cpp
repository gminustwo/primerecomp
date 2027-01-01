#include "MetroidPrime/Typedefs/CounterAdapterLogic/CCounterAdapterLogic_Health.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCreatureHealthGOC.hpp"
#include "MetroidPrime/Components/CHealthGOC.hpp"

CCounterAdapterLogic_Health::CCounterAdapterLogic_Health(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICounterAdapterLogic(properties) {}

CCounterAdapterLogic_Health::~CCounterAdapterLogic_Health() {}

TYPEDEF_CLASS_SOURCE(CounterAdapterLogic_Health, 0x9516c419)
TYPEDEF_CLASS_BUILDS(CounterAdapterLogic_Health, CounterAdapterLogic)

int CCounterAdapterLogic_Health::GetMaximum(const CStateManager& mgr, const TUniqueId& id) const {
  const CGameObjectComponent* component = mgr.GetObjectManager().GetComponentById(id);
  if (const CHealthGOC* health = CHealthGOC::CastToConstPtr(component)) {
    return health->GetMaxHP(mgr);
  }
  if (const CCreatureHealthGOC* health = CCreatureHealthGOC::CastToConstPtr(component)) {
    return health->GetMaxHealth();
  }
  return 0;
}

int CCounterAdapterLogic_Health::GetCurrent(const CStateManager& mgr, const TUniqueId& id) const {
  const CGameObjectComponent* component = mgr.GetObjectManager().GetComponentById(id);
  if (const CHealthGOC* health = CHealthGOC::CastToConstPtr(component)) {
    return health->GetRemainingHP(mgr);
  }
  if (const CCreatureHealthGOC* health = CCreatureHealthGOC::CastToConstPtr(component)) {
    return health->GetHealthAsInt();
  }
  return 0;
}

// The components it reads. The first is in the game's list twice.
const int CCounterAdapterLogic_Health::skComponentTypes[4] = {0x06e89be7, 0x06e89be7, 0x47dd70d9, int(0x81519976)};

const int* CCounterAdapterLogic_Health::begin() const { return skComponentTypes; }

const int* CCounterAdapterLogic_Health::end() const { return skComponentTypes + 4; }
