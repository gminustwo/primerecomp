#include "MetroidPrime/Components/IProxyGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"

void IProxyGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  EntityGOC()->SetIsProxy();
}

COMPONENT_INTERFACE_SOURCE(IProxyGOC, 0x5650b971)
