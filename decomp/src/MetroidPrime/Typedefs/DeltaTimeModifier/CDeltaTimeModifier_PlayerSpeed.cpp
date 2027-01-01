#include "MetroidPrime/Typedefs/DeltaTimeModifier/CDeltaTimeModifier_PlayerSpeed.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/NPlayerUtils.hpp"

CDeltaTimeModifier_PlayerSpeed::CDeltaTimeModifier_PlayerSpeed(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IDeltaTimeModifier(properties) {}

CDeltaTimeModifier_PlayerSpeed::~CDeltaTimeModifier_PlayerSpeed() {}

TYPEDEF_CLASS_SOURCE(DeltaTimeModifier_PlayerSpeed, 0xe2ac39e2)
TYPEDEF_CLASS_BUILDS(DeltaTimeModifier_PlayerSpeed, DeltaTimeModifier)

float CDeltaTimeModifier_PlayerSpeed::GetAdjustedDeltaTime(const CStateManager& mgr, float dt) {
  if (const CEntityGOC* player = mgr.GameData()->GetPlayer()) {
    return GetData().mSpline.EvaluateAt(NPlayerUtils::GetPlayerVelocity(*player, mgr).Magnitude(), nullptr) * dt;
  }
  return dt;
}
