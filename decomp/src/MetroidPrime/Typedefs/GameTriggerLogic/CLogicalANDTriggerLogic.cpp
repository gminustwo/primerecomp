#include "MetroidPrime/Typedefs/GameTriggerLogic/CLogicalANDTriggerLogic.hpp"

CLogicalANDTriggerLogic::CLogicalANDTriggerLogic(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IGameTriggerLogic(properties) {
  mLogics.reserve(GetData().mLogics.size());
  for (const rstl::rc_ptr< SLdrIGameTriggerLogic >& data : GetData().mLogics) {
    rstl::auto_ptr< IGameTriggerLogic > logic = IGameTriggerLogic::BuildFromScriptData(data);
    if (logic.get() != nullptr) {
      mLogics.push_back(rstl::move(logic));
    }
  }
}

CLogicalANDTriggerLogic::~CLogicalANDTriggerLogic() {}

TYPEDEF_CLASS_SOURCE(LogicalANDTriggerLogic, 0xad4a1dea)
TYPEDEF_CLASS_BUILDS(LogicalANDTriggerLogic, GameTriggerLogic)

void CLogicalANDTriggerLogic::Initialize(CStateManager& mgr, CTouchableTriggerGOC& trigger) {
  for (const rstl::auto_ptr< IGameTriggerLogic >& logic : mLogics) {
    logic->Initialize(mgr, trigger);
  }
}

NTouchableTriggerUtils::EInhabitantType
CLogicalANDTriggerLogic::PassesTouchLogic(const CStateManager& mgr, const ITouchableGOC& other,
                                          NTouchableTriggerUtils::EInhabitantContext context) const {
  NTouchableTriggerUtils::EInhabitantType result = NTouchableTriggerUtils::kIT_None;
  for (const rstl::auto_ptr< IGameTriggerLogic >& logic : mLogics) {
    const NTouchableTriggerUtils::EInhabitantType type = logic->PassesTouchLogic(mgr, other, context);
    if (type == NTouchableTriggerUtils::kIT_None) {
      return NTouchableTriggerUtils::kIT_None;
    }
    if (type > result) {
      result = type;
    }
  }
  return result;
}

bool CLogicalANDTriggerLogic::CheckSpecialInhabitants(
    const CStateManager& mgr, const rstl::vector< CTouchableTriggerGOC::SInhabitant >& inhabitants, uint& count,
    uint& total) const {
  bool special = false;
  for (const rstl::auto_ptr< IGameTriggerLogic >& logic : mLogics) {
    uint thisCount = 0;
    uint thisTotal = 0;
    special |= logic->CheckSpecialInhabitants(mgr, inhabitants, thisCount, thisTotal);
    count += thisCount;
    total += thisTotal;
  }
  return special;
}

void CLogicalANDTriggerLogic::UpdateOptimizations(CStateManager& mgr) {
  for (const rstl::auto_ptr< IGameTriggerLogic >& logic : mLogics) {
    logic->UpdateOptimizations(mgr);
  }
}
