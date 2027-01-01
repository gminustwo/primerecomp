#pragma once

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/IConditionEvaluator.hpp"
#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "types.h"

// What several of the conditions do alike; the game inlines it, and all names are guesses.
namespace NCreatureCondition {

enum EParticipant { kP_Self, kP_Target };
enum EComparison { kC_Equal, kC_NotEqual, kC_Greater, kC_Less, kC_GreaterOrEqual, kC_LessOrEqual };
enum EDirection { kD_SelfToTarget, kD_AimToTarget, kD_TargetToSelf, kD_SelfDirection, kD_TargetDirection };

inline const CEntityGOC* GetParticipant(ELdrCreatureCondition_Participant participant,
                                        const IConditionEvaluator& evaluator, const CUseConditionTarget* target) {
  switch (int(participant)) {
  case kP_Self:
    return &evaluator.GetEntityGOC();
  case kP_Target:
    return target ? target->GetEntityGOC() : nullptr;
  default:
    return nullptr;
  }
}

inline bool Compare(ELdrCreatureCondition_ComparisonType comparison, float value, float with) {
  switch (int(comparison)) {
  case kC_Equal:
    return __builtin_fabsf(value - with) < 0.00001f;
  case kC_NotEqual:
    return !(__builtin_fabsf(value - with) < 0.00001f);
  case kC_Greater:
    return value > with;
  case kC_Less:
    return value < with;
  case kC_GreaterOrEqual:
    return value >= with;
  case kC_LessOrEqual:
    return value <= with;
  default:
    return false;
  }
}

inline bool Compare(ELdrCreatureCondition_ComparisonType comparison, int value, int with) {
  switch (int(comparison)) {
  case kC_Equal:
    return value == with;
  case kC_NotEqual:
    return value != with;
  case kC_Greater:
    return value > with;
  case kC_Less:
    return value < with;
  case kC_GreaterOrEqual:
    return value >= with;
  case kC_LessOrEqual:
    return value <= with;
  default:
    return false;
  }
}

} // namespace NCreatureCondition
