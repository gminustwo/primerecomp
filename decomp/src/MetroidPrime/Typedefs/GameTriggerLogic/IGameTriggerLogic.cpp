#include "MetroidPrime/Typedefs/GameTriggerLogic/IGameTriggerLogic.hpp"

IGameTriggerLogic::IGameTriggerLogic(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

IGameTriggerLogic::~IGameTriggerLogic() {}

TYPEDEF_INTERFACE_SOURCE(GameTriggerLogic)

void IGameTriggerLogic::Initialize(CStateManager& mgr, CTouchableTriggerGOC& trigger) {}

bool IGameTriggerLogic::CheckSpecialInhabitants(const CStateManager& mgr,
                                                const rstl::vector< CTouchableTriggerGOC::SInhabitant >& inhabitants,
                                                uint& count, uint& total) const {
  return false;
}

void IGameTriggerLogic::UpdateOptimizations(CStateManager& mgr) {}
