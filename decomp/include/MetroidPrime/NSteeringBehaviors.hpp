#pragma once

#include "Kyoto/Math/CVector3f.hpp"

class CTransform4f;

namespace NSteeringBehaviors {

// Away from someone at position. The parameters' names are guesses.
CVector3f Separation(const CTransform4f& xf, float radius, const CVector3f& position, float otherRadius, float reach,
                     float range);
float CalculateSeparationWeight(float distance, float reach, float range);

} // namespace NSteeringBehaviors
