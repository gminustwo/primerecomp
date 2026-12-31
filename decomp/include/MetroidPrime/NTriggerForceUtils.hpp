#pragma once

#include "Kyoto/CValueVersionId.hpp"

class CDynamicActorCollisionGOC;
class CStateManager;
class CVector3f;

namespace NTriggerForceUtils {
void ApplyForceToPhysicsObject(CStateManager& mgr, CDynamicActorCollisionGOC& collision, const CVector3f& force,
                               float x1c, float x20, float dt, TUniqueId trigger);
} // namespace NTriggerForceUtils
