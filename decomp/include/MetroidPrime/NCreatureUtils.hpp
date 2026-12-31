#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/NCreaturePasDefs.hpp"
#include "MetroidPrime/ScriptTypes.hpp"

class CGameObjectComponent;
class CStateManager;

namespace NCreatureUtils {
const CDataEnumValue& attack_type_data_enum_from_pasdef_enum(NCreaturePasDefs::EAttackType type);
NCreaturePasDefs::EAttackType attack_type_pasdef_enum_from_data_enum(const CDataEnumValue& value);
void QueueScriptMsgsAndNotify(NScriptMsg::EScriptEvent event, CStateManager& mgr,
                              CGameObjectComponent& component);
} // namespace NCreatureUtils
