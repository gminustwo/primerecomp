#pragma once

#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

class CGameObjectComponent;
class CStateManager;

namespace NObjectFollow {

// Whether an update moved the object that follows. No names are known.
enum EMovedObject : int { kMO_No, kMO_Yes };

typedef TGOCMemFunSignal< CGameObjectComponent, CStateManager&, const float, const EMovedObject > TMovedSignal;

} // namespace NObjectFollow
