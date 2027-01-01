#include "MetroidPrime/Components/IGameHintGOC.hpp"

COMPONENT_INTERFACE_SOURCE(IGameHintGOC, 0x79e2181)

IGameHintGOC::IGameHintGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

IGameHintGOC::~IGameHintGOC() {}

void IGameHintGOC::NotifyHintAdded(CStateManager&) {}

void IGameHintGOC::NotifyHintRemoved(CStateManager&) {}

void IGameHintGOC::NotifyHintActive(CStateManager&) {}

void IGameHintGOC::NotifyHintInactive(CStateManager&) {}
