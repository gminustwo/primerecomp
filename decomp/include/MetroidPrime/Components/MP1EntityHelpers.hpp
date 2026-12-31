#pragma once

#include "Kyoto/Animation/CAnimResMPT.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "types.h"

// What the Create functions of the old game's objects have in common. The game inlines it; the name is a guess.

inline CAnimResMPT AnimResOf(const CAnimationParametersMP1& animation, const CVector3f& scale, bool loop = true) {
  return CAnimResMPT(animation.GetACSFile(), CScale3f(scale.GetX(), scale.GetY(), scale.GetZ()),
                     animation.GetCharacter(), animation.GetInitialAnimation(), loop);
}

// Whether an object has no box of its own, so that its model's has to do.
inline bool NeedsBoxOfModel(const CVector3f& extent) {
  return extent.GetX() < 0.f || extent.GetY() < 0.f || extent.GetZ() < 0.f || extent == CVector3f::skZeroVector;
}
