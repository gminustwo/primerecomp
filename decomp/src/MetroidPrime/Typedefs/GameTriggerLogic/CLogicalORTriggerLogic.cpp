#include "MetroidPrime/Typedefs/GameTriggerLogic/CLogicalORTriggerLogic.hpp"

CLogicalORTriggerLogic::CLogicalORTriggerLogic(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IGameTriggerLogic(properties) {
  mLogics.reserve(GetData().mLogics.size());
  for (const rstl::rc_ptr< SLdrIGameTriggerLogic >& data : GetData().mLogics) {
    rstl::auto_ptr< IGameTriggerLogic > logic = IGameTriggerLogic::BuildFromScriptData(data);
    if (logic.get() != nullptr) {
      mLogics.push_back(rstl::move(logic));
    }
  }
}

CLogicalORTriggerLogic::~CLogicalORTriggerLogic() {}

TYPEDEF_CLASS_SOURCE(LogicalORTriggerLogic, 0xbe2be2f1)
TYPEDEF_CLASS_BUILDS(LogicalORTriggerLogic, GameTriggerLogic)

void CLogicalORTriggerLogic::Initialize(CStateManager& mgr, CTouchableTriggerGOC& trigger) {
  for (const rstl::auto_ptr< IGameTriggerLogic >& logic : mLogics) {
    logic->Initialize(mgr, trigger);
  }
}

NTouchableTriggerUtils::EInhabitantType
CLogicalORTriggerLogic::PassesTouchLogic(const CStateManager& mgr, const ITouchableGOC& other,
                                         NTouchableTriggerUtils::EInhabitantContext context) const {
  NTouchableTriggerUtils::EInhabitantType result = NTouchableTriggerUtils::kIT_None;
  for (const rstl::auto_ptr< IGameTriggerLogic >& logic : mLogics) {
    const NTouchableTriggerUtils::EInhabitantType type = logic->PassesTouchLogic(mgr, other, context);
    if (type > result) {
      result = type;
    }
  }
  return result;
}

bool CLogicalORTriggerLogic::CheckSpecialInhabitants(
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

void CLogicalORTriggerLogic::UpdateOptimizations(CStateManager& mgr) {
  for (const rstl::auto_ptr< IGameTriggerLogic >& logic : mLogics) {
    logic->UpdateOptimizations(mgr);
  }
}
