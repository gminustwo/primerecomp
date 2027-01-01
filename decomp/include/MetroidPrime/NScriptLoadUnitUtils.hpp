#pragma once

#include "types.h"

class CGameAreaManager;
class CInputStream;
class CObjectId;
class CUniverseStateManager;

namespace NScriptLoadUnitUtils {
// Whether a load unit is to be loaded now, by the conditions its data has.
bool EvaluateLoadUnitLogic(CInputStream& in, CUniverseStateManager& universe, const CGameAreaManager& areas,
                           const CObjectId& area, const CObjectId& parent);
} // namespace NScriptLoadUnitUtils
