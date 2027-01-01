#include "MetroidPrime/Typedefs/DeltaTimeModifier/CDeltaTimeModifier_MP1PlayerSpeed.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"

CDeltaTimeModifier_MP1PlayerSpeed::CDeltaTimeModifier_MP1PlayerSpeed(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IDeltaTimeModifier(properties) {}

CDeltaTimeModifier_MP1PlayerSpeed::~CDeltaTimeModifier_MP1PlayerSpeed() {}

TYPEDEF_CLASS_SOURCE(DeltaTimeModifier_MP1PlayerSpeed, 0xcf24ede1)
TYPEDEF_CLASS_BUILDS(DeltaTimeModifier_MP1PlayerSpeed, DeltaTimeModifier)

float CDeltaTimeModifier_MP1PlayerSpeed::GetAdjustedDeltaTime(const CStateManager& mgr, float dt) {
  const CStateManagerGameLogicMP1* logic = static_cast< const CStateManagerGameLogicMP1* >(mgr.GameLogic());
  return GetData().mSpline.EvaluateAt(logic->GetPlayer()->GetSpeed(mgr), nullptr) * dt;
}
