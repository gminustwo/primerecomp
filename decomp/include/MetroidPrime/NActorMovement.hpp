#pragma once

#include "rstl/enum_bit_field.hpp"
#include "types.h"

class CEntityGOC;
class CStateManager;
class CVector3f;
struct SLdrMovementContextFlags;

namespace NActorMovement {
// The values' names are unknown.
enum EContext {
  kC_Unknown0,
  kC_Unknown1,
  kC_Unknown2,
  kC_Unknown3,
  kC_Unknown4,
  kC_Unknown5
};

// Relative to the way it faces.
enum EDirection { kD_Forward, kD_Backward, kD_Left, kD_Right, kD_Up, kD_Down };

typedef rstl::enum_bit_field< EContext, ulong, EContext(6) > TContextFlags; // the name is a guess

TContextFlags GetMovementContextFlagsFromScriptData(const SLdrMovementContextFlags& data);
CVector3f GetVelocityFlat(const CStateManager& mgr, const CEntityGOC& entity);
} // namespace NActorMovement
