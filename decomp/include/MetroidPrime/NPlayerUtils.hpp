#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/optional_object.hpp"

class CEntityGOC;
class CStateManager;

// The names of the parameters are guesses.
namespace NPlayerUtils {
rstl::optional_object< CVector3f > GetPlayerPosition(const CStateManager& mgr);
CVector3f GetPlayerVelocity(const CEntityGOC& player, const CStateManager& mgr);
CVector3f GetPlayerDesiredVelocity(const CEntityGOC& player, const CStateManager& mgr);
CVector3f PredictTargetPosition(const CStateManager& mgr, const CEntityGOC& target, float time);
CVector3f PredictPlayerPosition(const CStateManager& mgr, const CEntityGOC& player, float time);
// Remastered's player never orbits.
bool GetPlayerOrbitPosition(const CStateManager& mgr, const CEntityGOC& player, const CVector3f& position,
                            const CVector3f& velocity, CVector3f& orbit);
} // namespace NPlayerUtils
